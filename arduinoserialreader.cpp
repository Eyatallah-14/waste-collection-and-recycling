#include "arduinoserialreader.h"
#include <QDebug>

static constexpr int BUFFER_MAX = 4096;
static constexpr int WATCHDOG_MS = 3000;

ArduinoSerialReader::ArduinoSerialReader(QObject *parent)
    : QObject(parent)
    , m_port(new QSerialPort(this))
    , m_watchdog(new QTimer(this))
{
    m_dernDonnees = {-1, 0, "ERREUR", false};

    connect(m_port, &QSerialPort::readyRead, this, &ArduinoSerialReader::onLectureDisponible);
    connect(m_port, &QSerialPort::errorOccurred, this, &ArduinoSerialReader::onErreurPort);
    connect(m_watchdog, &QTimer::timeout, this, &ArduinoSerialReader::onVerificationConnexion);
    m_watchdog->setInterval(WATCHDOG_MS);
}

ArduinoSerialReader::~ArduinoSerialReader()
{
    deconnecter();
}

bool ArduinoSerialReader::connecterPort(const QString &nomPort, int baudRate)
{
    if (m_port->isOpen()) {
        m_port->close();
        m_watchdog->stop();
    }

    m_port->setPortName(nomPort);
    m_port->setBaudRate(baudRate);
    m_port->setDataBits(QSerialPort::Data8);
    m_port->setParity(QSerialPort::NoParity);
    m_port->setStopBits(QSerialPort::OneStop);
    m_port->setFlowControl(QSerialPort::NoFlowControl);

    if (!m_port->open(QIODevice::ReadOnly)) {
        emit erreurConnexion(
            QString("Impossible d'ouvrir %1 : %2")
                .arg(nomPort, m_port->errorString()));
        return false;
    }

    m_bufferLecture.clear();
    m_port->clear();
    m_watchdog->start();

    qDebug() << "[Arduino] Connecte sur" << nomPort << "a" << baudRate << "baud";
    return true;
}

void ArduinoSerialReader::deconnecter()
{
    m_watchdog->stop();
    if (m_port && m_port->isOpen()) {
        m_port->close();
        qDebug() << "[Arduino] Deconnecte";
    }
    m_bufferLecture.clear();
}

bool ArduinoSerialReader::estConnecte() const
{
    return m_port && m_port->isOpen();
}

QString ArduinoSerialReader::portActuel() const
{
    return m_port ? m_port->portName() : QString();
}

QStringList ArduinoSerialReader::listerPorts()
{
    QStringList liste;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        liste << info.portName();
    }
    return liste;
}

QStringList ArduinoSerialReader::listerPortsAvecDetails()
{
    QStringList liste;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        QString desc = info.portName();
        if (!info.description().isEmpty())
            desc += " - " + info.description();
        if (!info.manufacturer().isEmpty())
            desc += " (" + info.manufacturer() + ")";
        liste << desc;
    }
    return liste;
}

void ArduinoSerialReader::onLectureDisponible()
{
    if (m_bufferLecture.size() > BUFFER_MAX) {
        qWarning() << "[Arduino] Buffer trop long, nettoyage.";
        viderBuffer();
    }

    m_bufferLecture += QString::fromUtf8(m_port->readAll());

    m_bufferLecture.replace("\r\n", "\n");
    m_bufferLecture.replace("\r",   "\n");

    while (m_bufferLecture.contains("---\n")) {
        int idx     = m_bufferLecture.indexOf("---\n");
        QString bloc = m_bufferLecture.left(idx + 4);
        m_bufferLecture.remove(0, idx + 4);

        DonneesArduino donnees;
        if (parseBloc(bloc, donnees)) {
            m_dernDonnees = donnees;
            emit donneesRecues(donnees);

            if (donnees.statut == "PLEINE") {
                emit alertePoubelleRemplie(donnees.tauxRemplissage);
            }
        } else {
            qDebug() << "[Arduino] Bloc invalide ignore :" << bloc.left(80);
        }
    }
}

void ArduinoSerialReader::onErreurPort(QSerialPort::SerialPortError erreur)
{
    if (erreur == QSerialPort::NoError) return;

    QString msg;
    switch (erreur) {
    case QSerialPort::ResourceError:
        msg = "Peripherique deconnecte (cable USB debranche ?)";
        break;
    case QSerialPort::PermissionError:
        msg = "Permission refusee sur le port";
        break;
    case QSerialPort::DeviceNotFoundError:
        msg = "Port introuvable";
        break;
    default:
        msg = m_port->errorString();
        break;
    }

    qWarning() << "[Arduino] Erreur port :" << msg;

    m_watchdog->stop();
    if (m_port->isOpen()) m_port->close();
    m_bufferLecture.clear();

    emit erreurConnexion(msg);
    emit connexionPerdue();
}

void ArduinoSerialReader::onVerificationConnexion()
{
    if (!m_port->isOpen()) {
        qWarning() << "[Arduino] Connexion perdue (watchdog).";
        m_watchdog->stop();
        m_bufferLecture.clear();
        emit connexionPerdue();
        emit erreurConnexion("Connexion perdue");
    }
}

void ArduinoSerialReader::viderBuffer()
{
    if (m_bufferLecture.size() > 256)
        m_bufferLecture = m_bufferLecture.right(256);
    if (m_port && m_port->isOpen())
        m_port->clear();
}

bool ArduinoSerialReader::parseBloc(const QString &bloc, DonneesArduino &out)
{
    out.estValide       = false;
    out.distanceCm      = -1;
    out.tauxRemplissage = 0;
    out.statut          = "ERREUR";

    bool aDistance = false;
    bool aTaux     = false;
    bool aStatut   = false;

    const QStringList lignes = bloc.split('\n', Qt::SkipEmptyParts);
    for (const QString &ligne : lignes) {
        const QString l = ligne.trimmed();

        if (l.startsWith("DISTANCE:")) {
            bool ok;
            int val = l.mid(9).toInt(&ok);
            if (ok) {
                out.distanceCm = val;
                aDistance = true;
            }
        }
        else if (l.startsWith("TAUX:")) {
            bool ok;
            int val = l.mid(5).toInt(&ok);
            if (ok && val >= 0 && val <= 100) {
                out.tauxRemplissage = val;
                aTaux = true;
            }
        }
        else if (l.startsWith("STATUT:")) {
            QString s = l.mid(7).toUpper();
            if (s == "OK" || s == "ATTENTION" || s == "PLEINE" || s == "ERREUR") {
                out.statut = s;
                aStatut    = true;
            }
        }
    }

    out.estValide = aDistance && aTaux && aStatut &&
                    (out.statut == "OK" || out.statut == "ATTENTION" || out.statut == "PLEINE");

    return out.estValide;
}
