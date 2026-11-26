#include "platform/windows/WindowsMemoryOptimizer.h"

#ifdef _WIN32

#include <windows.h>
#include <psapi.h>

namespace mv::platform {

OptimizationResult WindowsMemoryOptimizer::optimize() {
    OptimizationResult result;
    HANDLE currentProcess = GetCurrentProcess();
    const BOOL ok = EmptyWorkingSet(currentProcess);
    result.success = ok == TRUE;
    result.message = ok == TRUE
        ? QStringLiteral("已尝试压缩当前应用工作集。出于安全考虑，未执行系统范围的强制内存回收。")
        : QStringLiteral("当前应用工作集压缩失败，可能受系统策略限制。");
    return result;
}

}  // namespace mv::platform

#else

namespace mv::platform {

OptimizationResult WindowsMemoryOptimizer::optimize() {
    return {};
}

}  // namespace mv::platform

#endif
