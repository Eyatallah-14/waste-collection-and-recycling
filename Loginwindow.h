#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

namespace Ui { class LoginWindow; }

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    int     loggedInId()   const { return m_loggedId;   }
    QString loggedInName() const { return m_loggedName; }

signals:
    // emitted on success; carries employee ID + full name
    void loginSuccessful(int employeeId, const QString &employeeName);

private slots:
    void on_loginButton_clicked();
    void on_faceRecognitionButton_clicked();

private:
    void showError(const QString &msg);
    void onFaceLoginAccepted(int id, const QString &name);

    Ui::LoginWindow *ui;

    int     m_loggedId   = -1;
    QString m_loggedName;

    QLabel *m_errorLabel = nullptr;
};

#endif // LOGINWINDOW_H
