#include "ompsu/utils/platform_utils.h"

#include <immintrin.h>

namespace ompsu {

bool hasAVX2() {
#if defined(__x86_64__) || defined(__i386__)
  return __builtin_cpu_supports("avx2");
#else
  return false;
#endif
}

bool hasBMI2() {
#if defined(__x86_64__) || defined(__i386__)
  return __builtin_cpu_supports("bmi2");
#else
  return false;
#endif
}

bool hasAVX512ifma() {
#if defined(__x86_64__) || defined(__i386__)
  return __builtin_cpu_supports("avx512ifma");
#else
  return false;
#endif
}

uint64_t pdep_u64(uint64_t value, uint64_t mask) {
  return _pdep_u64(value, mask);
}

uint64_t pext_u64(uint64_t value, uint64_t mask) {
  return _pext_u64(value, mask);
}

}  // namespace ompsu

