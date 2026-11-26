#pragma once

#include "core/models/SystemSnapshot.h"

#include <QtWidgets/QWidget>

namespace mv::ui {

class MemoryDonutWidget final : public QWidget {
    Q_OBJECT

public:
    explicit MemoryDonutWidget(QWidget* parent = nullptr);
    void setSnapshot(const mv::core::MemorySnapshot& snapshot);
    void setDarkMode(bool enabled);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    mv::core::MemorySnapshot snapshot_;
    bool darkMode_ = false;
};

}  // namespace mv::ui
