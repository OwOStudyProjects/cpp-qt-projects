#pragma once

#include "platform/IMemoryOptimizer.h"

namespace mv::platform {

class WindowsMemoryOptimizer final : public IMemoryOptimizer {
public:
    OptimizationResult optimize() override;
};

}  // namespace mv::platform
