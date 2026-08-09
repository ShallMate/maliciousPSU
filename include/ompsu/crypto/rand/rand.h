#pragma once

#include <cstddef>
#include <cstdint>

#include "ompsu/base/dynamic_bitset.h"
#include "ompsu/base/int128.h"

namespace ompsu::crypto {

uint128_t FastRandU128();
uint64_t FastRandU64();
dynamic_bitset<uint128_t> RandBits(size_t bit_count);

}  // namespace ompsu::crypto

