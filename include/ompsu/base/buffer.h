#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>
#include <vector>

#include "ompsu/base/exception.h"

namespace ompsu {

class Buffer final {
 public:
  using value_type = std::byte;

  Buffer() = default;
  explicit Buffer(int64_t size) { resize(size); }
  Buffer(const void* data, size_t size) : bytes_(size) {
    if (size != 0) {
      std::memcpy(bytes_.data(), data, size);
    }
  }

  template <typename Container,
            std::enable_if_t<sizeof(typename Container::value_type) == 1,
                             int> = 0>
  explicit Buffer(const Container& value)
      : Buffer(value.data(), value.size()) {}

  template <typename T = void>
  T* data() {
    return reinterpret_cast<T*>(bytes_.data());
  }

  template <typename T = void>
  const T* data() const {
    return reinterpret_cast<const T*>(bytes_.data());
  }

  int64_t size() const { return static_cast<int64_t>(bytes_.size()); }
  int64_t capacity() const { return static_cast<int64_t>(bytes_.capacity()); }
  bool empty() const { return bytes_.empty(); }

  void resize(int64_t size) {
    OMPSU_ENFORCE(size >= 0, "negative buffer size={}", size);
    bytes_.resize(static_cast<size_t>(size));
  }

  void reserve(int64_t size) {
    OMPSU_ENFORCE(size >= 0, "negative buffer capacity={}", size);
    bytes_.reserve(static_cast<size_t>(size));
  }

  operator std::string_view() const {
    return {reinterpret_cast<const char*>(bytes_.data()), bytes_.size()};
  }

 private:
  std::vector<std::byte> bytes_;
};

}  // namespace ompsu

