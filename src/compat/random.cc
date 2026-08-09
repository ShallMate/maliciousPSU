#include "ompsu/crypto/rand/rand.h"

#include "cryptoTools/Crypto/PRNG.h"

namespace ompsu::crypto {
namespace {

osuCrypto::PRNG& ThreadLocalPrng() {
  thread_local osuCrypto::PRNG prng(osuCrypto::sysRandomSeed());
  return prng;
}

}  // namespace

uint128_t FastRandU128() { return ThreadLocalPrng().get<uint128_t>(); }

uint64_t FastRandU64() { return ThreadLocalPrng().get<uint64_t>(); }

dynamic_bitset<uint128_t> RandBits(size_t bit_count) {
  dynamic_bitset<uint128_t> result(bit_count);
  uint64_t word = 0;
  for (size_t i = 0; i < bit_count; ++i) {
    if ((i & 63U) == 0) {
      word = FastRandU64();
    }
    result[i] = ((word >> (i & 63U)) & 1U) != 0;
  }
  return result;
}

}  // namespace ompsu::crypto

