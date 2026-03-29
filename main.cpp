#include "mainwindow.h"
#include "Loginwindow.h"
#include "connection.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Database connection via Singleton
    Connection::createInstance().createconnect();

    // Create login window
    LoginWindow *loginWindow = new LoginWindow();
    MainWindow *mainWindow = new MainWindow();

    // Connect login success signal to show main window
    QObject::connect(loginWindow, &LoginWindow::loginSuccessful, [mainWindow]() {
        mainWindow->show();
    });

    // Show login window first
    loginWindow->show();

    return a.exec();
}
