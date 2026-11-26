#pragma once

#include "platform/IMemoryOptimizer.h"
#include "platform/ISystemMonitor.h"

#include <memory>

namespace mv::platform {

std::unique_ptr<ISystemMonitor> createSystemMonitor();
std::unique_ptr<IMemoryOptimizer> createMemoryOptimizer();

}  // namespace mv::platform
