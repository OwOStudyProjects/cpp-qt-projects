#include "ui/MainWindow.h"

#include <QtWidgets/QAbstractItemView>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

namespace mv::ui {
namespace {

QLabel* createCardValueLabel() {
    auto* label = new QLabel;
    label->setObjectName("cardValue");
    return label;
}

QString buildMainStyle(bool darkMode) {
    const QString windowBg = darkMode ? "#0f141b" : "#f2f6fb";
    const QString panelBg = darkMode ? "#1b2430" : "#ffffff";
    const QString cardBg = darkMode ? "#222f3d" : "#ffffff";
    const QString titleText = darkMode ? "#e7f1ff" : "#12253b";
    const QString normalText = darkMode ? "#c7d4e8" : "#3d536b";
    const QString mutedText = darkMode ? "#93a6c2" : "#667d96";
    const QString accent = darkMode ? "#4fa3ff" : "#1f6ed4";
    const QString accentHover = darkMode ? "#66b1ff" : "#2d7ce0";
    const QString border = darkMode ? "#344457" : "#d6e1ee";
    const QString tableAlt = darkMode ? "#223143" : "#eef4fb";
    const QString headerBg = darkMode ? "#2b3a4d" : "#e5edf7";
    const QString inputBg = darkMode ? "#1a2430" : "#f8fbff";

    return QStringLiteral(
        "#rootWindow { background: %1; }"
        "#titleLabel { color: %2; font-size: 34px; font-weight: 800; }"
        "#platformLabel { color: %4; font-size: 14px; }"
        "#leftPanel, #rightPanel { background: %3; border: 1px solid %9; border-radius: 16px; }"
        "#summaryCard { background: %5; border: 1px solid %9; border-radius: 14px; }"
        "#cardTitle { color: %4; font-size: 13px; font-weight: 600; }"
        "#cardValue { color: %2; font-size: 32px; font-weight: 800; }"
        "#tableTitle { color: %2; font-size: 24px; font-weight: 750; }"
        "#statusLabel { color: %6; font-size: 13px; }"
        "QLabel { color: %6; }"
        "QPushButton#optimizeButton { background: %7; color: #ffffff; border: none; border-radius: 10px; padding: 10px 16px; font-weight: 700; }"
        "QPushButton#optimizeButton:hover { background: %8; }"
        "QPushButton#themeButton { background: transparent; color: %6; border: 1px solid %9; border-radius: 10px; padding: 8px 12px; font-weight: 600; }"
        "QPushButton#themeButton:hover { color: %2; border-color: %7; }"
        "QSpinBox { color: %6; background: %12; border: 1px solid %9; border-radius: 8px; padding: 3px 8px; }"
        "QTableView { background: %3; color: %2; alternate-background-color: %10; gridline-color: %9; border: 1px solid %9; border-radius: 10px; selection-background-color: %7; selection-color: #ffffff; }"
        "QHeaderView::section { background: %11; color: %2; padding: 8px; border: none; font-weight: 700; }"
        "QScrollBar:vertical { background: %3; width: 11px; margin: 0; }"
        "QScrollBar::handle:vertical { background: %9; min-height: 30px; border-radius: 5px; }"
    )
        .arg(windowBg, titleText, panelBg, mutedText, cardBg, normalText, accent, accentHover, border, tableAlt, headerBg, inputBg);
}

}  // namespace

MainWindow::MainWindow(mv::app::MainController* controller, QWidget* parent)
    : QMainWindow(parent),
      controller_(controller),
      tableModel_(new ProcessTableModel(this)) {
    buildUi();

    connect(controller_, &mv::app::MainController::snapshotUpdated, this, &MainWindow::applySnapshot);
    connect(controller_, &mv::app::MainController::optimizationFinished, this, &MainWindow::showOptimizationResult);
}

void MainWindow::buildUi() {
    setWindowTitle(QStringLiteral("Memory Viewer"));
    resize(1280, 840);

    auto* central = new QWidget(this);
    central->setObjectName("rootWindow");
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(18, 18, 18, 18);
    rootLayout->setSpacing(16);

    auto* topLayout = new QHBoxLayout;
    auto* titleBlock = new QVBoxLayout;

    auto* titleLabel = new QLabel(QStringLiteral("实时系统物理内存监控"));
    titleLabel->setObjectName("titleLabel");
    platformLabel_ = new QLabel(QStringLiteral("平台检测中"));
    platformLabel_->setObjectName("platformLabel");

    titleBlock->addWidget(titleLabel);
    titleBlock->addWidget(platformLabel_);

    themeButton_ = new QPushButton(QStringLiteral("切换深色模式"));
    themeButton_->setObjectName("themeButton");

    topLayout->addLayout(titleBlock);
    topLayout->addStretch();
    topLayout->addWidget(themeButton_);
    rootLayout->addLayout(topLayout);

    auto* cardLayout = new QHBoxLayout;
    cardLayout->setSpacing(12);
    cardLayout->addWidget(buildSummaryCard(QStringLiteral("总内存"), totalValueLabel_));
    cardLayout->addWidget(buildSummaryCard(QStringLiteral("已使用"), usedValueLabel_));
    cardLayout->addWidget(buildSummaryCard(QStringLiteral("可用"), availableValueLabel_));
    cardLayout->addWidget(buildSummaryCard(QStringLiteral("活动内存"), activeValueLabel_));
    rootLayout->addLayout(cardLayout);

    auto* bodyLayout = new QHBoxLayout;
    bodyLayout->setSpacing(16);

    auto* leftPanel = new QFrame;
    leftPanel->setObjectName("leftPanel");
    auto* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(16, 16, 16, 16);
    leftLayout->setSpacing(12);

    donutWidget_ = new MemoryDonutWidget;
    leftLayout->addWidget(donutWidget_);

    auto* controlsLayout = new QHBoxLayout;
    auto* optimizeButton = new QPushButton(QStringLiteral("优化当前内存"));
    optimizeButton->setObjectName("optimizeButton");

    refreshSpinBox_ = new QSpinBox;
    refreshSpinBox_->setRange(500, 10000);
    refreshSpinBox_->setSingleStep(500);
    refreshSpinBox_->setValue(controller_->refreshIntervalMs());
    refreshSpinBox_->setSuffix(QStringLiteral(" ms"));

    controlsLayout->addWidget(optimizeButton);
    controlsLayout->addStretch();
    controlsLayout->addWidget(new QLabel(QStringLiteral("刷新频率")));
    controlsLayout->addWidget(refreshSpinBox_);
    leftLayout->addLayout(controlsLayout);

    statusLabel_ = new QLabel(QStringLiteral("等待首次采集"));
    statusLabel_->setObjectName("statusLabel");
    statusLabel_->setWordWrap(true);
    leftLayout->addWidget(statusLabel_);

    auto* rightPanel = new QFrame;
    rightPanel->setObjectName("rightPanel");
    auto* rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(16, 16, 16, 16);
    rightLayout->setSpacing(12);

    auto* tableTitle = new QLabel(QStringLiteral("系统进程"));
    tableTitle->setObjectName("tableTitle");
    rightLayout->addWidget(tableTitle);

    processTable_ = new QTableView;
    processTable_->setModel(tableModel_);
    processTable_->setSortingEnabled(true);
    processTable_->setAlternatingRowColors(true);
    processTable_->verticalHeader()->hide();
    processTable_->horizontalHeader()->setStretchLastSection(true);
    processTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    processTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rightLayout->addWidget(processTable_);

    bodyLayout->addWidget(leftPanel, 2);
    bodyLayout->addWidget(rightPanel, 3);
    rootLayout->addLayout(bodyLayout);

    setCentralWidget(central);

    connect(optimizeButton, &QPushButton::clicked, controller_, &mv::app::MainController::optimizeMemory);
    connect(refreshSpinBox_, qOverload<int>(&QSpinBox::valueChanged), controller_, &mv::app::MainController::setRefreshIntervalMs);
    connect(themeButton_, &QPushButton::clicked, this, &MainWindow::toggleTheme);

    applyTheme(false);
}

QWidget* MainWindow::buildSummaryCard(const QString& title, QLabel*& valueLabel) {
    auto* frame = new QFrame;
    frame->setObjectName("summaryCard");
    auto* layout = new QVBoxLayout(frame);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);

