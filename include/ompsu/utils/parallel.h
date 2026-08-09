#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <tuple>
#include <vector>

#include "ompsu/base/exception.h"

namespace ompsu {

void set_num_threads(int count);
int get_num_threads();
int get_thread_id();
bool in_parallel_region();

namespace internal {
void ParallelRun(
    int64_t begin, int64_t end, int64_t grain_size,
    const std::function<void(int64_t, int64_t, size_t)>& function);
}

template <typename Function>
inline void parallel_for(int64_t begin, int64_t end, int64_t grain_size,
                         Function&& function) {
  OMPSU_ENFORCE(grain_size > 0, "grain_size must be positive");
  if (begin >= end) {
    return;
  }
  if (end - begin <= grain_size || get_num_threads() == 1 ||
      in_parallel_region()) {
    function(begin, end);
    return;
  }
  internal::ParallelRun(
      begin, end, grain_size,
      [&](int64_t first, int64_t last, size_t) { function(first, last); });
}

template <typename Function>
inline void parallel_for(int64_t begin, int64_t end, Function&& function) {
  parallel_for(begin, end, 1, std::forward<Function>(function));
}

}  // namespace ompsu

