

#pragma once

#include "ompsu/base/byte_container_view.h"
#include "ompsu/base/int128.h"
#include "ompsu/crypto/block_cipher/symmetric_crypto.h"

// Correlation robust hash function.
// H(x) = AES(x) + x.
namespace okvs {

class AesCrHash : public ompsu::crypto::SymmetricCrypto {
 public:
  explicit AesCrHash(uint128_t key, uint128_t iv = 0)
      : ompsu::crypto::SymmetricCrypto(
            ompsu::crypto::SymmetricCrypto::CryptoType::AES128_ECB, key, iv) {}

  AesCrHash(ompsu::ByteContainerView key, ompsu::ByteContainerView iv)
      : ompsu::crypto::SymmetricCrypto(
            ompsu::crypto::SymmetricCrypto::CryptoType::AES128_ECB, key, iv) {}

  void Hash(absl::Span<const uint8_t> plaintext,
            absl::Span<uint8_t> ciphertext) const;

  void Hash(absl::Span<const uint128_t> plaintext,
            absl::Span<uint128_t> ciphertext) const;

  uint128_t Hash(uint128_t input) const;
};

}  // namespace okvs
