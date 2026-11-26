#pragma once

#include "app/MainController.h"
#include "ui/models/ProcessTableModel.h"
#include "ui/widgets/MemoryDonutWidget.h"

#include <QtWidgets/QMainWindow>

class QLabel;
class QPushButton;
class QSpinBox;
class QTableView;
class QWidget;

namespace mv::ui {

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(mv::app::MainController* controller, QWidget* parent = nullptr);

private slots:
    void applySnapshot(const mv::core::SystemSnapshot& snapshot);
    void showOptimizationResult(const mv::platform::OptimizationResult& result);
    void toggleTheme();

private:
    void buildUi();
    QWidget* buildSummaryCard(const QString& title, QLabel*& valueLabel);
    void applyTheme(bool darkMode);

    mv::app::MainController* controller_ = nullptr;
    ProcessTableModel* tableModel_ = nullptr;
    MemoryDonutWidget* donutWidget_ = nullptr;
    QLabel* platformLabel_ = nullptr;
    QLabel* totalValueLabel_ = nullptr;
    QLabel* usedValueLabel_ = nullptr;
    QLabel* availableValueLabel_ = nullptr;
    QLabel* activeValueLabel_ = nullptr;
    QLabel* statusLabel_ = nullptr;
    QSpinBox* refreshSpinBox_ = nullptr;
    QTableView* processTable_ = nullptr;
    QPushButton* themeButton_ = nullptr;
    bool darkMode_ = false;
};

}  // namespace mv::ui
