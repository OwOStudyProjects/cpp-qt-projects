#pragma once

#include <QtCore/QString>
#include <QtCore/QVector>

namespace mv::core {

enum class ProcessState {
    Active,
    Idle,
    Sleeping,
    Unknown,
};

struct ProcessInfo {
    QString name;
    qint64 pid = 0;
    quint64 memoryBytes = 0;
    double memoryPercent = 0.0;
    ProcessState state = ProcessState::Unknown;
};

struct MemorySnapshot {
    quint64 totalBytes = 0;
    quint64 usedBytes = 0;
    quint64 availableBytes = 0;
    quint64 freeBytes = 0;
    quint64 cacheBytes = 0;
    quint64 activeBytes = 0;
    quint64 inactiveBytes = 0;
    double usedPercent = 0.0;
};

struct SystemSnapshot {
    MemorySnapshot memory;
    QVector<ProcessInfo> processes;
    QString platformName;
    QString statusMessage;
};

QString processStateToDisplay(ProcessState state);
QString bytesToDisplay(quint64 bytes);

}  // namespace mv::core
