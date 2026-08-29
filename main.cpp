#include <QApplication>
#include "ui/main_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;

    window.resize(400, 180);

    window.setWindowTitle(
        "Screen Panel"
    );

    window.show();

    return app.exec();
}
