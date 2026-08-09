#include "ompsu/utils/parallel.h"

#include <atomic>
#include <thread>

namespace ompsu {
namespace {

std::atomic<int> g_thread_count{1};
thread_local bool g_in_parallel = false;
thread_local int g_thread_id = 0;

}  // namespace

void set_num_threads(int count) { g_thread_count.store(std::max(1, count)); }
int get_num_threads() { return g_thread_count.load(); }
int get_thread_id() { return g_thread_id; }
bool in_parallel_region() { return g_in_parallel; }

namespace internal {

void ParallelRun(
    int64_t begin, int64_t end, int64_t grain_size,
    const std::function<void(int64_t, int64_t, size_t)>& function) {
  const int64_t total = end - begin;
  const size_t desired = static_cast<size_t>(get_num_threads());
  const size_t chunks = std::min<size_t>(
      desired, static_cast<size_t>((total + grain_size - 1) / grain_size));
  const int64_t chunk_size = (total + static_cast<int64_t>(chunks) - 1) /
                             static_cast<int64_t>(chunks);

  std::vector<std::thread> workers;
  workers.reserve(chunks > 0 ? chunks - 1 : 0);
  auto run = [&](size_t index) {
    g_in_parallel = true;
    g_thread_id = static_cast<int>(index);
    const int64_t first = begin + static_cast<int64_t>(index) * chunk_size;
    const int64_t last = std::min(end, first + chunk_size);
    if (first < last) {
      function(first, last, index);
    }
    g_thread_id = 0;
    g_in_parallel = false;
  };

  for (size_t i = 1; i < chunks; ++i) {
    workers.emplace_back(run, i);
  }
  run(0);
  for (auto& worker : workers) {
    worker.join();
  }
}

}  // namespace internal
}  // namespace ompsu

