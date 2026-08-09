#include "ompsu/link/context.h"

#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <mutex>
#include <string_view>
#include <thread>
#include <unordered_map>

#include "fmt/format.h"
#include "ompsu/base/exception.h"

namespace ompsu::link {
namespace {

constexpr uint32_t kFrameMagic = 0x4f4d5053;
constexpr uint64_t kMaxMessageSize = uint64_t{8} << 30;

struct Endpoint {
  std::string host;
  std::string port;
};

Endpoint ParseEndpoint(const std::string& value) {
  const size_t split = value.rfind(':');
  OMPSU_ENFORCE(split != std::string::npos && split != 0 &&
                    split + 1 < value.size(),
                "invalid endpoint '{}'; expected host:port", value);
  return {value.substr(0, split), value.substr(split + 1)};
}

void WriteAll(int descriptor, const void* data, size_t size) {
  const auto* cursor = static_cast<const uint8_t*>(data);
  while (size != 0) {
    const ssize_t written = ::send(descriptor, cursor, size, MSG_NOSIGNAL);
    if (written < 0 && errno == EINTR) {
      continue;
    }
    OMPSU_ENFORCE(written > 0, "socket send failed: {}",
                  std::strerror(errno));
    cursor += written;
    size -= static_cast<size_t>(written);
  }
}

bool ReadAll(int descriptor, void* data, size_t size) {
  auto* cursor = static_cast<uint8_t*>(data);
  while (size != 0) {
    const ssize_t received = ::recv(descriptor, cursor, size, 0);
    if (received < 0 && errno == EINTR) {
      continue;
    }
    if (received == 0) {
      return false;
    }
    OMPSU_ENFORCE(received > 0, "socket receive failed: {}",
                  std::strerror(errno));
    cursor += received;
    size -= static_cast<size_t>(received);
  }
  return true;
}

int MakeListener(const Endpoint& endpoint) {
  addrinfo hints{};
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_flags = AI_PASSIVE;
  addrinfo* results = nullptr;
  const char* host = endpoint.host == "0.0.0.0" || endpoint.host == "*"
                         ? nullptr
                         : endpoint.host.c_str();
  OMPSU_ENFORCE(
      getaddrinfo(host, endpoint.port.c_str(), &hints, &results) == 0,
      "cannot resolve listen endpoint {}:{}", endpoint.host, endpoint.port);
  int descriptor = -1;
  for (addrinfo* current = results; current != nullptr;
       current = current->ai_next) {
    descriptor =
        ::socket(current->ai_family, current->ai_socktype, current->ai_protocol);
    if (descriptor < 0) {
      continue;
    }
    int reuse = 1;
    setsockopt(descriptor, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    if (::bind(descriptor, current->ai_addr, current->ai_addrlen) == 0 &&
        ::listen(descriptor, 1) == 0) {
      break;
    }
    ::close(descriptor);
    descriptor = -1;
  }
  freeaddrinfo(results);
  OMPSU_ENFORCE(descriptor >= 0, "failed to listen on {}:{}: {}",
                endpoint.host, endpoint.port, std::strerror(errno));
  return descriptor;
}

int ConnectWithRetry(const Endpoint& endpoint, size_t retry_count,
                     size_t retry_interval_ms) {
  std::string last_error;
  for (size_t attempt = 0; attempt < retry_count; ++attempt) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* results = nullptr;
    if (getaddrinfo(endpoint.host.c_str(), endpoint.port.c_str(), &hints,
                    &results) != 0) {
      last_error = "name resolution failed";
    } else {
      for (addrinfo* current = results; current != nullptr;
           current = current->ai_next) {
        int descriptor = ::socket(current->ai_family, current->ai_socktype,
                                  current->ai_protocol);
        if (descriptor < 0) {
          continue;
        }
        if (::connect(descriptor, current->ai_addr, current->ai_addrlen) == 0) {
          freeaddrinfo(results);
          return descriptor;
        }
        last_error = std::strerror(errno);
        ::close(descriptor);
      }
      freeaddrinfo(results);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(retry_interval_ms));
  }
  OMPSU_THROW("failed to connect to {}:{}: {}", endpoint.host, endpoint.port,
              last_error);
}

#pragma pack(push, 1)
struct FrameHeader {
  uint32_t magic;
  uint32_t channel_size;
  uint32_t tag_size;
  uint64_t payload_size;
};
#pragma pack(pop)

std::string MessageKey(std::string_view channel, std::string_view tag) {
  return fmt::format("{}:{}{}", channel.size(), channel, tag);
}

}  // namespace

struct Context::Transport {
  explicit Transport(int socket_descriptor)
      : descriptor(socket_descriptor), reader([this] { ReadLoop(); }) {}

  ~Transport() {
    stopping.store(true);
    ::shutdown(descriptor, SHUT_RDWR);
    if (reader.joinable()) {
      reader.join();
    }
    ::close(descriptor);
  }

