#include "ui/models/ProcessTableModel.h"

#include <algorithm>

namespace mv::core {

QString processStateToDisplay(ProcessState state) {
    switch (state) {
    case ProcessState::Active:
        return QStringLiteral("活动");
    case ProcessState::Idle:
        return QStringLiteral("闲置");
    case ProcessState::Sleeping:
        return QStringLiteral("休眠");
    default:
        return QStringLiteral("未知");
    }
}

QString bytesToDisplay(quint64 bytes) {
    static const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    double size = static_cast<double>(bytes);
    int unitIndex = 0;
    while (size >= 1024.0 && unitIndex < 4) {
        size /= 1024.0;
        ++unitIndex;
    }
    return QStringLiteral("%1 %2").arg(QString::number(size, 'f', unitIndex == 0 ? 0 : 2), units[unitIndex]);
}

}  // namespace mv::core

namespace mv::ui {

ProcessTableModel::ProcessTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int ProcessTableModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : processes_.size();
}

int ProcessTableModel::columnCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : 5;
}

QVariant ProcessTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= processes_.size()) {
        return {};
    }

    const auto& process = processes_.at(index.row());
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0:
            return process.name;
        case 1:
            return process.pid;
        case 2:
            return mv::core::bytesToDisplay(process.memoryBytes);
        case 3:
            return QStringLiteral("%1%").arg(QString::number(process.memoryPercent, 'f', 2));
        case 4:
            return mv::core::processStateToDisplay(process.state);
        default:
            return {};
        }
    }

    if (role == Qt::UserRole) {
        switch (index.column()) {
        case 0:
            return process.name.toLower();
        case 1:
            return process.pid;
        case 2:
            return QVariant::fromValue<qulonglong>(process.memoryBytes);
        case 3:
            return process.memoryPercent;
        case 4:
            return static_cast<int>(process.state);
        default:
            return {};
        }
    }

    if (role == Qt::TextAlignmentRole && index.column() != 0) {
        return Qt::AlignCenter;
    }

    return {};
}

QVariant ProcessTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }

    switch (section) {
    case 0:
        return QStringLiteral("进程名");
    case 1:
        return QStringLiteral("PID");
    case 2:
        return QStringLiteral("内存占用");
    case 3:
        return QStringLiteral("占比");
    case 4:
        return QStringLiteral("状态");
    default:
        return {};
    }
}

void ProcessTableModel::sort(int column, Qt::SortOrder order) {
    beginResetModel();
    std::sort(processes_.begin(), processes_.end(), [column, order](const auto& left, const auto& right) {
        const bool ascending = order == Qt::AscendingOrder;
        switch (column) {
        case 0:
            return ascending ? left.name.toLower() < right.name.toLower() : left.name.toLower() > right.name.toLower();
        case 1:
            return ascending ? left.pid < right.pid : left.pid > right.pid;
        case 2:
            return ascending ? left.memoryBytes < right.memoryBytes : left.memoryBytes > right.memoryBytes;
        case 3:
            return ascending ? left.memoryPercent < right.memoryPercent : left.memoryPercent > right.memoryPercent;
        case 4:
            return ascending ? static_cast<int>(left.state) < static_cast<int>(right.state)
                             : static_cast<int>(left.state) > static_cast<int>(right.state);
        default:
            return true;
        }
    });
    endResetModel();
}

void ProcessTableModel::setProcesses(QVector<mv::core::ProcessInfo> processes) {
    beginResetModel();
    processes_ = std::move(processes);
    endResetModel();
}

}  // namespace mv::ui
