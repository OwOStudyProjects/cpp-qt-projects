#include "platform/linux/LinuxSystemMonitor.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QMap>
#include <QtCore/QRegularExpression>
#include <QtCore/QTextStream>

#include <algorithm>

namespace mv::platform {
namespace {

using mv::core::MemorySnapshot;
using mv::core::ProcessInfo;
using mv::core::ProcessState;
using mv::core::SystemSnapshot;

quint64 parseKbLine(const QString& line) {
    const QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    if (parts.size() < 2) {
        return 0;
    }
    bool ok = false;
    const quint64 valueKb = parts[1].toULongLong(&ok);
    return ok ? valueKb * 1024ULL : 0ULL;
}

QMap<QString, quint64> readMeminfo() {
    QMap<QString, quint64> values;
    QFile file("/proc/meminfo");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return values;
    }

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        const QString line = stream.readLine();
        const int sep = line.indexOf(':');
        if (sep <= 0) {
            continue;
        }
        values.insert(line.left(sep), parseKbLine(line));
    }
    return values;
}

ProcessState parseState(QChar code) {
    switch (code.toLatin1()) {
    case 'R':
        return ProcessState::Active;
    case 'S':
    case 'D':
        return ProcessState::Sleeping;
    case 'I':
        return ProcessState::Idle;
    default:
        return ProcessState::Unknown;
    }
}

QVector<ProcessInfo> readProcesses(quint64 totalBytes) {
    QVector<ProcessInfo> processes;
    const QDir procDir("/proc");
    const QFileInfoList entries = procDir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QFileInfo& entry : entries) {
        bool pidOk = false;
        const qint64 pid = entry.fileName().toLongLong(&pidOk);
        if (!pidOk) {
            continue;
        }

        QFile statusFile(entry.absoluteFilePath() + "/status");
        if (!statusFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            continue;
        }

        ProcessInfo info;
        info.pid = pid;
        QTextStream stream(&statusFile);
        while (!stream.atEnd()) {
            const QString line = stream.readLine();
            if (line.startsWith("Name:")) {
                info.name = line.section(':', 1).trimmed();
            } else if (line.startsWith("State:")) {
                const QString stateField = line.section(':', 1).trimmed();
                info.state = stateField.isEmpty() ? ProcessState::Unknown : parseState(stateField.front());
            } else if (line.startsWith("VmRSS:")) {
                info.memoryBytes = parseKbLine(line);
            }
        }

        if (info.name.isEmpty()) {
            info.name = QStringLiteral("pid_%1").arg(pid);
        }
        if (totalBytes > 0) {
            info.memoryPercent = static_cast<double>(info.memoryBytes) * 100.0 / static_cast<double>(totalBytes);
        }
        processes.push_back(info);
    }

    std::sort(processes.begin(), processes.end(), [](const ProcessInfo& left, const ProcessInfo& right) {
        if (left.memoryBytes == right.memoryBytes) {
            return left.pid < right.pid;
        }
        return left.memoryBytes > right.memoryBytes;
    });
    return processes;
}

}  // namespace

SystemSnapshot LinuxSystemMonitor::capture() {
    SystemSnapshot snapshot;
    snapshot.platformName = QStringLiteral("Linux");

    const auto values = readMeminfo();
    MemorySnapshot memory;
    memory.totalBytes = values.value("MemTotal");
    memory.availableBytes = values.value("MemAvailable");
    memory.freeBytes = values.value("MemFree");
    memory.cacheBytes = values.value("Cached") + values.value("Buffers") + values.value("SReclaimable");
    memory.activeBytes = values.value("Active");
    memory.inactiveBytes = values.value("Inactive");
    memory.usedBytes = memory.totalBytes > memory.availableBytes ? memory.totalBytes - memory.availableBytes : 0;
    if (memory.totalBytes > 0) {
        memory.usedPercent = static_cast<double>(memory.usedBytes) * 100.0 / static_cast<double>(memory.totalBytes);
    }

    snapshot.memory = memory;
    snapshot.processes = readProcesses(memory.totalBytes);
    snapshot.statusMessage = QStringLiteral("已从 /proc 采集 Linux 实时内存与进程信息");
    return snapshot;
}

}  // namespace mv::platform
