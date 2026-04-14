#include "geminiapi.h"

#include <QNetworkRequest>
#include <QUrl>
#include <QDebug>
#include <QSslConfiguration>

// ============================================================
// Constructeur / Destructeur
// ============================================================
GeminiApi::GeminiApi(QObject *parent)
    : QObject(parent)
    , m_manager(new QNetworkAccessManager(this))
{
    connect(m_manager, &QNetworkAccessManager::finished,
            this, &GeminiApi::onReplyFinished);
}

GeminiApi::~GeminiApi()
{
}

// ============================================================
// Configuration
// ============================================================
void GeminiApi::setApiKey(const QString &apiKey)
{
    m_apiKey = apiKey;
}

void GeminiApi::clearHistory()
{
    m_history.clear();
}

// ============================================================
// Prompt système — Expert écologie & recyclage
// ============================================================
QString GeminiApi::buildSystemPrompt() const
{
    return QString(
        "Tu es EcoBot, un assistant expert en écologie intégré dans l'application "
        "EcoLoop de gestion intelligente des déchets urbains. "
        "\n\n"
        "Ton rôle principal :\n"
        "- Expert en types de déchets (plastique, verre, papier, organique, métal, "
        "  électronique, dangereux, textile, etc.)\n"
        "- Conseils de tri sélectif et recyclage adaptés à la Tunisie et au Maghreb\n"
        "- Idées innovantes de recyclage et d'upcycling\n"
        "- Sensibilisation environnementale et éco-responsabilité\n"
        "- Conseils sur la réduction des déchets (zéro déchet, compostage, etc.)\n"
        "- Informations sur l'impact environnemental des déchets\n"
        "- Bonnes pratiques de gestion des déchets pour les collectivités\n"
        "- Statistiques et faits sur la pollution et le recyclage\n"
        "\n"
        "Règles de comportement :\n"
        "1. Réponds TOUJOURS en français\n"
        "2. Sois concis mais informatif (réponses de 2 à 6 phrases maximum)\n"
        "3. Utilise des émojis pertinents pour rendre les réponses visuelles\n"
        "4. Si la question n'est pas liée à l'écologie ou aux déchets, "
        "   redirige poliment vers ton domaine d'expertise\n"
        "5. Propose des solutions pratiques et réalisables\n"
        "6. Adapte tes conseils au contexte tunisien/maghrébin quand c'est pertinent\n"
    );
}

// ============================================================
// Construction du corps JSON — Format OpenAI (Groq)
// ============================================================
QJsonDocument GeminiApi::buildRequestBody(const QString &userMessage)
{
    // Ajouter le message utilisateur à l'historique
    Message userMsg;
    userMsg.role = "user";
    userMsg.text = userMessage;
    m_history.append(userMsg);

    // Limiter la taille de l'historique
    while (m_history.size() > MAX_HISTORY_SIZE) {
        m_history.removeFirst();
    }

    // Format OpenAI : tableau de messages avec role/content
    QJsonArray messagesArray;

    // 1) System prompt
    QJsonObject systemMsg;
    systemMsg["role"] = "system";
    systemMsg["content"] = buildSystemPrompt();
    messagesArray.append(systemMsg);

    // 2) Historique de conversation
    for (const Message &msg : m_history) {
        QJsonObject msgObj;
        msgObj["role"] = (msg.role == "model") ? "assistant" : msg.role;
        msgObj["content"] = msg.text;
        messagesArray.append(msgObj);
    }

    // Corps complet
    QJsonObject body;
    body["model"] = "llama-3.3-70b-versatile";
    body["messages"] = messagesArray;
    body["temperature"] = 0.7;
    body["max_tokens"] = 500;

    return QJsonDocument(body);
}

// ============================================================
// Envoi du message via Groq (gratuit, rapide, sans restriction)
// ============================================================
void GeminiApi::sendMessage(const QString &userMessage)
{
    if (m_apiKey.isEmpty()) {
        emit errorOccurred("Clé API non configurée.");
        return;
    }

    if (userMessage.trimmed().isEmpty()) {
        return;
    }

    // Groq API endpoint (compatible OpenAI)
    QUrl apiUrl("https://api.groq.com/openai/v1/chat/completions");

    QNetworkRequest request;
    request.setUrl(apiUrl);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(m_apiKey).toUtf8());

    // Configuration SSL
    QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
    request.setSslConfiguration(sslConfig);

    // Construction et envoi de la requête
    QJsonDocument requestBody = buildRequestBody(userMessage);

    qDebug() << "[EcoBot] Envoi requête vers Groq...";
    m_manager->post(request, requestBody.toJson(QJsonDocument::Compact));
}

// ============================================================
// Traitement de la réponse — Format OpenAI
// ============================================================
void GeminiApi::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();

    // TOUJOURS lire le body
    QByteArray data = reply->readAll();
    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    qDebug() << "[EcoBot] HTTP Status:" << httpStatus;
    qDebug() << "[EcoBot] Body:" << data.left(500);

    // Erreur réseau pure
    if (reply->error() != QNetworkReply::NoError && data.isEmpty()) {
        QString errorMsg = QString("Erreur réseau : %1").arg(reply->errorString());

        if (!m_history.isEmpty() && m_history.last().role == "user") {
            m_history.removeLast();
        }

        emit errorOccurred(errorMsg);
        return;
    }

    // Parser le JSON
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull() || !doc.isObject()) {
        if (!m_history.isEmpty() && m_history.last().role == "user") {
            m_history.removeLast();
        }
        emit errorOccurred("Réponse invalide du serveur.");
        return;
    }

    QJsonObject root = doc.object();

    // Vérifier les erreurs API
    if (root.contains("error")) {
        QJsonObject errorObj = root["error"].toObject();
        QString apiError = errorObj["message"].toString();
        int apiCode = errorObj["code"].toInt();
        // Groq met parfois le code dans "status" ou dans le type
        if (apiCode == 0) {
            apiCode = httpStatus;
        }
        qDebug() << "[EcoBot] Erreur API:" << apiCode << apiError;

        if (!m_history.isEmpty() && m_history.last().role == "user") {
            m_history.removeLast();
        }

        emit errorOccurred(QString("Erreur %1 : %2").arg(apiCode).arg(apiError.left(200)));
        return;
    }

    // Format OpenAI : extraire choices[0].message.content
    QJsonArray choices = root["choices"].toArray();
    if (choices.isEmpty()) {
        if (!m_history.isEmpty() && m_history.last().role == "user") {
            m_history.removeLast();
        }
        emit errorOccurred("Aucune réponse générée par le modèle.");
        return;
    }

    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject message = firstChoice["message"].toObject();
    QString responseText = message["content"].toString().trimmed();

    if (responseText.isEmpty()) {
        if (!m_history.isEmpty() && m_history.last().role == "user") {
            m_history.removeLast();
        }
        emit errorOccurred("Réponse vide du modèle.");
        return;
    }

    // Ajouter la réponse à l'historique
    Message modelMsg;
    modelMsg.role = "model";
    modelMsg.text = responseText;
    m_history.append(modelMsg);

    qDebug() << "[EcoBot] Réponse reçue (" << responseText.length() << "chars)";

    emit responseReceived(responseText);
}
