#include "Loginwindow.h"
#include "ui_loginwindow.h"
#include "facelogindialog.h"
#include "smtp.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QSqlDatabase>
#include <QSqlDriver>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

namespace {
const QString kResetSmtpEmail = "louayfkiri06@gmail.com";
const QString kResetSmtpAppPassword = "brcy efnp gxea gapf";
}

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
    m_errorLabel->setGeometry(150, 350, 400, 30);
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setStyleSheet(
        "color: #c0392b; font-size: 11pt; font-weight: 600;"
        "background: transparent;");
    m_errorLabel->setVisible(false);

    QLabel *forgotPassword = new QLabel(
        "<a href='forgot' style='color:#d63031;text-decoration:none;'>Mot de passe oublie ?</a>",
        ui->rightPanel);
    forgotPassword->setGeometry(150, 344, 400, 20);
    forgotPassword->setAlignment(Qt::AlignCenter);
    forgotPassword->setTextFormat(Qt::RichText);
    forgotPassword->setTextInteractionFlags(Qt::TextBrowserInteraction);
    forgotPassword->setOpenExternalLinks(false);
    forgotPassword->setCursor(Qt::PointingHandCursor);
    connect(forgotPassword, &QLabel::linkActivated,
            this, &LoginWindow::onForgotPasswordClicked);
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
        "SELECT ID_EMPLOYE, NOM, PRENOM, ROLE "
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
        m_loggedRole = q.value(3).toString().trimmed();
        m_isAdmin    = isAdminRole(m_loggedRole);

        m_errorLabel->setVisible(false);
        emit loginSuccessful(m_loggedId, m_loggedName, m_isAdmin);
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
    m_loggedRole = roleForEmployeeId(m_loggedId);
    m_isAdmin    = isAdminRole(m_loggedRole);
    emit loginSuccessful(m_loggedId, m_loggedName, m_isAdmin);
    close();
}

void LoginWindow::onForgotPasswordClicked()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Mot de passe oublie");
    dialog.setModal(true);
    dialog.setFixedWidth(420);

    QVBoxLayout *root = new QVBoxLayout(&dialog);
    QLabel *hint = new QLabel("Entrez votre email pour recevoir un mot de passe temporaire.");
    hint->setWordWrap(true);

    QLineEdit *emailEdit = new QLineEdit();
    emailEdit->setPlaceholderText("email@domaine.com");

    QLabel *statusLabel = new QLabel();
    statusLabel->setStyleSheet("color:#c0392b; font-size:10pt;");

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Envoyer");
    buttons->button(QDialogButtonBox::Cancel)->setText("Annuler");

    root->addWidget(hint);
    root->addWidget(emailEdit);
    root->addWidget(statusLabel);
    root->addWidget(buttons);

    connect(buttons->button(QDialogButtonBox::Cancel), &QPushButton::clicked,
            &dialog, &QDialog::reject);

    connect(buttons->button(QDialogButtonBox::Ok), &QPushButton::clicked, this, [&]() {
        const QString email = emailEdit->text().trimmed();
        if (email.isEmpty()) {
            statusLabel->setText("Veuillez saisir un email valide.");
            return;
        }

        QString errorMessage;
        if (!resetPasswordAndSendEmail(email, &errorMessage)) {
            statusLabel->setText(errorMessage);
            return;
        }

        QMessageBox::information(this,
                                 "Mot de passe temporaire envoye",
                                 "Un mot de passe temporaire a ete envoye a votre adresse email.");
        dialog.accept();
    });

    dialog.exec();
}

QString LoginWindow::generateTemporaryPassword() const
{
    static const QString charset = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789";
    QString out;
    out.reserve(10);

    for (int i = 0; i < 10; ++i) {
        const int index = QRandomGenerator::global()->bounded(charset.size());
        out.append(charset.at(index));
    }
    return out;
}

