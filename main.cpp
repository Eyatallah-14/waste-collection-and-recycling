#include "mainwindow.h"
#include "Loginwindow.h"

#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QPalette>
#include <QStyle>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Prefer DirectShow on Windows, but keep other backends available.
    // On some MinGW/MSYS OpenCV builds, DSHOW is missing or unstable.
    qputenv("OPENCV_VIDEOIO_PRIORITY_DSHOW", "1");
    qputenv("OPENCV_VIDEOIO_PRIORITY_MSMF", "0");
    qputenv("OPENCV_VIDEOIO_PRIORITY_GSTREAMER", "0");

    // ── Force Fusion style ───────────────────────────────────
    a.setStyle("Fusion");

    // ── Base palette ─────────────────────────────────────────
    QPalette palette = a.palette();
    palette.setColor(QPalette::Window,          QColor("#fcf7f3"));
    palette.setColor(QPalette::WindowText,      QColor("#2C3E50"));
    palette.setColor(QPalette::Base,            QColor("#ffffff"));
    palette.setColor(QPalette::AlternateBase,   QColor("#F7F8FA"));
    palette.setColor(QPalette::Text,            QColor("#2C3E50"));
    palette.setColor(QPalette::ButtonText,      QColor("#2C3E50"));
    palette.setColor(QPalette::ToolTipBase,     QColor("#ffffff"));
    palette.setColor(QPalette::ToolTipText,     QColor("#2C3E50"));
    palette.setColor(QPalette::PlaceholderText, QColor("#7B8794"));
    palette.setColor(QPalette::Active,   QPalette::WindowText, QColor("#2C3E50"));
    palette.setColor(QPalette::Inactive, QPalette::WindowText, QColor("#2C3E50"));
    a.setPalette(palette);

    qDebug() << "Available drivers:" << QSqlDatabase::drivers();

    // ── Oracle ODBC Connection ───────────────────────────────
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Driver={Oracle in XE};Dbq=XE;Uid=LOUAY;Pwd=Louay123;");

    if (!db.open()) {
        qDebug() << "Database connection failed:" << db.lastError().text();
        return -1;
    }
    qDebug() << "Database connected successfully.";

    // ── Windows ──────────────────────────────────────────────
    LoginWindow *loginWindow = new LoginWindow();
    MainWindow  *mainWindow  = new MainWindow();

    // loginSuccessful now carries (int id, QString name, bool isAdmin)
    QObject::connect(loginWindow, &LoginWindow::loginSuccessful,
                     [mainWindow](int /*id*/, const QString &/*name*/, bool isAdmin) {
                         mainWindow->setAdminPrivileges(isAdmin);
                         mainWindow->show();
                     });

    loginWindow->show();
    return a.exec();
}
