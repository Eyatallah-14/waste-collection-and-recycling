#ifndef SMTP_H
#define SMTP_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QSslSocket>

// ============================================================
// SmtpClient — Client SMTP avec STARTTLS (Gmail compatible)
//
// Utilise QSslSocket pour la communication chiffree.
// Protocole : connexion TCP → EHLO → STARTTLS → AUTH LOGIN → envoi
// ============================================================
class SmtpClient : public QObject
{
    Q_OBJECT

public:
    explicit SmtpClient(QObject *parent = nullptr);
    ~SmtpClient();

    // Configuration du serveur
    void setHost(const QString &host, int port = 587);
    void setCredentials(const QString &user, const QString &password);

    // Composition du mail
    void setFrom(const QString &from, const QString &displayName = "");
    void setTo(const QStringList &recipients);
    void setSubject(const QString &subject);
    void setBody(const QString &htmlBody);

    // Envoi (bloquant — appeler depuis un slot ou QThread si besoin)
    bool send();

    // Dernier message d'erreur
    QString lastError() const { return m_lastError; }

signals:
    void emailSent(bool success, const QString &message);

private:
    // Lecture d'une reponse SMTP (attend le code attendu)
    bool waitForResponse(int expectedCode);
    bool sendCommand(const QString &cmd, int expectedCode);

    QSslSocket *m_socket;

    QString m_host;
    int     m_port;
    QString m_user;
    QString m_password;
    QString m_from;
    QString m_fromName;
    QStringList m_to;
    QString m_subject;
    QString m_body;
    QString m_lastError;
    QString m_responseText;
};

#endif // SMTP_H
