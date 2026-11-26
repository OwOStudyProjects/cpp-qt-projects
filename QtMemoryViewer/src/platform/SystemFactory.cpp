#include "platform/SystemFactory.h"

#if defined(_WIN32)
#include "platform/windows/WindowsMemoryOptimizer.h"
#include "platform/windows/WindowsSystemMonitor.h"
#else
#include "platform/linux/LinuxMemoryOptimizer.h"
#include "platform/linux/LinuxSystemMonitor.h"
#endif

namespace mv::platform {

std::unique_ptr<ISystemMonitor> createSystemMonitor() {
#if defined(_WIN32)
    return std::make_unique<WindowsSystemMonitor>();
#else
    return std::make_unique<LinuxSystemMonitor>();
#endif
}

std::unique_ptr<IMemoryOptimizer> createMemoryOptimizer() {
#if defined(_WIN32)
    return std::make_unique<WindowsMemoryOptimizer>();
#else
    return std::make_unique<LinuxMemoryOptimizer>();
#endif
}

}  // namespace mv::platform
