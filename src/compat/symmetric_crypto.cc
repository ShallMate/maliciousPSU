#include "ompsu/crypto/block_cipher/symmetric_crypto.h"

#include <cstring>

#include "ompsu/base/exception.h"

namespace ompsu::crypto {
namespace {

osuCrypto::block ToBlock(uint128_t value) {
  osuCrypto::block block;
  std::memcpy(&block, &value, sizeof(value));
  return block;
}

uint128_t FromBlock(const osuCrypto::block& block) {
  uint128_t value = 0;
  std::memcpy(&value, &block, sizeof(value));
  return value;
}

uint128_t ReadKey(ByteContainerView key) {
  OMPSU_ENFORCE(key.size() == sizeof(uint128_t),
                "AES-128 key size mismatch: {}", key.size());
  uint128_t value = 0;
  std::memcpy(&value, key.data(), sizeof(value));
  return value;
}

}  // namespace

SymmetricCrypto::SymmetricCrypto(CryptoType type, uint128_t key, uint128_t)
    : aes_(ToBlock(key)) {
  OMPSU_ENFORCE(type == CryptoType::AES128_ECB,
                "only AES-128-ECB is supported");
}

SymmetricCrypto::SymmetricCrypto(CryptoType type, ByteContainerView key,
                                 ByteContainerView)
    : SymmetricCrypto(type, ReadKey(key)) {}

void SymmetricCrypto::Encrypt(absl::Span<const uint8_t> plaintext,
                              absl::Span<uint8_t> ciphertext) const {
  OMPSU_ENFORCE(plaintext.size() == ciphertext.size() &&
                    plaintext.size() % sizeof(uint128_t) == 0,
                "AES buffers must have equal block-aligned sizes");
  for (size_t offset = 0; offset < plaintext.size();
       offset += sizeof(uint128_t)) {
    uint128_t input = 0;
    std::memcpy(&input, plaintext.data() + offset, sizeof(input));
    const uint128_t output = Encrypt(input);
    std::memcpy(ciphertext.data() + offset, &output, sizeof(output));
  }
}

void SymmetricCrypto::Encrypt(absl::Span<const uint128_t> plaintext,
                              absl::Span<uint128_t> ciphertext) const {
  OMPSU_ENFORCE(plaintext.size() == ciphertext.size(),
                "AES block count mismatch");
  for (size_t i = 0; i < plaintext.size(); ++i) {
    ciphertext[i] = Encrypt(plaintext[i]);
  }
}

uint128_t SymmetricCrypto::Encrypt(uint128_t plaintext) const {
  return FromBlock(aes_.ecbEncBlock(ToBlock(plaintext)));
}

}  // namespace ompsu::crypto

