#include "app/MainController.h"

namespace mv::app {

MainController::MainController(std::unique_ptr<mv::platform::ISystemMonitor> monitor,
                               std::unique_ptr<mv::platform::IMemoryOptimizer> optimizer,
                               QObject* parent)
    : QObject(parent),
      monitor_(std::move(monitor)),
      optimizer_(std::move(optimizer)) {
    refreshTimer_.setInterval(1500);
    connect(&refreshTimer_, &QTimer::timeout, this, &MainController::refresh);
}

void MainController::start() {
    refresh();
    refreshTimer_.start();
}

int MainController::refreshIntervalMs() const {
    return refreshTimer_.interval();
}

void MainController::refresh() {
    if (!monitor_) {
        return;
    }
    emit snapshotUpdated(monitor_->capture());
}

void MainController::setRefreshIntervalMs(int intervalMs) {
    refreshTimer_.setInterval(intervalMs);
    if (refreshTimer_.isActive()) {
        refreshTimer_.start();
    }
}

void MainController::optimizeMemory() {
    if (!optimizer_) {
        return;
    }
    emit optimizationFinished(optimizer_->optimize());
    refresh();
}

}  // namespace mv::app
