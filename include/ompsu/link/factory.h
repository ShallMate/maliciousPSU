#pragma once

#include <memory>

#include "ompsu/link/context.h"

namespace ompsu::link {

class FactoryBrpc {
 public:
  std::shared_ptr<Context> CreateContext(const ContextDesc& desc,
                                         size_t rank) const {
    return Context::Connect(desc, rank);
  }
};

}  // namespace ompsu::link

