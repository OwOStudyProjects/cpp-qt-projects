#pragma once

#include "platform/IMemoryOptimizer.h"
#include "platform/ISystemMonitor.h"

#include <QtCore/QObject>
#include <QtCore/QTimer>

#include <memory>

namespace mv::app {

class MainController final : public QObject {
    Q_OBJECT

public:
    explicit MainController(std::unique_ptr<mv::platform::ISystemMonitor> monitor,
                            std::unique_ptr<mv::platform::IMemoryOptimizer> optimizer,
                            QObject* parent = nullptr);

    void start();
    int refreshIntervalMs() const;

public slots:
    void refresh();
    void setRefreshIntervalMs(int intervalMs);
    void optimizeMemory();

signals:
    void snapshotUpdated(const mv::core::SystemSnapshot& snapshot);
    void optimizationFinished(const mv::platform::OptimizationResult& result);

private:
    std::unique_ptr<mv::platform::ISystemMonitor> monitor_;
    std::unique_ptr<mv::platform::IMemoryOptimizer> optimizer_;
    QTimer refreshTimer_;
};

}  // namespace mv::app
