#include "parkingpages.h"
#include "connection.h"
#include <QHeaderView>
#include <QFont>
#include <QSizePolicy>
#include <QScrollArea>
#include <QSpacerItem>
#include <QRegularExpression>

// ─────────────────────────────────────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────────────────────────────────────
ParkingPages::ParkingPages(QWidget *parent)
    : QWidget(parent)
    , serialPort(new QSerialPort(this))
    , refreshTimer(new QTimer(this))
{
    setupUI();
    scanAvailablePorts();
    loadParkingData();
    loadHistoryTable();

    // Auto-refresh every 5 seconds
    connect(refreshTimer, &QTimer::timeout, this, &ParkingPages::onRefreshTimer);
    refreshTimer->start(5000);

    // Serial port data ready
    connect(serialPort, &QSerialPort::readyRead, this, &ParkingPages::onSerialDataReceived);
}

ParkingPages::~ParkingPages()
{
    if (serialPort->isOpen())
        serialPort->close();
}

// ─────────────────────────────────────────────────────────────────────────────
//  UI Setup (pure C++ — no .ui file)
// ─────────────────────────────────────────────────────────────────────────────
void ParkingPages::setupUI()
{
    // ── Main layout ──────────────────────────────────────────────────────────
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);

    // ── Title ────────────────────────────────────────────────────────────────
    lblTitle = new QLabel("🅿  Gestion du Parking");
    lblTitle->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #2c3e50; padding: 6px 0;");
    mainLayout->addWidget(lblTitle);

    // ── Serial connection bar ─────────────────────────────────────────────
    QGroupBox *grpSerial = new QGroupBox("Connexion Arduino (Serial)");
    grpSerial->setStyleSheet(
        "QGroupBox { font-weight: bold; border: 1px solid #bdc3c7; border-radius: 6px;"
        "padding-top: 10px; margin-top: 6px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }");
    QHBoxLayout *serialLayout = new QHBoxLayout(grpSerial);

    serialLayout->addWidget(new QLabel("Port:"));

    cmbPort = new QComboBox();
    cmbPort->setMinimumWidth(130);
    serialLayout->addWidget(cmbPort);

    btnConnect = new QPushButton("Connecter");
    btnConnect->setStyleSheet(
        "QPushButton { background:#27ae60; color:white; border-radius:5px;"
        "padding:5px 14px; font-weight:bold; }"
        "QPushButton:hover { background:#2ecc71; }");
    serialLayout->addWidget(btnConnect);

    btnDisconnect = new QPushButton("Déconnecter");
    btnDisconnect->setEnabled(false);
    btnDisconnect->setStyleSheet(
        "QPushButton { background:#e74c3c; color:white; border-radius:5px;"
        "padding:5px 14px; font-weight:bold; }"
        "QPushButton:hover { background:#c0392b; }"
        "QPushButton:disabled { background:#bdc3c7; }");
    serialLayout->addWidget(btnDisconnect);

    lblStatus = new QLabel("● Déconnecté");
    lblStatus->setStyleSheet("color:#e74c3c; font-weight:bold; padding-left:10px;");
    serialLayout->addWidget(lblStatus);
    serialLayout->addStretch();

    btnRefresh = new QPushButton("↺ Rafraîchir ports");
    btnRefresh->setStyleSheet(
        "QPushButton { background:#3498db; color:white; border-radius:5px;"
        "padding:5px 14px; }"
        "QPushButton:hover { background:#2980b9; }");
    serialLayout->addWidget(btnRefresh);

    mainLayout->addWidget(grpSerial);

    // ── Stats cards ──────────────────────────────────────────────────────────
    QHBoxLayout *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(14);

    auto makeCard = [&](const QString &title, QLabel *&valueLbl,
                         const QString &bgColor, const QString &icon) -> QFrame*
    {
        QFrame *card = new QFrame();
        card->setStyleSheet(QString(
            "QFrame { background: %1; border-radius: 10px; padding: 10px; }").arg(bgColor));
        card->setMinimumHeight(100);

        QVBoxLayout *cl = new QVBoxLayout(card);
        QLabel *lTitle = new QLabel(icon + "  " + title);
        lTitle->setStyleSheet("color:white; font-size:12px; font-weight:bold;");
        cl->addWidget(lTitle);

        valueLbl = new QLabel("--");
        valueLbl->setStyleSheet("color:white; font-size:28px; font-weight:bold;");
        valueLbl->setAlignment(Qt::AlignCenter);
        cl->addWidget(valueLbl);

        return card;
    };

    cardsLayout->addWidget(makeCard("Voitures présentes", lblVehiclesCount, "#3498db", "🚗"));
    cardsLayout->addWidget(makeCard("Places libres",       lblSpotsLeft,     "#27ae60", "🟢"));
    cardsLayout->addWidget(makeCard("Capacité max",        lblCapacity,      "#8e944e", "📊"));

    // State badge card
    QFrame *stateCard = new QFrame();
    stateCard->setStyleSheet(
        "QFrame { background:#8e44ad; border-radius:10px; padding:10px; }");
    stateCard->setMinimumHeight(100);
    QVBoxLayout *scl = new QVBoxLayout(stateCard);
    QLabel *stTitle = new QLabel("🅿  État du parking");
    stTitle->setStyleSheet("color:white; font-size:12px; font-weight:bold;");
    scl->addWidget(stTitle);
    lblParkingState = new QLabel("DISPONIBLE");
    lblParkingState->setStyleSheet("color:white; font-size:22px; font-weight:bold;");
    lblParkingState->setAlignment(Qt::AlignCenter);
    scl->addWidget(lblParkingState);
    cardsLayout->addWidget(stateCard);

    mainLayout->addLayout(cardsLayout);

    // ── Progress bar ─────────────────────────────────────────────────────────
    QLabel *lblProg = new QLabel("Occupation du parking:");
    lblProg->setStyleSheet("font-weight:bold; color:#2c3e50;");
    mainLayout->addWidget(lblProg);

    progressBar = new QProgressBar();
    progressBar->setRange(0, MAX_SPOTS);
    progressBar->setValue(0);
    progressBar->setTextVisible(true);
    progressBar->setFormat("%v / %m places occupées");
    progressBar->setMinimumHeight(28);
    progressBar->setStyleSheet(
        "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; "
        "text-align: center; font-weight:bold; }"
        "QProgressBar::chunk { background: #27ae60; border-radius: 6px; }");
    mainLayout->addWidget(progressBar);

    // ── Parking actions ─────────────────────────────────────────────────────
    QHBoxLayout *parkingActionsLayout = new QHBoxLayout();
    parkingActionsLayout->addStretch();

    btnMarkExited = new QPushButton("✓ Marquer comme sorti");
    btnMarkExited->setMinimumHeight(34);
    btnMarkExited->setStyleSheet(
        "QPushButton { background:#e67e22; color:white; border-radius:6px;"
        "padding:7px 18px; font-weight:bold; }"
        "QPushButton:hover { background:#d35400; }");

    btnResetParking = new QPushButton("↺ Effacer l'historique");
    btnResetParking->setMinimumHeight(34);
    btnResetParking->setStyleSheet(
        "QPushButton { background:#c0392b; color:white; border-radius:6px;"
        "padding:7px 18px; font-weight:bold; }"
        "QPushButton:hover { background:#a93226; }");

    parkingActionsLayout->addWidget(btnMarkExited);
    parkingActionsLayout->addWidget(btnResetParking);
    mainLayout->addLayout(parkingActionsLayout);

    // ── History table ─────────────────────────────────────────────────────────
    QGroupBox *grpHistory = new QGroupBox("Historique des accès RFID");
    grpHistory->setStyleSheet(
        "QGroupBox { font-weight: bold; border: 1px solid #bdc3c7; border-radius: 6px;"
        "padding-top: 10px; margin-top: 6px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }");
    QVBoxLayout *histLayout = new QVBoxLayout(grpHistory);

    tableHistory = new QTableWidget(0, 5);
    tableHistory->setHorizontalHeaderLabels({
        "ID", "UID RFID", "Date Entrée", "Date Sortie", "Statut"
    });
    tableHistory->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableHistory->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableHistory->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableHistory->setAlternatingRowColors(true);
    tableHistory->setStyleSheet(
        "QTableWidget { border: none; }"
        "QTableWidget::item:selected { background: #3498db; color: white; }"
        "QHeaderView::section { background: #8e944e; color: white; "
        "font-weight: bold; padding: 6px; border: none; }");
    tableHistory->setMinimumHeight(200);
    histLayout->addWidget(tableHistory);

    mainLayout->addWidget(grpHistory);

    // ── Connect signals ───────────────────────────────────────────────────────
    connect(btnConnect,    &QPushButton::clicked, this, &ParkingPages::onConnectSerial);
    connect(btnDisconnect, &QPushButton::clicked, this, &ParkingPages::onDisconnectSerial);
    connect(btnRefresh,    &QPushButton::clicked, this, &ParkingPages::scanAvailablePorts);
    connect(btnMarkExited, &QPushButton::clicked, this, &ParkingPages::onMarkExited);
    connect(btnResetParking, &QPushButton::clicked, this, &ParkingPages::onResetParking);
    connect(cmbPort, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ParkingPages::onPortChanged);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Serial port management
