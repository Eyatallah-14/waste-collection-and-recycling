#include "smtp.h"

#include <QDebug>
#include <QDateTime>
#include <QByteArray>

// ============================================================
// Constructeur / Destructeur
// ============================================================
SmtpClient::SmtpClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QSslSocket(this))
    , m_host("smtp.gmail.com")
    , m_port(587)
{
}

SmtpClient::~SmtpClient()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
    }
}

// ============================================================
// Setters
// ============================================================
void SmtpClient::setHost(const QString &host, int port)
{
    m_host = host;
    m_port = port;
}

void SmtpClient::setCredentials(const QString &user, const QString &password)
{
    m_user     = user;
    m_password = password;
}

void SmtpClient::setFrom(const QString &from, const QString &displayName)
{
    m_from     = from;
    m_fromName = displayName;
}

void SmtpClient::setTo(const QStringList &recipients)
{
    m_to = recipients;
}

void SmtpClient::setSubject(const QString &subject)
{
    m_subject = subject;
}

void SmtpClient::setBody(const QString &htmlBody)
{
    m_body = htmlBody;
}

// ============================================================
// waitForResponse — Lit la reponse SMTP et verifie le code
// ============================================================
bool SmtpClient::waitForResponse(int expectedCode)
{
    if (!m_socket->waitForReadyRead(30000)) {
        m_lastError = "Timeout en attente de reponse du serveur SMTP.";
        qDebug() << "[SMTP] Timeout";
        return false;
    }

    m_responseText = "";
    // Lire toutes les lignes disponibles (reponses multi-lignes possibles)
    while (m_socket->canReadLine()) {
        m_responseText += m_socket->readLine();
    }
    // S'il reste des donnees non terminees par \n
    if (m_socket->bytesAvailable() > 0) {
        m_responseText += m_socket->readAll();
    }

    qDebug() << "[SMTP] Reponse:" << m_responseText.trimmed();

    // Extraire le code numerique (3 premiers caracteres)
    int code = m_responseText.left(3).toInt();
    if (code != expectedCode) {
        m_lastError = QString("Code SMTP inattendu : %1 (attendu %2)\n%3")
                          .arg(code).arg(expectedCode).arg(m_responseText.trimmed());
        qDebug() << "[SMTP] ERREUR:" << m_lastError;
        return false;
    }
    return true;
}

// ============================================================
// sendCommand — Envoie une commande et attend la reponse
// ============================================================
bool SmtpClient::sendCommand(const QString &cmd, int expectedCode)
{
    qDebug() << "[SMTP] Envoi:" << cmd.trimmed();
    m_socket->write((cmd + "\r\n").toUtf8());
    m_socket->flush();
    return waitForResponse(expectedCode);
}

// ============================================================
// send() — Sequence complete d'envoi SMTP avec STARTTLS
//
// 1. Connexion TCP au port 587
// 2. Lecture du banner (220)
// 3. EHLO
// 4. STARTTLS → passage en mode SSL
// 5. EHLO (re-envoi apres TLS)
// 6. AUTH LOGIN (base64)
// 7. MAIL FROM / RCPT TO / DATA
// 8. Corps du message (headers + HTML)
// 9. QUIT
// ============================================================
bool SmtpClient::send()
{
    m_lastError.clear();

    if (m_to.isEmpty()) {
        m_lastError = "Aucun destinataire specifie.";
        return false;
    }

    // ── 1. Connexion TCP ──
    qDebug() << "[SMTP] Connexion a" << m_host << ":" << m_port;
    m_socket->connectToHost(m_host, m_port);
    if (!m_socket->waitForConnected(30000)) {
        m_lastError = "Impossible de se connecter a " + m_host + ":" + QString::number(m_port)
                      + "\n" + m_socket->errorString();
        return false;
    }

    // ── 2. Banner 220 ──
    if (!waitForResponse(220)) return false;

    // ── 3. EHLO ──
    if (!sendCommand("EHLO localhost", 250)) return false;

    // ── 4. STARTTLS ──
    if (!sendCommand("STARTTLS", 220)) return false;

    // Passage en mode TLS
    m_socket->startClientEncryption();
    if (!m_socket->waitForEncrypted(30000)) {
        m_lastError = "Echec du chiffrement TLS : " + m_socket->errorString();
        return false;
    }
    qDebug() << "[SMTP] TLS actif";

    // ── 5. EHLO apres TLS ──
    if (!sendCommand("EHLO localhost", 250)) return false;

    // ── 6. AUTH LOGIN ──
    if (!sendCommand("AUTH LOGIN", 334)) return false;

    // Envoi username en base64
    if (!sendCommand(m_user.toUtf8().toBase64(), 334)) return false;

    // Envoi password en base64
    if (!sendCommand(m_password.toUtf8().toBase64(), 235)) return false;

    qDebug() << "[SMTP] Authentification reussie";

    // ── 7. MAIL FROM ──
    if (!sendCommand("MAIL FROM:<" + m_from + ">", 250)) return false;

    // ── RCPT TO (pour chaque destinataire) ──
    for (const QString &to : m_to) {
        if (!sendCommand("RCPT TO:<" + to.trimmed() + ">", 250)) return false;
    }

    // ── 8. DATA ──
    if (!sendCommand("DATA", 354)) return false;

    // Construction du message avec headers MIME
    QString fromHeader = m_fromName.isEmpty()
                             ? m_from
                             : ("\"" + m_fromName + "\" <" + m_from + ">");
    QString toHeader = m_to.join(", ");
    QString date = QDateTime::currentDateTimeUtc().toString("ddd, dd MMM yyyy HH:mm:ss +0000");

    QString message;
    message += "Date: " + date + "\r\n";
    message += "From: " + fromHeader + "\r\n";
    message += "To: " + toHeader + "\r\n";
    message += "Subject: =?UTF-8?B?" + m_subject.toUtf8().toBase64() + "?=\r\n";
    message += "MIME-Version: 1.0\r\n";
    message += "Content-Type: text/html; charset=UTF-8\r\n";
    message += "Content-Transfer-Encoding: 8bit\r\n";
    message += "\r\n";
    message += m_body + "\r\n";
    message += ".\r\n";  // Fin du DATA

    qDebug() << "[SMTP] Envoi du corps du message...";
    m_socket->write(message.toUtf8());
    m_socket->flush();

    if (!waitForResponse(250)) return false;

    // ── 9. QUIT ──
    sendCommand("QUIT", 221);

    m_socket->disconnectFromHost();
    qDebug() << "[SMTP] Email envoye avec succes !";

    emit emailSent(true, "Email envoye avec succes !");
    return true;
}