bool LoginWindow::resetPasswordAndSendEmail(const QString &email, QString *errorMessage)
{
    if (kResetSmtpAppPassword == "YOUR_16_CHAR_APP_PASSWORD") {
        if (errorMessage) {
            *errorMessage = "Configurez le mot de passe d'application Gmail dans le code avant utilisation.";
        }
        return false;
    }

    QSqlQuery selectQuery;
    selectQuery.prepare(
        "SELECT ID_EMPLOYE, NOM, PRENOM "
        "FROM EMPLOYE "
        "WHERE LOWER(EMAIL) = LOWER(:email)");
    selectQuery.bindValue(":email", email);

    if (!selectQuery.exec()) {
        if (errorMessage) {
            *errorMessage = "Erreur DB: " + selectQuery.lastError().text();
        }
        return false;
    }

    if (!selectQuery.next()) {
        if (errorMessage) {
            *errorMessage = "Aucun compte trouve avec cet email.";
        }
        return false;
    }

    const int employeeId = selectQuery.value(0).toInt();
    const QString fullName = selectQuery.value(1).toString().trimmed() + " "
                           + selectQuery.value(2).toString().trimmed();
    const QString temporaryPassword = generateTemporaryPassword();

    QSqlDatabase db = QSqlDatabase::database();
    const bool hasTransaction = db.isValid() && db.isOpen() && db.driver()
                              && db.driver()->hasFeature(QSqlDriver::Transactions)
                              && db.transaction();

    QSqlQuery updateQuery;
    updateQuery.prepare(
        "UPDATE EMPLOYE "
        "SET MOT_DE_PASSE = :pwd "
        "WHERE ID_EMPLOYE = :id");
    updateQuery.bindValue(":pwd", temporaryPassword);
    updateQuery.bindValue(":id", employeeId);

    if (!updateQuery.exec()) {
        if (hasTransaction) {
            db.rollback();
        }
        if (errorMessage) {
            *errorMessage = "Impossible de mettre a jour le mot de passe: " + updateQuery.lastError().text();
        }
        return false;
    }

    SmtpClient smtp;
    smtp.setHost("smtp.gmail.com", 587);
    QString smtpPassword = kResetSmtpAppPassword;
    smtpPassword.remove(' ');
    smtp.setCredentials(kResetSmtpEmail, smtpPassword);
    smtp.setFrom(kResetSmtpEmail, "Smart Waste App");
    smtp.setTo({email});
    smtp.setSubject("Mot de passe temporaire - Smart Waste App");

    const QString htmlBody = QString(
                                 "<h3>Bonjour %1,</h3>"
                                 "<p>Votre mot de passe temporaire est :</p>"
                                 "<p style='font-size:18px;font-weight:bold;color:#8e944e;'>%2</p>"
                                 "<p>Connectez-vous puis changez-le des que possible.</p>")
                                 .arg(fullName.trimmed().isEmpty() ? "Utilisateur" : fullName)
                                 .arg(temporaryPassword);
    smtp.setBody(htmlBody);

    if (!smtp.send()) {
        if (hasTransaction) {
            db.rollback();
        }
        if (errorMessage) {
            *errorMessage = "Echec envoi email: " + smtp.lastError();
        }
        return false;
    }

    if (hasTransaction && !db.commit()) {
        if (errorMessage) {
            *errorMessage = "Echec validation DB: " + db.lastError().text();
        }
        return false;
    }

    return true;
}

QString LoginWindow::roleForEmployeeId(int employeeId) const
{
    QSqlQuery q;
    q.prepare("SELECT ROLE FROM EMPLOYE WHERE ID_EMPLOYE = :id");
    q.bindValue(":id", employeeId);
    if (!q.exec() || !q.next()) {
        return QString();
    }
    return q.value(0).toString().trimmed();
}

bool LoginWindow::isAdminRole(const QString &role) const
{
    const QString normalized = role.trimmed().toLower();
    return normalized == "admin" || normalized.contains("administrateur");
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
