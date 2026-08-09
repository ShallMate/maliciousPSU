#pragma once

#include <array>
#include <cstdint>
#include <cstring>

#include "ompsu/base/byte_container_view.h"
#include "ompsu/base/int128.h"

namespace ompsu::crypto {

std::array<uint8_t, 32> Blake3(ByteContainerView data);

inline uint128_t Blake3_128(ByteContainerView data) {
  const auto digest = Blake3(data);
  uint128_t value = 0;
  std::memcpy(&value, digest.data(), sizeof(value));
  return value;
}

}  // namespace ompsu::crypto

