#pragma once

#include <bit>
#include <cstdint>

#include "ompsu/base/exception.h"

namespace ompsu::math {

inline uint64_t Log2Floor(uint64_t value) {
  OMPSU_ENFORCE(value != 0, "log2(0) is undefined");
  return 63U - static_cast<uint64_t>(std::countl_zero(value));
}

inline uint64_t Log2Ceil(uint64_t value) {
  OMPSU_ENFORCE(value != 0, "log2(0) is undefined");
  return value == 1 ? 0 : Log2Floor(value - 1) + 1;
}

constexpr uint64_t DivCeil(uint64_t value, uint64_t divisor) {
  return value == 0 ? 0 : 1 + (value - 1) / divisor;
}

}  // namespace ompsu::math

