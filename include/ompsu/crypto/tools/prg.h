#pragma once

#include <cstddef>
#include <cstring>
#include <type_traits>

#include "absl/types/span.h"
#include "cryptoTools/Crypto/PRNG.h"
#include "ompsu/base/int128.h"

namespace ompsu::crypto {

template <typename T, size_t BatchSize = 16>
class Prg {
 public:
  explicit Prg(uint128_t seed = 0) : prng_(ToBlock(seed)) {}

  T operator()() { return prng_.template get<T>(); }

  template <typename Value,
            std::enable_if_t<std::is_trivially_copyable_v<Value>, int> = 0>
  void Fill(absl::Span<Value> output) {
    prng_.get(output.data(), output.size() * sizeof(Value));
  }

 private:
  static osuCrypto::block ToBlock(uint128_t value) {
    osuCrypto::block block;
    std::memcpy(&block, &value, sizeof(value));
    return block;
  }

  osuCrypto::PRNG prng_;
};

}  // namespace ompsu::crypto
