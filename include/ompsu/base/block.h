#pragma once

#include <array>
#include <cstdint>
#include <type_traits>

#include <emmintrin.h>
#include <smmintrin.h>
#include <wmmintrin.h>

#include "ompsu/base/int128.h"

namespace ompsu {

struct alignas(16) block {
  __m128i mData;

  block() = default;
  block(const block&) = default;
  block(uint64_t high, uint64_t low) : mData(_mm_set_epi64x(high, low)) {}
  block(uint128_t value)
      : mData(_mm_set_epi64x(static_cast<uint64_t>(value >> 64),
                            static_cast<uint64_t>(value))) {}
  block(__m128i value) : mData(value) {}
  block& operator=(const block&) = default;

  operator const __m128i&() const { return mData; }
  operator __m128i&() { return mData; }

  block operator^(const block& rhs) const {
    return _mm_xor_si128(mData, rhs.mData);
  }
  block operator&(const block& rhs) const {
    return _mm_and_si128(mData, rhs.mData);
  }
  block operator|(const block& rhs) const {
    return _mm_or_si128(mData, rhs.mData);
  }
  block operator+(const block& rhs) const {
    return _mm_add_epi64(mData, rhs.mData);
  }
  block operator<<(uint8_t shift) const { return _mm_slli_epi64(mData, shift); }
  block operator>>(uint8_t shift) const { return _mm_srli_epi64(mData, shift); }

  template <typename T>
  std::array<T, 16 / sizeof(T)>& as() {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T) <= 16 &&
                  16 % sizeof(T) == 0);
    return *reinterpret_cast<std::array<T, 16 / sizeof(T)>*>(this);
  }

  template <typename T>
  const std::array<T, 16 / sizeof(T)>& as() const {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T) <= 16 &&
                  16 % sizeof(T) == 0);
    return *reinterpret_cast<const std::array<T, 16 / sizeof(T)>*>(this);
  }
};

inline block toBlock(uint64_t high, uint64_t low) { return block(high, low); }
inline uint128_t toU128(block value) { return value.as<uint128_t>()[0]; }

}  // namespace ompsu
