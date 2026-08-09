#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ompsu {

template <typename Block = uint64_t>
class dynamic_bitset {
 public:
  explicit dynamic_bitset(size_t size = 0) : bits_(size, false) {}

  size_t size() const { return bits_.size(); }
  std::vector<bool>::reference operator[](size_t index) { return bits_[index]; }
  bool operator[](size_t index) const { return bits_[index]; }

 private:
  std::vector<bool> bits_;
};

}  // namespace ompsu

