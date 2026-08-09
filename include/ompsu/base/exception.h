#pragma once

#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include "fmt/format.h"

namespace ompsu {

class Exception : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class RuntimeError : public Exception {
 public:
  using Exception::Exception;
};

class EnforceNotMet : public Exception {
 public:
  using Exception::Exception;
};

namespace internal {

inline std::string Format() { return {}; }

template <typename... Args>
inline std::string Format(std::string_view format, Args&&... args) {
  return fmt::vformat(format, fmt::make_format_args(args...));
}

inline std::string ErrorMessage(const char* file, int line,
                                std::string_view condition,
                                std::string detail) {
  return fmt::format("[{}:{}] {}{}{}", file, line, condition,
                     detail.empty() ? "" : ": ", detail);
}

}  // namespace internal
}  // namespace ompsu

#define OMPSU_THROW(...)                                                       \
  throw ::ompsu::RuntimeError(::ompsu::internal::ErrorMessage(                  \
      __FILE__, __LINE__, "exception", ::ompsu::internal::Format(__VA_ARGS__)))

#define OMPSU_ENFORCE(condition, ...)                                          \
  do {                                                                        \
    if (!(condition)) {                                                       \
      throw ::ompsu::EnforceNotMet(::ompsu::internal::ErrorMessage(             \
          __FILE__, __LINE__, #condition,                                     \
          ::ompsu::internal::Format(__VA_ARGS__)));                            \
    }                                                                         \
  } while (false)