  void ReadLoop() {
    try {
      while (!stopping.load()) {
        FrameHeader header{};
        if (!ReadAll(descriptor, &header, sizeof(header))) {
          break;
        }
        OMPSU_ENFORCE(header.magic == kFrameMagic,
                      "invalid OneMalPSU frame magic");
        OMPSU_ENFORCE(header.channel_size <= 4096 && header.tag_size <= 65536,
                      "link frame metadata is too large");
        OMPSU_ENFORCE(header.payload_size <= kMaxMessageSize,
                      "link frame payload is too large: {}",
                      header.payload_size);
        std::string channel(header.channel_size, '\0');
        std::string tag(header.tag_size, '\0');
        Buffer payload(static_cast<int64_t>(header.payload_size));
        if (!ReadAll(descriptor, channel.data(), channel.size()) ||
            !ReadAll(descriptor, tag.data(), tag.size()) ||
            !ReadAll(descriptor, payload.data(),
                     static_cast<size_t>(payload.size()))) {
          throw std::runtime_error("peer closed a partial link frame");
        }
        stats->recv_bytes.fetch_add(static_cast<size_t>(payload.size()));
        {
          std::lock_guard lock(queue_mutex);
          queues[MessageKey(channel, tag)].push_back(std::move(payload));
        }
        queue_cv.notify_all();
      }
    } catch (const std::exception& error) {
      std::lock_guard lock(queue_mutex);
      read_error = error.what();
    }
    closed.store(true);
    queue_cv.notify_all();
  }

  int descriptor;
  std::mutex write_mutex;
  std::mutex queue_mutex;
  std::condition_variable queue_cv;
  std::unordered_map<std::string, std::deque<Buffer>> queues;
  std::string read_error;
  std::shared_ptr<ContextStats> stats = std::make_shared<ContextStats>();
  std::atomic<bool> stopping{false};
  std::atomic<bool> closed{false};
  std::thread reader;
};

Context::Context(std::shared_ptr<Transport> transport, size_t rank,
                 std::string channel, uint64_t timeout_ms)
    : transport_(std::move(transport)),
      rank_(rank),
      channel_(std::move(channel)),
      timeout_ms_(timeout_ms) {}

Context::~Context() = default;

std::shared_ptr<Context> Context::Connect(const ContextDesc& desc,
                                          size_t rank) {
  OMPSU_ENFORCE(desc.parties.size() == 2, "exactly two parties are required");
  OMPSU_ENFORCE(rank < 2, "invalid party rank {}", rank);
  const Endpoint endpoint = ParseEndpoint(desc.parties[0].host);
  int descriptor = -1;
  if (rank == 0) {
    const int listener = MakeListener(endpoint);
    descriptor = ::accept(listener, nullptr, nullptr);
    const int accept_error = errno;
    ::close(listener);
    OMPSU_ENFORCE(descriptor >= 0, "accept failed: {}",
                  std::strerror(accept_error));
  } else {
    descriptor = ConnectWithRetry(endpoint, desc.connect_retry_times,
                                  desc.connect_retry_interval_ms);
  }
  return std::shared_ptr<Context>(new Context(
      std::make_shared<Transport>(descriptor), rank, desc.id,
      desc.recv_timeout_ms));
}

void Context::SetRecvTimeout(uint64_t timeout_ms) {
  timeout_ms_.store(timeout_ms);
}

void Context::Send(size_t destination, ByteContainerView data,
                   const std::string& tag) {
  OMPSU_ENFORCE(destination < 2 && destination != rank_,
                "invalid destination {} from rank {}", destination, rank_);
  OMPSU_ENFORCE(channel_.size() <= UINT32_MAX && tag.size() <= UINT32_MAX,
                "link metadata is too large");
  const FrameHeader header{kFrameMagic, static_cast<uint32_t>(channel_.size()),
                           static_cast<uint32_t>(tag.size()), data.size()};
  std::lock_guard lock(transport_->write_mutex);
  WriteAll(transport_->descriptor, &header, sizeof(header));
  WriteAll(transport_->descriptor, channel_.data(), channel_.size());
  WriteAll(transport_->descriptor, tag.data(), tag.size());
  WriteAll(transport_->descriptor, data.data(), data.size());
  transport_->stats->sent_bytes.fetch_add(data.size());
}

void Context::SendAsync(size_t destination, ByteContainerView data,
                        const std::string& tag) {
  Send(destination, data, tag);
}

Buffer Context::Recv(size_t source, const std::string& tag) {
  OMPSU_ENFORCE(source < 2 && source != rank_,
                "invalid source {} for rank {}", source, rank_);
  const std::string key = MessageKey(channel_, tag);
  std::unique_lock lock(transport_->queue_mutex);
  const auto ready = [&] {
    const auto found = transport_->queues.find(key);
    return (found != transport_->queues.end() && !found->second.empty()) ||
           transport_->closed.load();
  };
  OMPSU_ENFORCE(
      transport_->queue_cv.wait_for(
          lock, std::chrono::milliseconds(timeout_ms_.load()), ready),
      "timed out waiting for link message '{}'", tag);
  auto found = transport_->queues.find(key);
  if (found == transport_->queues.end() || found->second.empty()) {
    OMPSU_THROW("link closed while waiting for '{}': {}", tag,
                transport_->read_error.empty() ? "peer disconnected"
                                               : transport_->read_error);
  }
  Buffer result = std::move(found->second.front());
  found->second.pop_front();
  if (found->second.empty()) {
    transport_->queues.erase(found);
  }
  return result;
}

std::unique_ptr<Context> Context::Spawn(const std::string& suffix) const {
  return std::unique_ptr<Context>(new Context(
      transport_, rank_, fmt::format("{}/{}", channel_, suffix),
      timeout_ms_.load()));
}

std::shared_ptr<ContextStats> Context::GetStats() const {
  return transport_->stats;
}

}  // namespace ompsu::link

