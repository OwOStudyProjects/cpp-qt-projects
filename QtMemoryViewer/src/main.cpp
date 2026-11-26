#include "app/MainController.h"
#include "platform/SystemFactory.h"
#include "ui/MainWindow.h"

#include <QtWidgets/QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    mv::app::MainController controller(
        mv::platform::createSystemMonitor(),
        mv::platform::createMemoryOptimizer());

    mv::ui::MainWindow window(&controller);
    window.show();

    controller.start();
    return app.exec();
}
