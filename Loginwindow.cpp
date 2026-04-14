#include "Loginwindow.h"
#include "ui_loginwindow.h"
#include "facelogindialog.h"

#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

// ============================================================
//  CONSTRUCTOR
// ============================================================
LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    setWindowTitle("EcoLoop - Connexion");
    setFixedSize(1200, 700);

    // Dynamic error label (sits below the password field)
    m_errorLabel = new QLabel(ui->rightPanel);
    m_errorLabel->setGeometry(150, 340, 400, 30);
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setStyleSheet(
        "color: #c0392b; font-size: 11pt; font-weight: 600;"
        "background: transparent;");
    m_errorLabel->setVisible(false);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

// ============================================================
//  EMAIL / PASSWORD LOGIN
// ============================================================
void LoginWindow::on_loginButton_clicked()
{
    QString email = ui->emailLineEdit->text().trimmed();
    QString pass  = ui->passwordLineEdit->text();

    if (email.isEmpty() || pass.isEmpty()) {
        showError("Veuillez saisir votre email et mot de passe.");
        return;
    }

    // Query DB — EMPLOYE table
    QSqlQuery q;
    q.prepare(
        "SELECT ID_EMPLOYE, NOM, PRENOM "
        "FROM   EMPLOYE "
        "WHERE  EMAIL = :email AND MOT_DE_PASSE = :mdp"
    );
    q.bindValue(":email", email);
    q.bindValue(":mdp",   pass);

    if (!q.exec()) {
        showError("Erreur base de donnees: " + q.lastError().text());
        return;
    }

    if (q.next()) {
        m_loggedId   = q.value(0).toInt();
        m_loggedName = q.value(1).toString().trimmed()
                       + " " + q.value(2).toString().trimmed();

        m_errorLabel->setVisible(false);
        emit loginSuccessful(m_loggedId, m_loggedName);
        close();
    } else {
        showError("Email ou mot de passe incorrect.");
        ui->passwordLineEdit->clear();
        ui->passwordLineEdit->setFocus();
    }
}

// ============================================================
//  FACE RECOGNITION LOGIN
// ============================================================
void LoginWindow::on_faceRecognitionButton_clicked()
{
    FaceLoginDialog dlg(this);
    connect(&dlg, &FaceLoginDialog::loginAccepted,
            this,  &LoginWindow::onFaceLoginAccepted);
    dlg.exec();  // blocks until accepted or rejected
}

void LoginWindow::onFaceLoginAccepted(int id, const QString &name)
{
    m_loggedId   = id;
    m_loggedName = name;
    emit loginSuccessful(m_loggedId, m_loggedName);
    close();
}

// ============================================================
//  HELPERS
// ============================================================
void LoginWindow::showError(const QString &msg)
{
    if (!m_errorLabel) return;
    m_errorLabel->setText(msg);
    m_errorLabel->setVisible(true);

    // Brief shake animation using a timer sequence
    int origX = m_errorLabel->x();
    QTimer::singleShot(0,   [=]{ m_errorLabel->move(origX - 6, m_errorLabel->y()); });
    QTimer::singleShot(60,  [=]{ m_errorLabel->move(origX + 6, m_errorLabel->y()); });
    QTimer::singleShot(120, [=]{ m_errorLabel->move(origX - 4, m_errorLabel->y()); });
    QTimer::singleShot(180, [=]{ m_errorLabel->move(origX + 4, m_errorLabel->y()); });
    QTimer::singleShot(240, [=]{ m_errorLabel->move(origX,     m_errorLabel->y()); });
}
