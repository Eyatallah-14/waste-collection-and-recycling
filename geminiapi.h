#ifndef GEMINIAPI_H
#define GEMINIAPI_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

// ============================================================
// GeminiApi — Client REST pour l'API Google Gemini
//
// Rôle : chatbot expert en écologie, recyclage et conseils
//        éco-responsables pour l'application EcoLoop.
//
// Utilise QNetworkAccessManager pour les appels HTTP asynchrones.
// Maintient un historique de conversation pour le contexte.
// ============================================================
class GeminiApi : public QObject
{
    Q_OBJECT

public:
    explicit GeminiApi(QObject *parent = nullptr);
    ~GeminiApi();

    /// Définir la clé API Gemini
    void setApiKey(const QString &apiKey);

    /// Envoyer un message utilisateur et recevoir la réponse via signal
    void sendMessage(const QString &userMessage);

    /// Vider l'historique de conversation
    void clearHistory();

signals:
    /// Émis quand la réponse de Gemini est reçue
    void responseReceived(const QString &response);

    /// Émis en cas d'erreur réseau ou API
    void errorOccurred(const QString &errorMessage);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QString buildSystemPrompt() const;
    QJsonDocument buildRequestBody(const QString &userMessage);

    QNetworkAccessManager *m_manager;
    QString m_apiKey;

    // Historique de conversation (paires role/texte)
    struct Message {
        QString role;   // "user" ou "model"
        QString text;
    };
    QList<Message> m_history;

    static const int MAX_HISTORY_SIZE = 20; // garder les 20 derniers échanges
};

#endif // GEMINIAPI_H
