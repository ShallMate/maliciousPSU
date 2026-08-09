#include "ompsu/crypto/hash/hash_utils.h"

#include <blake3.h>

namespace ompsu::crypto {

std::array<uint8_t, 32> Blake3(ByteContainerView data) {
  std::array<uint8_t, 32> digest{};
  blake3_hasher hasher;
  blake3_hasher_init(&hasher);
  blake3_hasher_update(&hasher, data.data(), data.size());
  blake3_hasher_finalize(&hasher, digest.data(), digest.size());
  return digest;
}

}  // namespace ompsu::crypto

