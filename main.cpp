#include <QApplication>
#include <QScreen>
#include "logindialog.h"
#include "mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Exam Seating System");
    app.setApplicationVersion("1.0");

    LoginDialog login;
    if (login.exec() != QDialog::Accepted) return 0;

    MainWindow win;
    // Center on screen (Qt6 compatible)
    win.show();
    auto screen = QGuiApplication::primaryScreen()->availableGeometry();
    win.move((screen.width()  - win.width())  / 2,
             (screen.height() - win.height()) / 2);

    return app.exec();
}
