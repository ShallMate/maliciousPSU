#pragma once

#include <cstdint>

namespace ompsu {

bool hasAVX2();
bool hasBMI2();
bool hasAVX512ifma();
uint64_t pdep_u64(uint64_t value, uint64_t mask);
uint64_t pext_u64(uint64_t value, uint64_t mask);

}  // namespace ompsu

