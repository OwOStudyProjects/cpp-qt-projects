#pragma once

#include "core/models/SystemSnapshot.h"

#include <QtCore/QAbstractTableModel>

namespace mv::ui {

class ProcessTableModel final : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit ProcessTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

    void setProcesses(QVector<mv::core::ProcessInfo> processes);

private:
    QVector<mv::core::ProcessInfo> processes_;
};

}  // namespace mv::ui
