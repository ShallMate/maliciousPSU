#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ompsu/base/buffer.h"
#include "ompsu/base/byte_container_view.h"

namespace ompsu::link {

struct ContextDesc {
  struct Party {
    std::string id;
    std::string host;

    Party(std::string party_id, std::string endpoint)
        : id(std::move(party_id)), host(std::move(endpoint)) {}
  };

  std::string id;
  std::vector<Party> parties;
  size_t connect_retry_times = 180;
  size_t connect_retry_interval_ms = 200;
  uint64_t recv_timeout_ms = 600000;
  size_t throttle_window_size = 0;
};

struct ContextStats {
  std::atomic<size_t> sent_bytes{0};
  std::atomic<size_t> recv_bytes{0};
};

class Context {
 public:
  ~Context();
  Context(const Context&) = delete;
  Context& operator=(const Context&) = delete;

  static std::shared_ptr<Context> Connect(const ContextDesc& desc,
                                          size_t rank);

  size_t Rank() const { return rank_; }
  size_t NextRank() const { return (rank_ + 1) % 2; }
  size_t PrevRank() const { return (rank_ + 1) % 2; }

  void ConnectToMesh() {}
  void SetRecvTimeout(uint64_t timeout_ms);
  void SetThrottleWindowSize(size_t) {}
  void SetChunkParallelSendSize(uint32_t) {}

  void Send(size_t destination, ByteContainerView data,
            const std::string& tag);
  void SendAsync(size_t destination, ByteContainerView data,
                 const std::string& tag);
  Buffer Recv(size_t source, const std::string& tag);
  std::unique_ptr<Context> Spawn(const std::string& suffix) const;
  std::shared_ptr<ContextStats> GetStats() const;

 private:
  struct Transport;
  Context(std::shared_ptr<Transport> transport, size_t rank,
          std::string channel, uint64_t timeout_ms);

  std::shared_ptr<Transport> transport_;
  size_t rank_;
  std::string channel_;
  std::atomic<uint64_t> timeout_ms_;
};

}  // namespace ompsu::link

