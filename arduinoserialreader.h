#ifndef ARDUINOSERIALREADER_H
#define ARDUINOSERIALREADER_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QString>
#include <QStringList>

struct DonneesArduino {
    int     distanceCm;
    int     tauxRemplissage;
    QString statut;
    bool    estValide;
};

class ArduinoSerialReader : public QObject
{
    Q_OBJECT

public:
    explicit ArduinoSerialReader(QObject *parent = nullptr);
    ~ArduinoSerialReader();

    bool connecterPort(const QString &nomPort, int baudRate = 9600);
    void deconnecter();

    bool           estConnecte()      const;
    QString        portActuel()       const;
    DonneesArduino dernieresDonnees() const { return m_dernDonnees; }

    static QStringList listerPorts();
    static QStringList listerPortsAvecDetails();

signals:
    void donneesRecues(const DonneesArduino &donnees);
    void erreurConnexion(const QString &message);
    void alertePoubelleRemplie(int tauxRemplissage);
    void connexionPerdue();

private slots:
    void onLectureDisponible();
    void onErreurPort(QSerialPort::SerialPortError erreur);
    void onVerificationConnexion();

private:
    QSerialPort    *m_port;
    QString         m_bufferLecture;
    DonneesArduino  m_dernDonnees;
    QTimer         *m_watchdog;

    bool parseBloc(const QString &bloc, DonneesArduino &out);
    void viderBuffer();
};

#endif // ARDUINOSERIALREADER_H
