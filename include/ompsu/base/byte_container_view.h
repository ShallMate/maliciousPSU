#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <type_traits>

#include "absl/types/span.h"
#include "ompsu/base/buffer.h"

namespace ompsu {

class ByteContainerView : public absl::Span<const uint8_t> {
 public:
  using absl::Span<const uint8_t>::Span;

  template <typename T, std::enable_if_t<sizeof(T) == 1, int> = 0>
  ByteContainerView(const T* data, size_t size)
      : absl::Span<const uint8_t>(reinterpret_cast<const uint8_t*>(data),
                                  size) {}

  ByteContainerView(const void* data, size_t size)
      : absl::Span<const uint8_t>(static_cast<const uint8_t*>(data), size) {}

  template <typename Container,
            std::enable_if_t<sizeof(typename Container::value_type) == 1,
                             int> = 0>
  ByteContainerView(const Container& value)
      : absl::Span<const uint8_t>(
            reinterpret_cast<const uint8_t*>(value.data()), value.size()) {}

  explicit ByteContainerView(const Buffer& value)
      : absl::Span<const uint8_t>(value.data<uint8_t>(), value.size()) {}

  ByteContainerView(const char* text)
      : absl::Span<const uint8_t>(reinterpret_cast<const uint8_t*>(text),
                                  text == nullptr ? 0 : std::strlen(text)) {}

  operator std::string_view() const {
    return {reinterpret_cast<const char*>(data()), size()};
  }
};

}  // namespace ompsu

