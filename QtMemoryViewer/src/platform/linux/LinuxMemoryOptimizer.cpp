#include "platform/linux/LinuxMemoryOptimizer.h"

#include <malloc.h>

namespace mv::platform {

OptimizationResult LinuxMemoryOptimizer::optimize() {
    const int trimmed = malloc_trim(0);
    OptimizationResult result;
    result.success = trimmed != 0;
    result.message = trimmed != 0
        ? QStringLiteral("已尝试回收当前应用可释放堆内存。系统级缓存回收默认未执行，以避免高风险操作。")
        : QStringLiteral("未发现当前应用可立即回收的堆内存。系统级缓存回收需要更高权限，当前保持安全模式。");
    return result;
}

}  // namespace mv::platform