// ─────────────────────────────────────────────────────────────────────────────
void ParkingPages::scanAvailablePorts()
{
    cmbPort->clear();
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        cmbPort->addItem(info.portName(), info.portName());
    }
    if (cmbPort->count() == 0)
        cmbPort->addItem("Aucun port détecté", "");
}

void ParkingPages::onPortChanged(int /*index*/) {}

void ParkingPages::onConnectSerial()
{
    if (serialPort->isOpen())
        return;

    QString portName = cmbPort->currentData().toString();
    if (portName.isEmpty()) {
        QMessageBox::warning(this, "Port invalide", "Sélectionnez un port COM valide.");
        return;
    }

    serialPort->setPortName(portName);
    serialPort->setBaudRate(QSerialPort::Baud9600);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if (serialPort->open(QIODevice::ReadWrite)) {
        lblStatus->setText("● Connecté sur " + portName);
        lblStatus->setStyleSheet("color:#27ae60; font-weight:bold; padding-left:10px;");
        btnConnect->setEnabled(false);
        btnDisconnect->setEnabled(true);

        // Show the welcome screen first, then sync the count shortly after.
        sendWelcomeToArduino();
        QTimer::singleShot(1200, this, [this]() {
            syncCountToArduino(currentVehicleCount());
        });
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir " + portName
                              + "\n" + serialPort->errorString());
    }
}

