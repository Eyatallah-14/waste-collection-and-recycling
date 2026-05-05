#ifndef PARKINGPAGES_H
#define PARKINGPAGES_H

#include <QWidget>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QFrame>

namespace Ui {
class ParkingPages;
}

class ParkingPages : public QWidget
{
    Q_OBJECT

public:
    explicit ParkingPages(QWidget *parent = nullptr);
    ~ParkingPages();

    // Call this to refresh data from DB (e.g. when page becomes visible)
    void refreshFromDatabase();

public slots:
    void onSerialDataReceived();
    void onRefreshTimer();
    void onConnectSerial();
    void onDisconnectSerial();
    void onPortChanged(int index);
    void onMarkExited();
    void onResetParking();

private:
    // ── UI elements (built programmatically, no .ui file needed) ──
    QLabel      *lblTitle;
    QLabel      *lblStatus;        // Serial connection status

    // Stats cards
    QLabel      *lblVehiclesCount;
    QLabel      *lblSpotsLeft;
    QLabel      *lblCapacity;
    QLabel      *lblParkingState; // AVAILABLE / FULL

    QProgressBar *progressBar;

    // Serial controls
    QComboBox   *cmbPort;
    QPushButton *btnConnect;
    QPushButton *btnDisconnect;
    QPushButton *btnRefresh;

    // History table
    QTableWidget *tableHistory;

    // Mark exit button
    QPushButton *btnMarkExited;

    // Reset parking button
    QPushButton *btnResetParking;

    // ── Serial port ───────────────────────────────────────────
    QSerialPort *serialPort;
    QString      serialBuffer;

    // ── Refresh timer ─────────────────────────────────────────
    QTimer      *refreshTimer;

    // ── Constants ─────────────────────────────────────────────
    static const int MAX_SPOTS = 3;

    // ── Internal helpers ──────────────────────────────────────
    void setupUI();
    void loadParkingData();         // Load from DB and update labels
    void loadHistoryTable();        // Load history from PARKING table
    void processArduinoLine(const QString &line); // Parse serial data
    void saveRfidToDb(const QString &uid);         // Toggle PRESENT/SORTI in DB
    void updateStatsLabels(int count, int spotsLeft);
    void sendWelcomeToArduino();                   // Ask Arduino to show startup message
    void syncCountToArduino(int count);             // Send COUNT: to Arduino
    void scanAvailablePorts();

    int  currentVehicleCount();     // SELECT COUNT(*) WHERE STATUT='PRESENT'
};

#endif // PARKINGPAGES_H
