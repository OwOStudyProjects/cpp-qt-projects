#include "ui/widgets/MemoryDonutWidget.h"

#include <QtCore/QRectF>
#include <QtGui/QPainter>

namespace mv::ui {

MemoryDonutWidget::MemoryDonutWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumHeight(260);
}

void MemoryDonutWidget::setSnapshot(const mv::core::MemorySnapshot& snapshot) {
    snapshot_ = snapshot;
    update();
}

void MemoryDonutWidget::setDarkMode(bool enabled) {
    darkMode_ = enabled;
    update();
}

void MemoryDonutWidget::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);

    const QColor panelBackground = darkMode_ ? QColor("#1d232b") : QColor("#f5f7fa");
    const QColor ringBase = darkMode_ ? QColor("#3a4350") : QColor("#d8e2ec");
    const QColor ringUsed = darkMode_ ? QColor("#4fa3ff") : QColor("#246bce");
    const QColor centerFill = darkMode_ ? QColor("#151a22") : QColor("#ffffff");
    const QColor titleColor = darkMode_ ? QColor("#b7c2d4") : QColor("#4b5d73");
    const QColor percentColor = darkMode_ ? QColor("#f4f8ff") : QColor("#142338");
    const QColor detailColor = darkMode_ ? QColor("#c3d0e2") : QColor("#51637a");

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), panelBackground);

    const QRectF chartRect = rect().adjusted(18, 18, -18, -18);
    const int side = static_cast<int>(qMin(chartRect.width(), chartRect.height()) - 36);
    const QRectF donutRect((width() - side) / 2.0, 26.0, side, side);

    painter.setPen(QPen(ringBase, 18));
    painter.drawArc(donutRect, 0, 360 * 16);

    painter.setPen(QPen(ringUsed, 18));
    painter.drawArc(donutRect, 90 * 16, static_cast<int>(-snapshot_.usedPercent / 100.0 * 360.0 * 16.0));

    const QRectF centerRect = donutRect.adjusted(26, 26, -26, -26);
    painter.setPen(Qt::NoPen);
    painter.setBrush(centerFill);
    painter.drawEllipse(centerRect);

    const QRectF titleRect(centerRect.left(), centerRect.top() + 16, centerRect.width(), 34);
    const QRectF percentRect(centerRect.left(), centerRect.top() + 46, centerRect.width(), 54);

    QFont titleFont("Segoe UI");
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.setPen(titleColor);
    painter.drawText(titleRect, Qt::AlignCenter, QStringLiteral("物理内存"));

    QFont percentFont("Segoe UI");
    percentFont.setPointSize(25);
    percentFont.setBold(true);
    painter.setFont(percentFont);
    painter.setPen(percentColor);
    painter.drawText(percentRect, Qt::AlignCenter, QStringLiteral("%1%").arg(QString::number(snapshot_.usedPercent, 'f', 1)));

    QFont detailFont("Segoe UI");
    detailFont.setPointSize(10);
    painter.setFont(detailFont);
    painter.setPen(detailColor);
    const QString summary = QStringLiteral("已用 %1\n可用 %2")
        .arg(mv::core::bytesToDisplay(snapshot_.usedBytes), mv::core::bytesToDisplay(snapshot_.availableBytes));
    painter.drawText(QRectF(0, donutRect.bottom() + 10, width(), 52), Qt::AlignCenter, summary);
}

}  // namespace mv::ui
