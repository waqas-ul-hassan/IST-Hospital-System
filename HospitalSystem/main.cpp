#include <QApplication>
#include <QScreen>
#include "mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("IST Hospital System");
    app.setOrganizationName("IST");

    MainWindow window;

    QScreen* screen = QGuiApplication::primaryScreen();
    window.resize(1280, 800);
    if (screen) {
        QRect sg = screen->availableGeometry();
        int x = qMax(sg.x(), sg.x() + (sg.width()  - window.width())  / 2);
        int y = qMax(sg.y(), sg.y() + (sg.height() - window.height()) / 2);
        window.move(x, y);
    }

    window.show();

    return app.exec();
}
