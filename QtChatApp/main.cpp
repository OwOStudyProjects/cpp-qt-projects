#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用样式
    app.setStyle("Fusion");

    MainWindow window;
    window.setWindowTitle("OwOChat");
    window.resize(1000, 700);
    window.show();

    return app.exec();
}
