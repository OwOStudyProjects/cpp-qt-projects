#include "platform/windows/WindowsSystemMonitor.h"

#ifdef _WIN32

#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>

#include <algorithm>

namespace mv::platform {
namespace {

using mv::core::MemorySnapshot;
using mv::core::ProcessInfo;
using mv::core::ProcessState;
using mv::core::SystemSnapshot;

QVector<ProcessInfo> readProcesses(quint64 totalBytes) {
    QVector<ProcessInfo> processes;
    HANDLE snapshotHandle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshotHandle == INVALID_HANDLE_VALUE) {
        return processes;
    }

    PROCESSENTRY32W processEntry;
    processEntry.dwSize = sizeof(PROCESSENTRY32W);
    if (!Process32FirstW(snapshotHandle, &processEntry)) {
        CloseHandle(snapshotHandle);
        return processes;
    }

    do {
        ProcessInfo info;
        info.pid = static_cast<qint64>(processEntry.th32ProcessID);
        info.name = QString::fromWCharArray(processEntry.szExeFile);
        info.state = ProcessState::Active;

        HANDLE processHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processEntry.th32ProcessID);
        if (processHandle != nullptr) {
            PROCESS_MEMORY_COUNTERS counters;
            if (GetProcessMemoryInfo(processHandle, &counters, sizeof(counters))) {
                info.memoryBytes = static_cast<quint64>(counters.WorkingSetSize);
                if (totalBytes > 0) {
                    info.memoryPercent = static_cast<double>(info.memoryBytes) * 100.0 / static_cast<double>(totalBytes);
                }
                info.state = info.memoryBytes > 1024 * 1024 ? ProcessState::Active : ProcessState::Idle;
            }
            CloseHandle(processHandle);
        }

        processes.push_back(info);
    } while (Process32NextW(snapshotHandle, &processEntry));

    CloseHandle(snapshotHandle);

    std::sort(processes.begin(), processes.end(), [](const ProcessInfo& left, const ProcessInfo& right) {
        if (left.memoryBytes == right.memoryBytes) {
            return left.pid < right.pid;
        }
        return left.memoryBytes > right.memoryBytes;
    });
    return processes;
}

}  // namespace

SystemSnapshot WindowsSystemMonitor::capture() {
    SystemSnapshot snapshot;
    snapshot.platformName = QStringLiteral("Windows");

    MEMORYSTATUSEX memoryStatus;
    memoryStatus.dwLength = sizeof(memoryStatus);
    GlobalMemoryStatusEx(&memoryStatus);

    PERFORMANCE_INFORMATION performanceInfo;
    performanceInfo.cb = sizeof(performanceInfo);
    GetPerformanceInfo(&performanceInfo, sizeof(performanceInfo));

    MemorySnapshot memory;
    memory.totalBytes = memoryStatus.ullTotalPhys;
    memory.availableBytes = memoryStatus.ullAvailPhys;
    memory.usedBytes = memory.totalBytes > memory.availableBytes ? memory.totalBytes - memory.availableBytes : 0;
    memory.freeBytes = memory.availableBytes;
    memory.cacheBytes = static_cast<quint64>(performanceInfo.SystemCache) * static_cast<quint64>(performanceInfo.PageSize);
    memory.activeBytes = memory.usedBytes > memory.cacheBytes ? memory.usedBytes - memory.cacheBytes : memory.usedBytes;
    memory.inactiveBytes = memory.cacheBytes;
    memory.usedPercent = static_cast<double>(memoryStatus.dwMemoryLoad);

    snapshot.memory = memory;
    snapshot.processes = readProcesses(memory.totalBytes);
    snapshot.statusMessage = QStringLiteral("已从 Windows API 采集物理内存与进程工作集信息");
    return snapshot;
}

}  // namespace mv::platform

#else

namespace mv::platform {

mv::core::SystemSnapshot WindowsSystemMonitor::capture() {
    return {};
}

}  // namespace mv::platform

#endif