void ParkingPages::onDisconnectSerial()
{
    if (serialPort->isOpen())
        serialPort->close();

    lblStatus->setText("● Déconnecté");
    lblStatus->setStyleSheet("color:#e74c3c; font-weight:bold; padding-left:10px;");
    btnConnect->setEnabled(true);
    btnDisconnect->setEnabled(false);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Serial data reception
// ─────────────────────────────────────────────────────────────────────────────
void ParkingPages::onSerialDataReceived()
{
    serialBuffer += QString::fromUtf8(serialPort->readAll());

    while (serialBuffer.contains('\n')) {
        int idx = serialBuffer.indexOf('\n');
        QString line = serialBuffer.left(idx).trimmed();
        serialBuffer = serialBuffer.mid(idx + 1);
        processArduinoLine(line);
    }
}

void ParkingPages::processArduinoLine(const QString &line)
{
    qDebug() << "[Arduino]" << line;

    if (line.startsWith("RFID:")) {
        QString uid;

        // Accept RFID:UID and RFID:UID ...
        QRegularExpression rx("^RFID:([^\\s]+)");
        QRegularExpressionMatch m = rx.match(line);
        if (m.hasMatch()) {
            uid = m.captured(1).trimmed();
        }

        if (!uid.isEmpty()) {
            saveRfidToDb(uid);
        }

        // Always trust DB state for UI and LCD sync.
        loadParkingData();
        loadHistoryTable();
        syncCountToArduino(currentVehicleCount());
    }
    else if (line.startsWith("COUNT:")) {
        // COUNT coming from Arduino is only informational.
        // UI counters are always loaded from DB.
    }
    else if (line.startsWith("FULL:")) {
        // Keep Arduino LCD synchronized with DB count even after full/rejected scan.
        loadParkingData();
        loadHistoryTable();
        syncCountToArduino(currentVehicleCount());
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Database operations
// ─────────────────────────────────────────────────────────────────────────────
void ParkingPages::saveRfidToDb(const QString &uid)
{
    // If the UID already has an active PRESENT row, mark it as SORTI.
    // Otherwise, create a new PRESENT row if there is still capacity.
    QSqlQuery findPresent;
    findPresent.prepare(
        "SELECT ID_PARKING FROM ("
        "  SELECT ID_PARKING FROM PARKING "
        "  WHERE RFID_UID = :uid AND STATUT = 'PRESENT' "
        "  ORDER BY DATE_ENTREE DESC"
        ") WHERE ROWNUM = 1"
    );
    findPresent.bindValue(":uid", uid);

    if (!findPresent.exec()) {
        qWarning() << "SELECT PRESENT PARKING failed:" << findPresent.lastError().text();
        return;
    }

    if (findPresent.next()) {
        const int idParking = findPresent.value(0).toInt();
        QSqlQuery markExit;
        markExit.prepare(
            "UPDATE PARKING SET STATUT = 'SORTI', DATE_SORTIE = SYSDATE "
            "WHERE ID_PARKING = :id"
        );
        markExit.bindValue(":id", idParking);

        if (!markExit.exec()) {
            qWarning() << "UPDATE PARKING (SORTI) failed:" << markExit.lastError().text();
        }
        return;
    }

    if (currentVehicleCount() >= MAX_SPOTS) {
        qWarning() << "PARKING full: rejecting UID" << uid;
        return;
    }

    QSqlQuery insertEntry;
    insertEntry.prepare(
        "INSERT INTO PARKING (RFID_UID, DATE_ENTREE, STATUT) "
        "VALUES (:uid, SYSDATE, 'PRESENT')"
    );
    insertEntry.bindValue(":uid", uid);

    if (!insertEntry.exec()) {
        qWarning() << "INSERT PARKING failed:" << insertEntry.lastError().text();
    }
}

int ParkingPages::currentVehicleCount()
{
    QSqlQuery query("SELECT COUNT(*) FROM PARKING WHERE STATUT = 'PRESENT'");
    if (query.next())
        return query.value(0).toInt();
    return 0;
}

void ParkingPages::loadParkingData()
{
    int count = currentVehicleCount();
    int spotsLeft = MAX_SPOTS - count;
    updateStatsLabels(count, spotsLeft);
}

void ParkingPages::updateStatsLabels(int count, int spotsLeft)
{
    lblVehiclesCount->setText(QString("%1/%2").arg(count).arg(MAX_SPOTS));
    lblSpotsLeft->setText(QString::number(spotsLeft < 0 ? 0 : spotsLeft));
    lblCapacity->setText(QString::number(MAX_SPOTS));

    progressBar->setValue(count);

    if (count >= MAX_SPOTS) {
        lblParkingState->setText("COMPLET");
        progressBar->setStyleSheet(
            "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; "
            "text-align: center; font-weight:bold; }"
            "QProgressBar::chunk { background: #e74c3c; border-radius: 6px; }");
    } else if (count >= MAX_SPOTS * 0.8) {
        lblParkingState->setText("PRESQUE PLEIN");
        progressBar->setStyleSheet(
            "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; "
            "text-align: center; font-weight:bold; }"
            "QProgressBar::chunk { background: #e67e22; border-radius: 6px; }");
    } else {
        lblParkingState->setText("DISPONIBLE");
        progressBar->setStyleSheet(
            "QProgressBar { border: 2px solid #bdc3c7; border-radius: 8px; "
            "text-align: center; font-weight:bold; }"
            "QProgressBar::chunk { background: #27ae60; border-radius: 6px; }");
    }
}

void ParkingPages::loadHistoryTable()
{
    QSqlQuery query(
        "SELECT ID_PARKING, RFID_UID, "
        "TO_CHAR(DATE_ENTREE,'DD/MM/YYYY HH24:MI:SS'), "
        "TO_CHAR(DATE_SORTIE,'DD/MM/YYYY HH24:MI:SS'), "
        "STATUT "
        "FROM PARKING ORDER BY DATE_ENTREE DESC"
    );

    tableHistory->setRowCount(0);
    while (query.next()) {
        int row = tableHistory->rowCount();
        tableHistory->insertRow(row);

        tableHistory->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        tableHistory->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        tableHistory->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        tableHistory->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));

        QString statut = query.value(4).toString();
        QTableWidgetItem *statutItem = new QTableWidgetItem(statut);
        if (statut == "PRESENT") {
            statutItem->setForeground(QColor("#27ae60"));
            statutItem->setFont(QFont("Arial", -1, QFont::Bold));
        } else {
            statutItem->setForeground(QColor("#7f8c8d"));
        }
        tableHistory->setItem(row, 4, statutItem);
    }
}

void ParkingPages::onMarkExited()
{
    int row = tableHistory->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Sélection", "Sélectionnez une ligne dans le tableau.");
        return;
    }

    QString statut = tableHistory->item(row, 4)->text();
    if (statut != "PRESENT") {
        QMessageBox::information(this, "Info", "Ce véhicule est déjà marqué comme sorti.");
        return;
    }

    int id = tableHistory->item(row, 0)->text().toInt();

    QSqlQuery query;
    query.prepare(
        "UPDATE PARKING SET STATUT = 'SORTI', DATE_SORTIE = SYSDATE "
        "WHERE ID_PARKING = :id"
    );
    query.bindValue(":id", id);

    if (query.exec()) {
        loadParkingData();
        loadHistoryTable();

        // Sync updated count to Arduino
        int count = currentVehicleCount();
        syncCountToArduino(count);
    } else {
        QMessageBox::critical(this, "Erreur", query.lastError().text());
    }
}

void ParkingPages::onResetParking()
{
    const auto answer = QMessageBox::question(
        this,
        "Effacer l'historique",
        "Voulez-vous vraiment effacer l'historique du parking ?\n"
        "Les vehicules encore presents seront conserves.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (answer != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM PARKING WHERE STATUT = 'SORTI'");

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur", query.lastError().text());
        return;
    }

    loadParkingData();
    loadHistoryTable();
    syncCountToArduino(currentVehicleCount());
}

void ParkingPages::syncCountToArduino(int count)
{
    if (serialPort->isOpen()) {
        QString cmd = "COUNT:" + QString::number(count) + "\n";
        serialPort->write(cmd.toUtf8());
    }
}

void ParkingPages::sendWelcomeToArduino()
{
    if (serialPort->isOpen()) {
        serialPort->write("WELCOME\n");
    }
}

void ParkingPages::onRefreshTimer()
{
    loadParkingData();
    loadHistoryTable();
    syncCountToArduino(currentVehicleCount());
}

void ParkingPages::refreshFromDatabase()
{
    loadParkingData();
    loadHistoryTable();
    syncCountToArduino(currentVehicleCount());
}