    auto* titleLabel = new QLabel(title);
    titleLabel->setObjectName("cardTitle");
    valueLabel = createCardValueLabel();
    valueLabel->setText(QStringLiteral("--"));

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
    return frame;
}

void MainWindow::applyTheme(bool darkMode) {
    darkMode_ = darkMode;
    if (themeButton_) {
        themeButton_->setText(darkMode_ ? QStringLiteral("切换浅色模式") : QStringLiteral("切换深色模式"));
    }
    setStyleSheet(buildMainStyle(darkMode_));
    if (donutWidget_) {
        donutWidget_->setDarkMode(darkMode_);
    }
}

void MainWindow::toggleTheme() {
    applyTheme(!darkMode_);
}

void MainWindow::applySnapshot(const mv::core::SystemSnapshot& snapshot) {
    platformLabel_->setText(QStringLiteral("%1 | %2 个进程").arg(snapshot.platformName).arg(snapshot.processes.size()));
    totalValueLabel_->setText(mv::core::bytesToDisplay(snapshot.memory.totalBytes));
    usedValueLabel_->setText(QStringLiteral("%1 (%2%)")
                                 .arg(mv::core::bytesToDisplay(snapshot.memory.usedBytes))
                                 .arg(QString::number(snapshot.memory.usedPercent, 'f', 1)));
    availableValueLabel_->setText(mv::core::bytesToDisplay(snapshot.memory.availableBytes));
    activeValueLabel_->setText(mv::core::bytesToDisplay(snapshot.memory.activeBytes));
    statusLabel_->setText(snapshot.statusMessage);
    donutWidget_->setSnapshot(snapshot.memory);
    tableModel_->setProcesses(snapshot.processes);
    processTable_->sortByColumn(2, Qt::DescendingOrder);
}

void MainWindow::showOptimizationResult(const mv::platform::OptimizationResult& result) {
    QMessageBox::information(this,
                             QStringLiteral("内存优化器"),
                             result.message.isEmpty()
                                 ? QStringLiteral("未返回优化结果")
                                 : result.message);
}

}  // namespace mv::ui
