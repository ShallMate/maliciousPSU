#pragma once

#include <cstdint>
#include <limits>
#include <utility>

using int128_t = __int128;
using uint128_t = unsigned __int128;

namespace ompsu {

inline constexpr int128_t MakeInt128(int64_t high, uint64_t low) {
  return (static_cast<int128_t>(high) << 64) | low;
}

inline constexpr uint128_t MakeUint128(uint64_t high, uint64_t low) {
  return (static_cast<uint128_t>(high) << 64) | low;
}

inline constexpr uint128_t Uint128Max() {
  return MakeUint128(std::numeric_limits<uint64_t>::max(),
                     std::numeric_limits<uint64_t>::max());
}

inline constexpr uint128_t Uint128Min() { return 0; }

inline constexpr std::pair<uint64_t, uint64_t> DecomposeUInt128(
    uint128_t value) {
  return {static_cast<uint64_t>(value >> 64), static_cast<uint64_t>(value)};
}

inline constexpr std::pair<int64_t, uint64_t> DecomposeInt128(int128_t value) {
  return {static_cast<int64_t>(value >> 64), static_cast<uint64_t>(value)};
}

}  // namespace ompsu

