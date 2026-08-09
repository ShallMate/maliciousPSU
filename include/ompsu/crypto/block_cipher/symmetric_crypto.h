#pragma once

#include <cstdint>

#include "absl/types/span.h"
#include "cryptoTools/Crypto/AES.h"
#include "ompsu/base/byte_container_view.h"
#include "ompsu/base/int128.h"

namespace ompsu::crypto {

class SymmetricCrypto {
 public:
  enum class CryptoType : int { AES128_ECB };

  SymmetricCrypto(CryptoType type, uint128_t key, uint128_t iv = 0);
  SymmetricCrypto(CryptoType type, ByteContainerView key,
                  ByteContainerView iv);

  static constexpr int BlockSize() { return 16; }

  void Encrypt(absl::Span<const uint8_t> plaintext,
               absl::Span<uint8_t> ciphertext) const;
  void Encrypt(absl::Span<const uint128_t> plaintext,
               absl::Span<uint128_t> ciphertext) const;
  uint128_t Encrypt(uint128_t plaintext) const;

 private:
  osuCrypto::AES aes_;
};

}  // namespace ompsu::crypto

