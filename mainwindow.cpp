#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "employepages.h"
#include "zonepages.h"
#include "gestionpoubellepages.h"
#include "emaildialog.h"
#include "geminiapi.h"
#include "vehicule.h"
#include "parkingpages.h"
#include <QRegularExpression>
#include <QPushButton>
#include <QWidget>
#include <QHBoxLayout>
#include <QIcon>
#include <QDebug>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QEasingCurve>
#include <QTimer>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QPainter>
#include <QPainterPath>
#include <QToolTip>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>


namespace {
QPixmap makeParkingSignPixmap(const QSize &size)
{
    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    const QRectF outerRect(1.5, 1.5, size.width() - 3.0, size.height() - 3.0);
    const QRectF innerRect = outerRect.adjusted(5.0, 5.0, -5.0, -5.0);

    QLinearGradient bg(0, 0, 0, size.height());
    bg.setColorAt(0.0, QColor("#3d78c4"));
    bg.setColorAt(1.0, QColor("#2b62b3"));

    painter.setPen(QPen(QColor("#1f4f9f"), 3));
    painter.setBrush(bg);
    painter.drawRoundedRect(outerRect, 16, 16);

    painter.setPen(QPen(QColor("#f4f7ff"), 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(innerRect, 14, 14);

    painter.setPen(Qt::NoPen);

    QFont pFont("Arial", int(size.height() * 0.40), QFont::Bold);
    painter.setFont(pFont);
    painter.setPen(QColor("#111111"));
    painter.drawText(QRectF(0, size.height() * 0.14, size.width() * 0.48, size.height() * 0.62),
                     Qt::AlignCenter, "P");

    const qreal carW = size.width() * 0.22;
    const qreal carH = size.height() * 0.12;
    const qreal carX = size.width() * 0.58;
    const qreal carY = size.height() * 0.65;

    QPainterPath car;
    car.moveTo(carX + carW * 0.08, carY + carH * 0.10);
    car.lineTo(carX + carW * 0.18, carY - carH * 0.08);
    car.lineTo(carX + carW * 0.54, carY - carH * 0.08);
    car.lineTo(carX + carW * 0.68, carY + carH * 0.10);
    car.lineTo(carX + carW * 0.82, carY + carH * 0.10);
    car.lineTo(carX + carW * 0.92, carY + carH * 0.34);
    car.lineTo(carX + carW * 0.92, carY + carH * 0.66);
    car.lineTo(carX + carW * 0.84, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.68, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.68, carY + carH * 0.92);
    car.lineTo(carX + carW * 0.58, carY + carH * 0.92);
    car.lineTo(carX + carW * 0.58, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.28, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.28, carY + carH * 0.92);
    car.lineTo(carX + carW * 0.18, carY + carH * 0.92);
    car.lineTo(carX + carW * 0.18, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.08, carY + carH * 0.82);
    car.lineTo(carX + carW * 0.08, carY + carH * 0.10);
    car.closeSubpath();

    painter.setBrush(Qt::black);
    painter.drawPath(car);

    painter.setBrush(QColor("#2b62b3"));
    painter.drawEllipse(QPointF(carX + carW * 0.24, carY + carH * 0.78), size.width() * 0.022, size.width() * 0.022);
    painter.drawEllipse(QPointF(carX + carW * 0.76, carY + carH * 0.78), size.width() * 0.022, size.width() * 0.022);

    painter.setBrush(QColor("#2b62b3"));
    painter.drawEllipse(QPointF(carX + carW * 0.58, carY + carH * 0.22), size.width() * 0.022, size.width() * 0.022);

    return pixmap;
}

void applySmoothPixmap(QLabel *label, const QPixmap &pixmap)
{
    if (!label || pixmap.isNull()) return;
    label->setPixmap(pixmap.scaled(label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
}


//==============================================================================
// MISSION CALENDAR WIDGET IMPLEMENTATION
//==============================================================================
MissionCalendarWidget::MissionCalendarWidget(QWidget *parent)
    : QWidget(parent)
    , m_year(QDate::currentDate().year())
    , m_month(QDate::currentDate().month())
{
    setMouseTracking(true);
    setFixedSize(1070, 300);
}

void MissionCalendarWidget::setMissions(const QList<Mission> &missions)
{
    m_byDate.clear();
    for (const auto &m : missions)
        m_byDate[m.date()].append(m);
    update();
}

QString MissionCalendarWidget::dateKey(int y, int mo, int d) const
{
    return QString("%1-%2-%3")
        .arg(y).arg(mo, 2, 10, QChar('0')).arg(d, 2, 10, QChar('0'));
}

void MissionCalendarWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int W = width(), H = height();
    p.fillRect(rect(), QColor("#FAFAF8"));

    // Header bar
    p.fillRect(0, 0, W, 40, QColor("#8e944e"));
    p.setPen(Qt::white);
    p.setFont(QFont("Arial", 12, QFont::Bold));

    QLocale fr(QLocale::French);
    QString title = fr.standaloneMonthName(m_month, QLocale::LongFormat).toUpper()
                    + "  " + QString::number(m_year);
    p.drawText(QRect(50, 0, W - 100, 40), Qt::AlignCenter, title);

    // Prev / Next buttons
    m_prevBtn = QRect(8, 8, 30, 24);
    m_nextBtn = QRect(W - 38, 8, 30, 24);
    p.setFont(QFont("Arial", 14, QFont::Bold));
    p.drawText(m_prevBtn, Qt::AlignCenter, "<");
    p.drawText(m_nextBtn, Qt::AlignCenter, ">");

    // Day name headers
    QStringList dayNames = {"Lun","Mar","Mer","Jeu","Ven","Sam","Dim"};
    int cellW = (W - 2) / 7;
    int headerY = 42;
    p.setFont(QFont("Arial", 9, QFont::Bold));
    p.setPen(QColor("#555"));
    for (int i = 0; i < 7; i++)
        p.drawText(QRect(1 + i * cellW, headerY, cellW, 20), Qt::AlignCenter, dayNames[i]);

    // Day cells
    QDate first(m_year, m_month, 1);
    int startCol = (first.dayOfWeek() - 1); // Mon=0
    int daysInMonth = first.daysInMonth();
    int cellH = (H - 64) / 6;
    m_dayRects.clear();

    for (int d = 1; d <= daysInMonth; d++) {
        int idx  = startCol + d - 1;
        int col  = idx % 7;
        int row  = idx / 7;
        QRect cell(1 + col * cellW, 64 + row * cellH, cellW - 1, cellH - 1);
        m_dayRects[dateKey(m_year, m_month, d)] = cell;

        QString key = dateKey(m_year, m_month, d);
        bool hasMission = m_byDate.contains(key);
        bool isToday    = (QDate(m_year, m_month, d) == QDate::currentDate());
        bool isHovered  = (m_hoveredDate == key && hasMission);

        // Cell background
        p.setPen(Qt::NoPen);
        if (hasMission) {
            p.setBrush(isHovered ? QColor("#f0a0a0") : QColor("#fcd4d4"));
        } else if (isToday) {
            p.setBrush(QColor("#e2e4d0"));
        } else {
            p.setBrush(QColor("#ebebeb"));
        }
        p.drawRoundedRect(cell, 5, 5);

        // Today outline
        if (isToday) {
            p.setPen(QPen(QColor("#8e944e"), 1.5));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(cell, 5, 5);
        }

        // Day number
        p.setFont(QFont("Arial", 10, hasMission ? QFont::Bold : QFont::Normal));
        p.setPen(hasMission ? QColor("#a32d2d") : QColor("#2c2c2a"));
        p.drawText(cell.adjusted(0, 2, 0, hasMission ? -14 : 0),
                   Qt::AlignHCenter | Qt::AlignTop, QString::number(d));

        if (hasMission) {
            int cnt = m_byDate[key].size();
            QRect dotArea(cell.left(), cell.bottom() - 14, cell.width(), 12);
            int dotR = 5, spacing = 3;
            int totalW = cnt * (2 * dotR + spacing) - spacing;
            int startX = dotArea.left() + (dotArea.width() - totalW) / 2;
            for (int i = 0; i < cnt; i++) {
                QColor dc = (i == 0) ? QColor("#8e944e")
                          : (i == 1) ? QColor("#05668D") : QColor("#e74c3c");
                p.setBrush(dc); p.setPen(Qt::NoPen);
                p.drawEllipse(startX + i * (2 * dotR + spacing),
                              dotArea.top(), 2 * dotR, 2 * dotR);
            }
        }
    }
}

void MissionCalendarWidget::mouseMoveEvent(QMouseEvent *event)
{
    QString found;
    for (auto it = m_dayRects.constBegin(); it != m_dayRects.constEnd(); ++it)
        if (it.value().contains(event->pos()) && m_byDate.contains(it.key()))
            { found = it.key(); break; }

    if (found != m_hoveredDate) {
        m_hoveredDate = found;
        update();
        if (!found.isEmpty())
            drawTooltip(event->globalPosition().toPoint(), found);
        else
            QToolTip::hideText();
    }
}

void MissionCalendarWidget::mousePressEvent(QMouseEvent *event)
{
    if (m_prevBtn.contains(event->pos())) {
        if (--m_month < 1) { m_month = 12; m_year--; }
        update();
    } else if (m_nextBtn.contains(event->pos())) {
        if (++m_month > 12) { m_month = 1; m_year++; }
        update();
    }
}

void MissionCalendarWidget::leaveEvent(QEvent *)
{
    m_hoveredDate.clear();
    update();
    QToolTip::hideText();
}

void MissionCalendarWidget::drawTooltip(const QPoint &globalPos, const QString &date)
{
    const QList<Mission> &list = m_byDate[date];
    if (list.isEmpty()) return;
    QString text = "<b>" + date + "</b><br>";
    for (const auto &m : list)
        text += QString("• %1 (%2→%3)<br>").arg(m.descMission(), m.heureDebut(), m.heureFin());
    QToolTip::showText(globalPos, text, this);
}

//==============================================================================
// CONSTRUCTOR
//==============================================================================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentPage(PAGE_MISSIONS)
    , nextVehiculeId(1)
    , editingVehiculeId(-1)
    , nextMissionId(1)
    , editingMissionId(-1)
    , chatWaitingForResponse(false)
{
    ui->setupUi(this);
    setWindowTitle("Smart Waste App");

    // Keep a stable application canvas to avoid clipped layouts on manual resize.
    setFixedSize(1400, 850);

    // Sidebar contour: card-like border (top/right/bottom) instead of plain vertical line.
    ui->line->setFrameShape(QFrame::NoFrame);
    ui->line->setStyleSheet(
        "background: transparent;"
        "border-top: 4px solid #8f954f;"
        "border-right: 4px solid #8f954f;"
        "border-bottom: 4px solid #8f954f;"
        "border-left: none;"
        "border-top-right-radius: 54px;"
        "border-bottom-right-radius: 54px;");
    ui->line->setGeometry(8, 34, 214, 804);

    // ── Initialisation Chatbot Gemini/Groq ──────────────────────────────────
    geminiApi = new GeminiApi(this);
    QString geminiKey = qEnvironmentVariable("GEMINI_API_KEY");
    if (geminiKey.isEmpty()) {
        geminiKey = qEnvironmentVariable("GROQ_API_KEY");
    }
    geminiApi->setApiKey(geminiKey);
    connect(geminiApi, &GeminiApi::responseReceived, this, &MainWindow::onChatResponseReceived);
    connect(geminiApi, &GeminiApi::errorOccurred,    this, &MainWindow::onChatErrorOccurred);

    // Configuration des tableaux
    ui->tableWidget->setShowGrid(true);
    ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setFocusPolicy(Qt::NoFocus);
    ui->tableWidget->setSelectionMode(QAbstractItemView::NoSelection);

    // (search/sort now inline in pageVehiculeList, no separate tables needed)

    // Configuration du tableau Missions
    ui->tableMissions->setShowGrid(true);
    ui->tableMissions->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableMissions->verticalHeader()->setVisible(false);
    ui->tableMissions->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableMissions->setFocusPolicy(Qt::NoFocus);
    ui->tableMissions->setSelectionMode(QAbstractItemView::NoSelection);

    // Chargement des icônes
    originalLogoPixmap = QPixmap(":/images/logo.png");
    ui->logo->setAlignment(Qt::AlignCenter);
    ui->logo->setScaledContents(false);
    applySmoothPixmap(ui->logo, originalLogoPixmap);

    ui->missions_icon->setPixmap(QPixmap(":/images/mission_logo.png").scaled(
        ui->missions_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    ui->zone_icon->setPixmap(QPixmap(":/images/zone_icon.png").scaled(
        ui->zone_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    ui->poubelle_icon->setPixmap(QPixmap(":/images/poubelle_icon.png").scaled(
        ui->poubelle_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    ui->employe_icon->setPixmap(QPixmap(":/images/employe_icon.png").scaled(
        ui->employe_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    ui->vehicule_icon->setPixmap(QPixmap(":/images/truck_icon.png").scaled(
        ui->vehicule_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    ui->parking_icon->setText(QString());
    ui->parking_icon->setAlignment(Qt::AlignCenter);
    applySmoothPixmap(ui->parking_icon, makeParkingSignPixmap(ui->parking_icon->size()));

    // Chatbot icon
    QPixmap chatbotPixmap(":/images/chatbot.png");
    if (!chatbotPixmap.isNull()) {
        chatbotPixmap = chatbotPixmap.scaled(90, 90, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->btnChatbot->setIcon(QIcon(chatbotPixmap));
        ui->btnChatbot->setIconSize(QSize(90, 90));
    } else {
        QFont font = ui->btnChatbot->font();
        font.setPointSize(36);
        ui->btnChatbot->setFont(font);
        ui->btnChatbot->setText("🤖");
    }

    // Event filters
    ui->missions_icon->installEventFilter(this);
    ui->zone_icon->installEventFilter(this);
    ui->poubelle_icon->installEventFilter(this);
    ui->employe_icon->installEventFilter(this);
    ui->vehicule_icon->installEventFilter(this);
    ui->parking_icon->installEventFilter(this);

    // Populate combo boxes for form
    ui->comboType->addItems({"Camion Benne", "Camion Compacteur", "Camionnette",
                             "Tracteur", "Poids Lourd"});
    ui->comboEtat->addItems({"disponible", "en panne", "en maintenance"});
    ui->comboCarburant->addItems({"diesel", "essence", "hybride", "électrique"});

    // Populate combo box for sort
    ui->comboSortCriteria->addItems({"ID", "Type", "Carburant"});

    // ADDED: Populate stats criteria combo and connect it
    ui->comboStatsCritere->addItem("Par État",      "etat");
    ui->comboStatsCritere->addItem("Par Carburant", "carburant");
    connect(ui->comboStatsCritere, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { drawStatsChart(); });

    // Connect form buttons
    connect(ui->btnSaveVehicule, &QPushButton::clicked, this, &MainWindow::onSaveVehiculeForm);
    connect(ui->btnCancelForm, &QPushButton::clicked, this, &MainWindow::onCancelForm);

    // Connect inline search/sort (reference design: all on pageVehiculeList)
    connect(ui->btnApplySearch, &QPushButton::clicked, this, &MainWindow::onApplySearch);
    connect(ui->btnApplySort,   &QPushButton::clicked, this, &MainWindow::onApplySort);

    // Connect stats button
    connect(ui->btnBackFromStats, &QPushButton::clicked, this, &MainWindow::onBackToVehiculeList);

    // Connect chatbot buttons (real Gemini/Groq AI)
    connect(ui->btnSendChat, &QPushButton::clicked, this, &MainWindow::onChatSendClicked);
    connect(ui->lineEditChatInput, &QLineEdit::returnPressed, this, &MainWindow::onChatSendClicked);
    connect(ui->btnBackFromChatbot, &QPushButton::clicked, this, &MainWindow::onBackToVehiculeList);

    // ─── Missions connections ───────────────────────────────────────────────
    connect(ui->btnAddMission,    &QPushButton::clicked, this, &MainWindow::onAddMissionClicked);
    connect(ui->btnMissionStats,  &QPushButton::clicked, this, &MainWindow::onMissionStatsClicked);
    connect(ui->btnSaveMission,   &QPushButton::clicked, this, &MainWindow::onSaveMissionForm);
    connect(ui->btnCancelMission, &QPushButton::clicked, this, &MainWindow::onCancelMissionForm);
    connect(ui->btnCloseForm,     &QPushButton::clicked, this, &MainWindow::onCloseMissionForm);

    // Charger les données
    loadVehicules();
    loadMissions();

    // Initialize employee pages widget
    employePages = new EmployePages(this);
    employePages->setGeometry(230, 0, 1170, 850);  // Same position as vehicle pages
    employePages->setVisible(false);

    // Initialize zone pages widget
    zonePages = new ZonePages(this);
    zonePages->setGeometry(230, 0, 1170, 850);  // Same position as other pages
    zonePages->setVisible(false);

    // Initialize poubelle pages widget
    poubellePages = new GestionPoubellePage(this);
    poubellePages->setGeometry(230, 0, 1170, 850);  // Same position as other pages
    poubellePages->setVisible(false);
    zonePages->hide();

    // ── PARKING ──────────────────────────────────────────────────────────────
    parkingPages = new ParkingPages(this);
    parkingPages->setGeometry(230, 0, 1170, 850);
    parkingPages->setVisible(false);
    connect(ui->pushButton_10, &QPushButton::clicked, this, &MainWindow::on_pushButton_10_clicked);

    // Afficher page par défaut
    showMissionsPage();
    missionCalendar = new MissionCalendarWidget(ui->pageMissions);
    missionCalendar->setGeometry(50, 535, 1070, 310);
    missionCalendar->setMissions(missions);
    missionCalendar->show();
}

//==============================================================================
// DESTRUCTOR
//==============================================================================
MainWindow::~MainWindow()
{
    delete employePages;
    delete zonePages;
    delete poubellePages;
    delete parkingPages;
    delete ui;
}

void MainWindow::setAdminPrivileges(bool isAdmin)
{
    m_isAdmin = isAdmin;
    if (employePages) {
        employePages->setAdminMode(m_isAdmin);
    }
}

//==============================================================================
// EVENT FILTER
//==============================================================================
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if (obj == ui->missions_icon) {
            on_pushButton_8_clicked();
            return true;
        } else if (obj == ui->zone_icon) {
            on_pushButton_5_clicked();
            return true;
        } else if (obj == ui->poubelle_icon) {
            on_pushButton_6_clicked();
            return true;
        } else if (obj == ui->employe_icon) {
            on_pushButton_7_clicked();
            return true;
        } else if (obj == ui->vehicule_icon) {
            on_pushButton_9_clicked();
            return true;
        } else if (obj == ui->parking_icon) {
            on_pushButton_10_clicked();
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

//==============================================================================
// LOAD VEHICULES
//==============================================================================
void MainWindow::loadVehicules()
{
    vehicules    = Vehicule::afficher();  // load from Oracle DB
    allVehicules = vehicules;

    qDebug() << "Loaded" << vehicules.size() << "vehicule(s) from DB";
}

//==============================================================================
// LOAD MISSIONS FROM DB
//==============================================================================
void MainWindow::loadMissions()
{
    missions.clear();
    nextMissionId = 1;

    QSqlQuery query;
    query.prepare("SELECT ID_MISSION, DATE_MISSION, HEURE_DEBUT, HEURE_FIN, "
                  "DESC_MISSION, ID_ZONE, ID_VEHICULE FROM MISSION");
    if (!query.exec()) {
        qDebug() << "loadMissions error:" << query.lastError().text();
        return;
    }

    while (query.next()) {
        int     id         = query.value(0).toInt();
        QString date       = query.value(1).toDate().toString("yyyy-MM-dd");
        QString hDebut     = query.value(2).toString();
        QString hFin       = query.value(3).toString();
        QString desc       = query.value(4).toString();
        int     idZone     = query.value(5).isNull() ? 0 : query.value(5).toInt();
        int     idVehicule = query.value(6).isNull() ? 0 : query.value(6).toInt();

        missions.append(Mission(id, date, hDebut, hFin, desc, idZone, idVehicule));
        if (id >= nextMissionId) nextMissionId = id + 1;
    }

    qDebug() << "Loaded" << missions.size() << "missions from DB";
}

//==============================================================================
// PAGE MANAGEMENT
//==============================================================================

void MainWindow::clearAllPages()
{
    ui->pageVehiculeList->setVisible(false);
    ui->pageAddVehicule->setVisible(false);
    ui->pageStats->setVisible(false);
    ui->pageChatbot->setVisible(false);
    ui->pageMissions->setVisible(false);
    ui->pageAddMission->setVisible(false);
    ui->pageMissionStats->setVisible(false);
    employePages->setVisible(false);

    ui->tableWidget->setRowCount(0);
    if (parkingPages) parkingPages->setVisible(false);
}

void MainWindow::showMissionsPage()
{
    clearAllPages();
    currentPage = PAGE_MISSIONS;
    ui->pageMissions->setVisible(true);

    setupMissionsTableHeaders();
    refreshMissionsTable();
}

void MainWindow::showZonesPage()
{
    clearAllPages();
    currentPage = PAGE_ZONES;
}

void MainWindow::showPoubellePage()
{
    clearAllPages();
    currentPage = PAGE_POUBELLE;
    poubellePages->setVisible(true);
}

void MainWindow::showEmployePage()
{
    clearAllPages();
    currentPage = PAGE_EMPLOYE;
    employePages->setVisible(true);
}

void MainWindow::showVehiculePage()
{
    clearAllPages();
    currentPage = PAGE_VEHICULE;

    // Restaurer les données complètes
    vehicules = allVehicules;

    ui->pageVehiculeList->setVisible(true);

    // Disconnect all previous connections
    disconnect(ui->pushButton_2, nullptr, nullptr, nullptr);
    disconnect(ui->btnStats,     nullptr, nullptr, nullptr);
    disconnect(ui->btnExportPDF, nullptr, nullptr, nullptr);
    disconnect(ui->btnChatbot,   nullptr, nullptr, nullptr);

    // Connect buttons
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onAddVehiculeClicked);
    connect(ui->btnStats,     &QPushButton::clicked, this, &MainWindow::onStatsClicked);
    connect(ui->btnExportPDF, &QPushButton::clicked, this, &MainWindow::onExportPDFClicked);
    connect(ui->btnChatbot,   &QPushButton::clicked, this, &MainWindow::onChatbotClicked);

    setupVehiculeTableHeaders();
    refreshVehiculeTable();
}

void MainWindow::showAddVehiculePage()
{
    clearAllPages();
    currentPage = PAGE_ADD_VEHICULE;
    ui->pageAddVehicule->setVisible(true);

    // Clear form
    ui->comboType->setCurrentIndex(0);
    ui->spinCapacite->setValue(0.0);
    ui->comboEtat->setCurrentIndex(0);
    ui->comboCarburant->setCurrentIndex(0);

    if (editingVehiculeId >= 0) {
        ui->lblFormTitle->setText("Modifier le véhicule");

        // Find vehicle and populate form
        for (const auto& v : std::as_const(allVehicules)) {
            if (v.id() == editingVehiculeId) {
                ui->comboType->setCurrentText(v.type());
                ui->spinCapacite->setValue(v.capaciteMax());
                ui->comboEtat->setCurrentText(v.etat());
                ui->comboCarburant->setCurrentText(v.carburant());
                break;
            }
        }
    } else {
        ui->lblFormTitle->setText("Ajouter un nouveau véhicule");
    }
}

// showSearchPage removed: reference design uses inline search

// showSortPage removed: reference design uses inline sort

void MainWindow::showStatsPage()
{
    clearAllPages();
    currentPage = PAGE_STATS;
    ui->pageStats->setVisible(true);
    loadVehicules();   // always fetch fresh data from DB before drawing
    disconnect(ui->comboStatsCritere, nullptr, nullptr, nullptr);
    connect(ui->comboStatsCritere, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { loadVehicules(); drawStatsChart(); });
    drawStatsChart();
}

void MainWindow::showChatbotPage()
{
    clearAllPages();
    currentPage = PAGE_CHATBOT;
    ui->pageChatbot->setVisible(true);
    ui->textChatDisplay->clear();
    ui->lineEditChatInput->clear();

    // MODIFIED: rich HTML welcome matching design image
    ui->textChatDisplay->setHtml(
        "<p style='margin:10px 0; padding:12px; background-color:#f0f3e8; "
        "border-left:4px solid #8e944e; border-radius:6px;'>"
        "<span style='color:#8e944e; font-weight:bold; font-size:11pt;'>"
        "Bonjour ! Je suis <b>EcoBot</b>, votre expert en écologie et recyclage. ♻️🌍</span></p>"
        "<p style='margin:8px 0 4px 12px; color:#555; font-size:10pt;'>"
        "Posez-moi vos questions sur :</p>"
        "<p style='margin:2px 0 2px 20px; color:#444; font-size:10pt;'>"
        "🗑️ Les types de déchets et le tri sélectif<br>"
        "♻️ Les idées de recyclage et d’upcycling<br>"
        "🌱 Les conseils éco-responsables<br>"
        "🌍 L’impact environnemental et la sensibilisation</p>"
    );
}

void MainWindow::showAddMissionPage()
{
    clearAllPages();
    currentPage = PAGE_ADD_MISSION;
    ui->pageAddMission->setVisible(true);

    // Prevent past dates
    ui->calendarMission->setMinimumDate(QDate::currentDate());
    ui->calendarMission->setSelectedDate(QDate::currentDate());
    ui->timeEditDebut->setTime(QTime(8, 0));
    ui->timeEditFin->setTime(QTime(0, 0));
    ui->lineEditDesc->clear();

    // Populate zone combo from DB
    ui->spinIdZone->clear();
    QSqlQuery qz;
    qz.prepare("SELECT ID_ZONE, NOM FROM ZONE");
    if (qz.exec()) {
        while (qz.next())
            ui->spinIdZone->addItem(
                QString("%1 - %2").arg(qz.value(0).toInt()).arg(qz.value(1).toString()),
                qz.value(0).toInt());
    }

    // Populate vehicule combo from DB
    ui->spinIdVehicule->clear();
    QSqlQuery qv;
    qv.prepare("SELECT ID_VEHICULE, TYPE FROM VEHICULE");
    if (qv.exec()) {
        while (qv.next())
            ui->spinIdVehicule->addItem(
                QString("%1 - %2").arg(qv.value(0).toInt()).arg(qv.value(1).toString()),
                qv.value(0).toInt());
    }

    if (editingMissionId >= 0) {
        ui->lblMissionFormTitle->setText("Modifier la Mission #" + QString::number(editingMissionId));
        for (const auto& m : std::as_const(missions)) {
            if (m.id() == editingMissionId) {
                ui->calendarMission->setSelectedDate(QDate::fromString(m.date(), "yyyy-MM-dd"));
                ui->timeEditDebut->setTime(QTime::fromString(m.heureDebut(), "HH:mm"));
                ui->timeEditFin->setTime(QTime::fromString(m.heureFin(), "HH:mm"));
                ui->lineEditDesc->setText(m.descMission());
                for (int i = 0; i < ui->spinIdVehicule->count(); i++)
                    if (ui->spinIdVehicule->itemData(i).toInt() == m.idVehicule())
                        { ui->spinIdVehicule->setCurrentIndex(i); break; }
                for (int i = 0; i < ui->spinIdZone->count(); i++)
                    if (ui->spinIdZone->itemData(i).toInt() == m.idZone())
                        { ui->spinIdZone->setCurrentIndex(i); break; }
                break;
            }
        }
    } else {
        ui->lblMissionFormTitle->setText("Ajouter une nouvelle mission");
    }
}

//==============================================================================
// MISSIONS TABLE SETUP
//==============================================================================
void MainWindow::setupMissionsTableHeaders()
{
    ui->tableMissions->setColumnCount(8);
    ui->tableMissions->setHorizontalHeaderLabels({
        "ID", "Date", "Heure Début", "Heure Fin",
        "Description", "ID Zone", "ID Véhicule", "Opérations"
    });
    ui->tableMissions->setColumnWidth(0, 60);
    ui->tableMissions->setColumnWidth(1, 130);
    ui->tableMissions->setColumnWidth(2, 110);
    ui->tableMissions->setColumnWidth(3, 110);
    ui->tableMissions->setColumnWidth(4, 250);
    ui->tableMissions->setColumnWidth(5, 90);
    ui->tableMissions->setColumnWidth(6, 110);
    ui->tableMissions->setColumnWidth(7, 120);
    ui->tableMissions->setShowGrid(true);
    ui->tableMissions->verticalHeader()->setVisible(false);
    ui->tableMissions->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableMissions->setFocusPolicy(Qt::NoFocus);
    ui->tableMissions->setSelectionMode(QAbstractItemView::NoSelection);
}

void MainWindow::refreshMissionsTable()
{
    ui->tableMissions->setRowCount(0);
    for (const auto& m : missions)
        addMissionRowWithButtons(ui->tableMissions->rowCount(), m);
    if (missionCalendar)
        missionCalendar->setMissions(missions);
}

void MainWindow::addMissionRowWithButtons(int row, const Mission& mission)
{
    ui->tableMissions->insertRow(row);
    ui->tableMissions->setRowHeight(row, 60);

    ui->tableMissions->setItem(row, 0, new QTableWidgetItem(QString::number(mission.id())));
    ui->tableMissions->setItem(row, 1, new QTableWidgetItem(mission.date()));
    ui->tableMissions->setItem(row, 2, new QTableWidgetItem(mission.heureDebut()));
    ui->tableMissions->setItem(row, 3, new QTableWidgetItem(mission.heureFin()));
    ui->tableMissions->setItem(row, 4, new QTableWidgetItem(mission.descMission()));
    ui->tableMissions->setItem(row, 5, new QTableWidgetItem(
        mission.idZone() > 0 ? QString::number(mission.idZone()) : "-"));
    ui->tableMissions->setItem(row, 6, new QTableWidgetItem(
        mission.idVehicule() > 0 ? QString::number(mission.idVehicule()) : "-"));

    QWidget *buttonWidget = new QWidget();
    buttonWidget->setStyleSheet("background-color: transparent;");
    QHBoxLayout *layout = new QHBoxLayout(buttonWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);
    layout->setAlignment(Qt::AlignCenter);
    QSize buttonSize(35, 35);

    QPushButton *btnUpdate = new QPushButton();
    btnUpdate->setIcon(QIcon(QPixmap(":/images/update.png").scaled(
        buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnUpdate->setIconSize(buttonSize);
    btnUpdate->setFixedSize(buttonSize);
    btnUpdate->setFlat(true);
    btnUpdate->setStyleSheet("QPushButton { background: transparent; border: none; }");
    btnUpdate->setCursor(Qt::PointingHandCursor);
    btnUpdate->setProperty("missionId", mission.id());
    connect(btnUpdate, &QPushButton::clicked, this, &MainWindow::onUpdateMissionClicked);

    QPushButton *btnDelete = new QPushButton();
    btnDelete->setIcon(QIcon(QPixmap(":/images/delete.png").scaled(
        buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnDelete->setIconSize(buttonSize);
    btnDelete->setFixedSize(buttonSize);
    btnDelete->setFlat(true);
    btnDelete->setStyleSheet("QPushButton { background: transparent; border: none; }");
    btnDelete->setCursor(Qt::PointingHandCursor);
    btnDelete->setProperty("missionId", mission.id());
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteMissionClicked);

    layout->addWidget(btnUpdate);
    layout->addWidget(btnDelete);
    ui->tableMissions->setCellWidget(row, 7, buttonWidget);
}

//==============================================================================
// MISSIONS ACTIONS
//==============================================================================

void MainWindow::onAddMissionClicked()
{
    editingMissionId = -1;
    showAddMissionPage();
}

void MainWindow::onUpdateMissionClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    editingMissionId = btn->property("missionId").toInt();
    showAddMissionPage();
}

void MainWindow::onDeleteMissionClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int id = btn->property("missionId").toInt();

    auto reply = QMessageBox::question(this, "Confirmation",
        QString("Voulez-vous vraiment supprimer la mission ID %1 ?").arg(id),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Dissociate employees from this mission first
        QSqlQuery qEmp;
        qEmp.prepare("UPDATE EMPLOYE SET ID_MISSION = NULL WHERE ID_MISSION = :id");
        qEmp.bindValue(":id", id);
        qEmp.exec();

        QSqlQuery query;
        query.prepare("DELETE FROM MISSION WHERE ID_MISSION = :id");
        query.bindValue(":id", id);
        if (query.exec()) {
            loadMissions();
            refreshMissionsTable();
            QMessageBox::information(this, "Succès", "Mission supprimée.");
        } else {
            QMessageBox::critical(this, "Erreur DB", query.lastError().text());
        }
    }
}

void MainWindow::onSaveMissionForm()
{
    QDate   selectedDate  = ui->calendarMission->selectedDate();
    QTime   heureDebut    = ui->timeEditDebut->time();
    QTime   heureFin      = ui->timeEditFin->time();
    QString date          = selectedDate.toString("yyyy-MM-dd");
    QString heureDebutStr = heureDebut.toString("HH:mm");
    QString heureFinStr   = heureFin.toString("HH:mm");
    QString desc          = ui->lineEditDesc->text().trimmed();
    int     idZone        = ui->spinIdZone->currentData().toInt();
    int     idVehicule    = ui->spinIdVehicule->currentData().toInt();

    // ── 1. No past dates ───────────────────────────────────────────────────
    if (selectedDate < QDate::currentDate()) {
        QMessageBox::warning(this, "Date invalide",
                             "Vous ne pouvez pas planifier une mission dans le passé.\n"
                             "La date minimale est aujourd'hui.");
        return;
    }
    // ── 2. Start before end ────────────────────────────────────────────────
    if (heureDebut >= heureFin) {
        QMessageBox::warning(this, "Horaire invalide",
                             "L'heure de fin doit être après l'heure de début.");
        return;
    }
    if (heureFin == QTime(0, 0)) {
        QMessageBox::warning(this, "Heure de fin manquante",
                             "Veuillez utiliser le bouton 'Estimer' pour définir l'heure de fin.");
        return;
    }
    // ── 3. Description minimum 5 chars ────────────────────────────────────
    if (desc.length() < 5) {
        QMessageBox::warning(this, "Description invalide",
                             "La description doit contenir au moins 5 caractères.");
        return;
    }
    // ── 4. No duplicate zone on same day ──────────────────────────────────
    for (const auto& m : std::as_const(missions)) {
        if (editingMissionId >= 0 && m.id() == editingMissionId) continue;
        if (m.date() == date && m.idZone() == idZone) {
            QMessageBox::warning(this, "Zone déjà assignée",
                                 QString("La zone ID %1 a déjà une mission planifiée le %2.\n"
                                         "Chaque zone ne peut avoir qu'une seule mission par jour.")
                                     .arg(idZone).arg(date));
            return;
        }
    }
    // ── 5. No same vehicle same day same start time ────────────────────────
    for (const auto& m : std::as_const(missions)) {
        if (editingMissionId >= 0 && m.id() == editingMissionId) continue;
        if (m.idVehicule() == idVehicule && m.date() == date && m.heureDebut() == heureDebutStr) {
            QMessageBox::warning(this, "Véhicule déjà utilisé",
                                 QString("Le véhicule ID %1 est déjà assigné le %2 à %3.\n"
                                         "Un véhicule ne peut pas avoir deux missions au même jour et à la même heure de début.")
                                     .arg(idVehicule).arg(date).arg(heureDebutStr));
            return;
        }
    }

    if (editingMissionId >= 0) {
        QSqlQuery query;
        query.prepare("UPDATE MISSION SET "
                      "DATE_MISSION=TO_DATE(:date,'YYYY-MM-DD'), "
                      "HEURE_DEBUT=:hdebut, HEURE_FIN=:hfin, "
                      "DESC_MISSION=:desc, ID_ZONE=:zone, ID_VEHICULE=:vehicule "
                      "WHERE ID_MISSION=:id");
        query.bindValue(":date",     date);
        query.bindValue(":hdebut",   heureDebutStr);
        query.bindValue(":hfin",     heureFinStr);
        query.bindValue(":desc",     desc);
        query.bindValue(":zone",     idZone > 0 ? QVariant(idZone) : QVariant(QMetaType::fromType<int>()));
        query.bindValue(":vehicule", idVehicule > 0 ? QVariant(idVehicule) : QVariant(QMetaType::fromType<int>()));
        query.bindValue(":id",       editingMissionId);
        if (query.exec()) {
            QMessageBox::information(this, "Succès", "Mission modifiée avec succès.");
        } else {
            QMessageBox::critical(this, "Erreur DB", query.lastError().text());
            return;
        }
    } else {
        QSqlQuery query;
        query.prepare("INSERT INTO MISSION "
                      "(DATE_MISSION, HEURE_DEBUT, HEURE_FIN, DESC_MISSION, ID_ZONE, ID_VEHICULE) "
                      "VALUES (TO_DATE(:date,'YYYY-MM-DD'), :hdebut, :hfin, :desc, :zone, :vehicule)");
        query.bindValue(":date",     date);
        query.bindValue(":hdebut",   heureDebutStr);
        query.bindValue(":hfin",     heureFinStr);
        query.bindValue(":desc",     desc);
        query.bindValue(":zone",     idZone > 0 ? QVariant(idZone) : QVariant(QMetaType::fromType<int>()));
        query.bindValue(":vehicule", idVehicule > 0 ? QVariant(idVehicule) : QVariant(QMetaType::fromType<int>()));
        if (query.exec()) {
            QMessageBox::information(this, "Succès", "Mission ajoutée avec succès.");
        } else {
            QMessageBox::critical(this, "Erreur DB", query.lastError().text());
            return;
        }
    }

    loadMissions();
    editingMissionId = -1;
    showMissionsPage();
}

void MainWindow::onCancelMissionForm()
{
    editingMissionId = -1;
    ui->pageAddMission->setVisible(false);
    ui->pageMissions->setVisible(true);
}

void MainWindow::onCloseMissionForm()
{
    onCancelMissionForm();
}

//==============================================================================
// VEHICULE TABLE SETUP (your original code continues here)
//==============================================================================

void MainWindow::setupVehiculeTableHeaders()
{
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels({
        "ID", "Type", "Capacité (m³)", "État", "Carburant", "Opérations"
    });
    ui->tableWidget->setColumnWidth(0, 60);
    ui->tableWidget->setColumnWidth(1, 180);
    ui->tableWidget->setColumnWidth(2, 120);
    ui->tableWidget->setColumnWidth(3, 130);
    ui->tableWidget->setColumnWidth(4, 120);
    ui->tableWidget->setColumnWidth(5, 200);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
}
// setupSearchTableHeaders removed
// setupSortTableHeaders removed

void MainWindow::refreshVehiculeTable()
{
    ui->tableWidget->setRowCount(0);

    for (int i = 0; i < vehicules.size(); ++i) {
        addVehiculeRowWithButtons(ui->tableWidget->rowCount(), vehicules[i]);
    }
}

// refreshSearchTable removed

// refreshSortTable removed

void MainWindow::addVehiculeRowWithButtons(int row, const Vehicule& vehicule)
{
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setRowHeight(row, 55);

    // col 0 — ID
    auto* idItem = new QTableWidgetItem(QString::number(vehicule.id()));
    idItem->setTextAlignment(Qt::AlignCenter);
    ui->tableWidget->setItem(row, 0, idItem);

    // col 1 — Type
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(vehicule.type()));

    // col 2 — Capacité
    auto* capItem = new QTableWidgetItem(QString::number(vehicule.capaciteMax(), 'f', 1));
    capItem->setTextAlignment(Qt::AlignCenter);
    ui->tableWidget->setItem(row, 2, capItem);

    // col 3 — État  (colored badge)
    auto* etatItem = new QTableWidgetItem(vehicule.etat());
    etatItem->setTextAlignment(Qt::AlignCenter);
    if (vehicule.etat() == "disponible")
        etatItem->setForeground(QColor("#2e7d32"));
    else if (vehicule.etat() == "en panne")
        etatItem->setForeground(QColor("#c0392b"));
    else
        etatItem->setForeground(QColor("#b07d00"));
    ui->tableWidget->setItem(row, 3, etatItem);

    // col 4 — Carburant
    auto* carbItem = new QTableWidgetItem(vehicule.carburant());
    carbItem->setTextAlignment(Qt::AlignCenter);
    ui->tableWidget->setItem(row, 4, carbItem);

    // col 5 — Opérations (Update + Delete + Email)
    QWidget *opsWidget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(opsWidget);
    layout->setContentsMargins(4, 0, 4, 0);
    layout->setSpacing(8);
    layout->setAlignment(Qt::AlignCenter);

    QSize iconSz(32, 32);

    QPushButton *btnUpdate = new QPushButton();
    btnUpdate->setIcon(QIcon(QPixmap(":/images/update.png").scaled(iconSz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnUpdate->setIconSize(iconSz);
    btnUpdate->setFixedSize(iconSz);
    btnUpdate->setFlat(true);
    btnUpdate->setToolTip("Modifier");
    btnUpdate->setProperty("vehiculeId", vehicule.id());
    connect(btnUpdate, &QPushButton::clicked, this, &MainWindow::onUpdateVehiculeClicked);

    QPushButton *btnDelete = new QPushButton();
    btnDelete->setIcon(QIcon(QPixmap(":/images/delete.png").scaled(iconSz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnDelete->setIconSize(iconSz);
    btnDelete->setFixedSize(iconSz);
    btnDelete->setFlat(true);
    btnDelete->setToolTip("Supprimer");
    btnDelete->setProperty("vehiculeId", vehicule.id());
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteVehiculeClicked);

    QPushButton *btnEmail = new QPushButton("📧");
    btnEmail->setFixedSize(38, 32);
    btnEmail->setStyleSheet("QPushButton{background:#8e944e;color:white;border-radius:6px;font-size:14pt;}"
                            "QPushButton:hover{background:#6d7339;}");
    btnEmail->setToolTip("Envoyer email");
    btnEmail->setProperty("vehiculeId", vehicule.id());
    connect(btnEmail, &QPushButton::clicked, this, &MainWindow::onSendEmailClicked);

    layout->addWidget(btnUpdate);
    layout->addWidget(btnDelete);
    layout->addWidget(btnEmail);

    ui->tableWidget->setCellWidget(row, 5, opsWidget);
}

// addVehiculeRowToSearchTable removed

// addVehiculeRowToSortTable removed

//==============================================================================
// VEHICULE ACTIONS
//==============================================================================

void MainWindow::onAddVehiculeClicked()
{
    editingVehiculeId = -1;
    showAddVehiculePage();
}

void MainWindow::onUpdateVehiculeClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int vehiculeId = btn->property("vehiculeId").toInt();
    editingVehiculeId = vehiculeId;
    showAddVehiculePage();
}

void MainWindow::onDeleteVehiculeClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int vehiculeId = btn->property("vehiculeId").toInt();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation",
        QString("Voulez-vous vraiment supprimer le véhicule ID %1?").arg(vehiculeId),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        // Find vehicle and call DB delete
        for (int i = 0; i < allVehicules.size(); ++i) {
            if (allVehicules[i].id() == vehiculeId) {
                if (allVehicules[i].supprimer()) {
                    QMessageBox::information(this, "Suppression", "Véhicule supprimé avec succès!");
                    loadVehicules();  // reload from DB
                    refreshVehiculeTable();
                }
                break;
            }
        }
    }
}

void MainWindow::onSendEmailClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int vehiculeId = btn->property("vehiculeId").toInt();

    QString type, etat, carburant;
    float capacite = 0;
    bool found = false;

    for (const Vehicule &v : std::as_const(allVehicules)) {
        if (v.id() == vehiculeId) {
            type      = v.type();
            capacite  = v.capaciteMax();
            etat      = v.etat();
            carburant = v.carburant();
            found     = true;
            break;
        }
    }

    if (!found) {
        QMessageBox::warning(this, "Erreur", "Véhicule introuvable.");
        return;
    }

    EmailDialog dialog(vehiculeId, type, capacite, etat, carburant, this);
    dialog.exec();
}

//==============================================================================
// BUTTON HANDLERS
//==============================================================================

// onSearchClicked / onSortClicked removed: reference design uses inline search/sort on pageVehiculeList

void MainWindow::onStatsClicked()
{
    showStatsPage();
}

void MainWindow::onExportPDFClicked()
{
    exportVehiculesToPDF();
}

void MainWindow::onChatbotClicked()
{
    showChatbotPage();
}

//==============================================================================
// FORM ACTIONS
//==============================================================================

void MainWindow::onSaveVehiculeForm()
{
    QString type = ui->comboType->currentText();
    float capacite = ui->spinCapacite->value();
    QString etat = ui->comboEtat->currentText();
    QString carburant = ui->comboCarburant->currentText();

    if (capacite <= 0) {
        QMessageBox::warning(this, "Erreur", "La capacité doit être supérieure à 0!");
        return;
    }

    if (editingVehiculeId >= 0) {
        // Update in DB
        for (int i = 0; i < allVehicules.size(); ++i) {
            if (allVehicules[i].id() == editingVehiculeId) {
                allVehicules[i].setType(type);
                allVehicules[i].setCapaciteMax(capacite);
                allVehicules[i].setEtat(etat);
                allVehicules[i].setCarburant(carburant);
                if (allVehicules[i].modifier()) {
                    QMessageBox::information(this, "Succès", "Véhicule modifié avec succès!");
                }
                break;
            }
        }
    } else {
        // Insert into DB — trigger assigns ID automatically
        Vehicule newVehicule(0, type, capacite, etat, carburant);
        if (newVehicule.ajouter()) {
            QMessageBox::information(this, "Succès", "Véhicule ajouté avec succès!");
        }
    }

    editingVehiculeId = -1;
    loadVehicules();   // reload from DB so table reflects real data
    showVehiculePage();
}

void MainWindow::onCancelForm()
{
    editingVehiculeId = -1;
    showVehiculePage();
}

void MainWindow::onApplySearch()
{
    // Reference design: filter directly in the main tableWidget
    QString searchText = ui->lineEditSearch->text().trimmed();

    ui->tableWidget->setRowCount(0);

    for (const auto& v : std::as_const(allVehicules)) {
        bool match = searchText.isEmpty()
            || v.type().contains(searchText, Qt::CaseInsensitive)
            || v.etat().contains(searchText, Qt::CaseInsensitive)
            || v.carburant().contains(searchText, Qt::CaseInsensitive);
        if (match)
            addVehiculeRowWithButtons(ui->tableWidget->rowCount(), v);
    }

    if (ui->tableWidget->rowCount() == 0 && !searchText.isEmpty()) {
        QMessageBox::information(this, "Recherche", "Aucun véhicule trouvé.");
        refreshVehiculeTable();
    }
}

void MainWindow::onApplySort()
{
    // Reference design: sort directly in the main tableWidget
    QString criteria = ui->comboSortCriteria->currentText();
    QList<Vehicule> sortedVehicules = allVehicules;

    if (criteria == "ID") {
        std::sort(sortedVehicules.begin(), sortedVehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.id() < b.id(); });
    } else if (criteria == "Type") {
        std::sort(sortedVehicules.begin(), sortedVehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.type() < b.type(); });
    } else if (criteria == "Carburant") {
        std::sort(sortedVehicules.begin(), sortedVehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.carburant() < b.carburant(); });
    }

    ui->tableWidget->setRowCount(0);
    for (const auto& v : std::as_const(sortedVehicules))
        addVehiculeRowWithButtons(ui->tableWidget->rowCount(), v);
}

void MainWindow::onBackToVehiculeList()
{
    showVehiculePage();
}

//==============================================================================
// UTILITY FUNCTIONS
//==============================================================================

void MainWindow::searchVehicules(const QString& searchText)
{
    QList<Vehicule> filteredVehicules;

    for (const auto& v : std::as_const(allVehicules)) {
        bool match = v.type().contains(searchText, Qt::CaseInsensitive) ||
                     v.etat().contains(searchText, Qt::CaseInsensitive) ||
                     v.carburant().contains(searchText, Qt::CaseInsensitive);

        if (match) {
            filteredVehicules.append(v);
        }
    }

    if (filteredVehicules.isEmpty()) {
        QMessageBox::information(this, "Recherche", "Aucun véhicule trouvé.");
    } else {
        vehicules = filteredVehicules;
    }
}

void MainWindow::sortVehicules(const QString& criteria)
{
    if (criteria == "ID") {
        std::sort(vehicules.begin(), vehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.id() < b.id(); });
    } else if (criteria == "Type") {
        std::sort(vehicules.begin(), vehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.type() < b.type(); });
    } else if (criteria == "Carburant") {
        std::sort(vehicules.begin(), vehicules.end(),
                  [](const Vehicule& a, const Vehicule& b) { return a.carburant() < b.carburant(); });
    }
}

void MainWindow::showVehiculeStats()
{
    int total = allVehicules.size();
    int disponibles = 0;
    int enPanne = 0;

    for (const auto& v : std::as_const(allVehicules)) {
        if (v.etat() == "disponible") disponibles++;
        else if (v.etat() == "en panne") enPanne++;
    }

    QString stats = QString("📊 STATISTIQUES\n\nTotal: %1\nDisponibles: %2\nEn panne: %3")
                        .arg(total).arg(disponibles).arg(enPanne);

    QMessageBox::information(this, "Statistiques", stats);
}

void MainWindow::drawStatsChart()
{
    QString critere = ui->comboStatsCritere->currentData().toString();
    if (critere.isEmpty()) critere = "etat";
    QMap<QString, int> stats = Vehicule::statistiques(critere);
    int total = stats.value("total", 0);

    // Canvas
    const int W = 1100, H = 560;
    const int PIE_D  = 320;
    const int PIE_X  = 60;
    const int PIE_Y  = (H - PIE_D) / 2 + 10;
    const int CX     = PIE_X + PIE_D / 2;
    const int CY     = PIE_Y + PIE_D / 2;
    const int HOLE_R = PIE_D / 4;

    QPixmap pixmap(W, H);
    pixmap.fill(Qt::white);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // Background card
    QPainterPath card;
    card.addRoundedRect(QRectF(8, 8, W-16, H-16), 16, 16);
    p.fillPath(card, QColor("#fafaf7"));
    p.setPen(QPen(QColor("#d0d8a0"), 1.5));
    p.drawPath(card);

    // Title
    QString titre = (critere == "carburant")
        ? "Répartition par Carburant"
        : "Répartition par État";
    p.setFont(QFont("Segoe UI", 17, QFont::Bold));
    p.setPen(QColor("#5a6130"));
    p.drawText(QRect(0, 18, W, 40), Qt::AlignHCenter, titre);

    // decorative underline
    int lc = W/2, lw = 160;
    QLinearGradient uGrad(lc-lw, 0, lc+lw, 0);
    uGrad.setColorAt(0.0, Qt::transparent);
    uGrad.setColorAt(0.3, QColor("#8e944e"));
    uGrad.setColorAt(0.7, QColor("#8e944e"));
    uGrad.setColorAt(1.0, Qt::transparent);
    p.setPen(QPen(QBrush(uGrad), 2));
    p.drawLine(lc-lw, 60, lc+lw, 60);

    // Empty state
    if (total == 0) {
        p.setFont(QFont("Segoe UI", 13));
        p.setPen(QColor("#aaa"));
        p.drawText(QRect(0, 0, W, H), Qt::AlignCenter, "Aucune donnée disponible");
        ui->lblStatsChart->setPixmap(pixmap.scaled(
            ui->lblStatsChart->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        return;
    }

    // Colour palette
    QMap<QString, QColor> palette;
    QList<QColor> colors = {
        QColor("#6b8e23"), QColor("#d4a843"), QColor("#c0392b"),
        QColor("#4a7c59"), QColor("#3b6ea5"), QColor("#8e6bbf"),
        QColor("#b85c38"), QColor("#2e8b8b"), QColor("#a3b86c")
    };
    if (critere == "etat") {
        palette["disponible"]     = colors[0];
        palette["en panne"]       = colors[2];
        palette["en maintenance"] = colors[1];
    } else {
        int ci = 0;
        for (auto it = stats.constBegin(); it != stats.constEnd(); ++it)
            if (it.key() != "total")
                palette[it.key()] = colors[ci++ % colors.size()];
    }

    // Build segments
    QList<QPair<QString,int>> segments;
    for (auto it = stats.constBegin(); it != stats.constEnd(); ++it)
        if (it.key() != "total" && it.value() > 0)
            segments.append({it.key(), it.value()});

    // Donut shadow
    QRect pieRect(PIE_X, PIE_Y, PIE_D, PIE_D);
    p.setPen(Qt::NoPen);
    for (int s = 6; s >= 1; --s) {
        p.setBrush(QColor(0, 0, 0, 6));
        p.drawEllipse(pieRect.adjusted(s, s+2, s, s+2));
    }

    // Draw slices
    int startAngle = 90 * 16;
    for (const auto& seg : segments) {
        int spanAngle = qRound((double)seg.second / total * 360.0 * 16);
        p.setBrush(palette.value(seg.first, QColor("#999")));
        p.setPen(QPen(Qt::white, 2.5));
        p.drawPie(pieRect, startAngle, spanAngle);
        startAngle += spanAngle;
    }

    // Percentage labels
    startAngle = 90 * 16;
    for (const auto& seg : segments) {
        int spanAngle = qRound((double)seg.second / total * 360.0 * 16);
        double pct = (double)seg.second / total * 100.0;
        if (pct >= 6.0) {
            double midRad = qDegreesToRadians((startAngle + spanAngle / 2.0) / 16.0);
            double r = PIE_D / 2.0 * 0.62;
            int lx = CX + (int)(r * qCos(-midRad));
            int ly = CY + (int)(r * qSin(-midRad));
            p.setFont(QFont("Segoe UI", 11, QFont::Bold));
            p.setPen(QColor(0,0,0,60));
            p.drawText(QRect(lx-26,ly-10+1,52,22), Qt::AlignCenter,
                       QString::number(pct,'f',0) + "%");
            p.setPen(Qt::white);
            p.drawText(QRect(lx-26,ly-10,52,22), Qt::AlignCenter,
                       QString::number(pct,'f',0) + "%");
        }
        startAngle += spanAngle;
    }

    // Donut hole
    p.setBrush(QColor("#fafaf7")); p.setPen(Qt::NoPen);
    p.drawEllipse(QPoint(CX, CY), HOLE_R, HOLE_R);
    p.setPen(QPen(QColor("#c8d080"), 2)); p.setBrush(Qt::NoBrush);
    p.drawEllipse(QPoint(CX, CY), HOLE_R, HOLE_R);
    p.setFont(QFont("Segoe UI", 20, QFont::Bold));
    p.setPen(QColor("#5a6130"));
    p.drawText(QRect(CX-HOLE_R, CY-22, HOLE_R*2, 26), Qt::AlignCenter, QString::number(total));
    p.setFont(QFont("Segoe UI", 9));
    p.setPen(QColor("#888"));
    p.drawText(QRect(CX-HOLE_R, CY+5, HOLE_R*2, 16), Qt::AlignCenter, "véhicule(s)");

    // Legend panel
    const int LGD_X  = PIE_X + PIE_D + 70;
    const int LGD_W  = W - LGD_X - 30;
    const int BOX_SZ = 16;
    const int LINE_H = qMax(54, (H - 100) / qMax(1, segments.size()));
    int ly2 = 80;

    for (int si = 0; si < segments.size(); ++si) {
        const auto& seg = segments[si];
        QColor col = palette.value(seg.first, QColor("#999"));
        double pct = (double)seg.second / total * 100.0;

        // coloured pill
        QPainterPath pill;
        pill.addRoundedRect(LGD_X, ly2 + 3, BOX_SZ, BOX_SZ, 5, 5);
        p.fillPath(pill, col);

        // category name
        QString nom = seg.first;
        if (!nom.isEmpty()) nom[0] = nom[0].toUpper();
        if (nom.length() > 20) nom = nom.left(19) + "…";
        p.setFont(QFont("Segoe UI", 11, QFont::Bold));
        p.setPen(QColor("#2c2c2a"));
        p.drawText(QRect(LGD_X + BOX_SZ + 10, ly2, LGD_W - BOX_SZ - 50, 22),
                   Qt::AlignVCenter | Qt::AlignLeft, nom);

        // count badge
        QString badge = QString::number(seg.second);
        QRect badgeR(LGD_X + LGD_W - 40, ly2 + 2, 38, 18);
        p.setBrush(col.lighter(170)); p.setPen(Qt::NoPen);
        p.drawRoundedRect(badgeR, 9, 9);
        p.setFont(QFont("Segoe UI", 9, QFont::Bold));
        p.setPen(col.darker(140));
        p.drawText(badgeR, Qt::AlignCenter, badge);

        // progress bar
        int barW = LGD_W - BOX_SZ - 14, barH = 7, barY = ly2 + 26;
        int fillW = qRound(barW * pct / 100.0);
        p.setBrush(QColor("#e8e8e0")); p.setPen(Qt::NoPen);
        p.drawRoundedRect(LGD_X + BOX_SZ + 10, barY, barW, barH, 3, 3);
        if (fillW > 0) {
            QLinearGradient bGrad(LGD_X + BOX_SZ + 10, 0,
                                  LGD_X + BOX_SZ + 10 + fillW, 0);
            bGrad.setColorAt(0, col.lighter(120));
            bGrad.setColorAt(1, col);
            p.setBrush(bGrad);
            p.drawRoundedRect(LGD_X + BOX_SZ + 10, barY, fillW, barH, 3, 3);
        }
        p.setFont(QFont("Segoe UI", 9));
        p.setPen(QColor("#888"));
        p.drawText(QRect(LGD_X + BOX_SZ + 10, barY + 9, barW, 15), Qt::AlignLeft,
                   QString("%1%").arg(QString::number(pct, 'f', 1)));

        // divider
        if (si < segments.size() - 1) {
            p.setPen(QPen(QColor("#e0e0d8"), 1));
            p.drawLine(LGD_X, ly2 + LINE_H - 4, LGD_X + LGD_W, ly2 + LINE_H - 4);
        }
        ly2 += LINE_H;
    }

    // Footer
    p.setFont(QFont("Segoe UI", 9));
    p.setPen(QColor("#aaa"));
    QString footerCritere = (critere == "carburant") ? "Carburant" : "État";
    p.drawText(QRect(0, H - 28, W, 20), Qt::AlignCenter,
               QString("Total : %1 véhicule(s)   •   Critère : %2")
                   .arg(total).arg(footerCritere));

    p.end();
    ui->lblStatsChart->setPixmap(pixmap.scaled(
        ui->lblStatsChart->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
void MainWindow::exportVehiculesToPDF()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter",
                                                    "vehicules.html", "HTML Files (*.html)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible de créer le fichier!");
        return;
    }

    QString html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><style>"
                   "body{font-family:Arial;margin:40px;}h1{color:#8e944e;text-align:center;}"
                   "table{width:100%;border-collapse:collapse;margin-top:20px;}"
                   "th,td{border:1px solid #8e944e;padding:12px;text-align:left;}"
                   "th{background-color:#8e944e;color:white;}</style></head><body>"
                   "<h1>Liste des Véhicules</h1><table>"
                   "<tr><th>ID</th><th>Type</th><th>Capacité</th><th>État</th><th>Carburant</th></tr>";

    for (const auto& v : std::as_const(allVehicules)) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3 m³</td><td>%4</td><td>%5</td></tr>")
                    .arg(v.id())
                    .arg(v.type())
                    .arg(v.capaciteMax(), 0, 'f', 1)
                    .arg(v.etat())
                    .arg(v.carburant());
    }

    html += "</table></body></html>";

    QTextStream out(&file);
    out << html;
    file.close();

    QMessageBox::information(this, "Export", "Fichier HTML créé avec succès!\nOuvrez-le dans un navigateur.");
}

//==============================================================================
// MISSIONS (EXAMPLE)
//==============================================================================

//==============================================================================
// SIDEBAR ANIMATION
//==============================================================================

void MainWindow::on_pushButton_clicked()
{
    static bool isCollapsed = false;
    const bool collapsing = !isCollapsed;

    const int expandedContentX = 230;
    const int collapsedContentX = 105;
    const int targetContentX = collapsing ? collapsedContentX : expandedContentX;
    const int targetContentW = width() - targetContentX;

    const QRect expandedLineRect(8, 34, 214, 804);
    const QRect collapsedLineRect(8, 34, 92, 804);

    const int expandedBtnX = 10;
    const int expandedBtnW = 211;
    const int collapsedBtnX = 8;
    const int collapsedBtnW = 84;

    const int expandedIconX = 30;
    const int expandedIconSize = 41;
    const int collapsedIconX = 24;
    const int collapsedIconSize = 52;

    static const QString txtEmploye = "Employé";
    static const QString txtPoubelle = "Poubelle";
    static const QString txtZone = "Zone";
    static const QString txtVehicule = "Véhicule";
    static const QString txtMissions = "Missions";
    static const QString txtParking = "Parking";

    ui->pushButton_7->setText(collapsing ? "" : txtEmploye);
    ui->pushButton_6->setText(collapsing ? "" : txtPoubelle);
    ui->pushButton_5->setText(collapsing ? "" : txtZone);
    ui->pushButton_9->setText(collapsing ? "" : txtVehicule);
    ui->pushButton_8->setText(collapsing ? "" : txtMissions);
    ui->pushButton_10->setText(collapsing ? "" : txtParking);
        ui->pushButton->setText(collapsing ? ">" : "<");
        ui->pushButton->setStyleSheet(
                collapsing
                        ? "QPushButton {"
                            "background-color: #8e944e;"
                            "border: 2px solid black;"
                            "border-radius: 22px;"
                            "color: white;"
                            "font-size: 20pt;"
                            "font-weight: bold;"
                            "padding: 0px;"
                            "}"
                            "QPushButton:hover { background-color: #6d7339; color: white; }"
                            "QPushButton:pressed { background-color: #6d7339; }"
                        : "QPushButton {"
                            "background-color: #8e944e;"
                            "border: 2px solid black;"
                            "border-radius: 30px;"
                            "color: white;"
                            "font-size: 24pt;"
                            "font-weight: bold;"
                            "padding: 0px;"
                            "}"
                            "QPushButton:hover { background-color: #6d7339; color: white; }"
                            "QPushButton:pressed { background-color: #6d7339; }");

    auto makeGeomAnim = [&](QWidget *w, const QRect &target, int duration = 240) {
        auto *anim = new QPropertyAnimation(w, "geometry");
        anim->setDuration(duration);
        anim->setEasingCurve(QEasingCurve::OutCubic);
        anim->setStartValue(w->geometry());
        anim->setEndValue(target);

        if (w == ui->logo) {
            connect(anim, &QVariantAnimation::valueChanged, this, [this]() {
                applySmoothPixmap(ui->logo, originalLogoPixmap);
            });
        } else if (w == ui->parking_icon) {
            connect(anim, &QVariantAnimation::valueChanged, this, [this]() {
                applySmoothPixmap(ui->parking_icon, makeParkingSignPixmap(ui->parking_icon->size()));
            });
        }

        return anim;
    };

    auto *group = new QParallelAnimationGroup(this);

    group->addAnimation(makeGeomAnim(
        ui->line,
        collapsing ? collapsedLineRect : expandedLineRect));

    group->addAnimation(makeGeomAnim(
        ui->pushButton,
        collapsing ? QRect(22, 734, 52, 44) : QRect(70, 720, 84, 61)));

    group->addAnimation(makeGeomAnim(
        ui->logo,
        collapsing ? QRect(10, 36, 84, 102) : QRect(6, 14, 232, 206)));

    const int yEmploye = 220;
    const int yPoubelle = 300;
    const int yZone = 380;
    const int yVehicule = 460;
    const int yMissions = 540;
    const int yParking = 620;

    group->addAnimation(makeGeomAnim(
        ui->pushButton_7,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yEmploye,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));
    group->addAnimation(makeGeomAnim(
        ui->pushButton_6,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yPoubelle,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));
    group->addAnimation(makeGeomAnim(
        ui->pushButton_5,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yZone,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));
    group->addAnimation(makeGeomAnim(
        ui->pushButton_9,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yVehicule,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));
    group->addAnimation(makeGeomAnim(
        ui->pushButton_8,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yMissions,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));
    group->addAnimation(makeGeomAnim(
        ui->pushButton_10,
        QRect(collapsing ? collapsedBtnX : expandedBtnX, yParking,
              collapsing ? collapsedBtnW : expandedBtnW, 74)));

    group->addAnimation(makeGeomAnim(
        ui->employe_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 240,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));
    group->addAnimation(makeGeomAnim(
        ui->poubelle_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 320,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));
    group->addAnimation(makeGeomAnim(
        ui->zone_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 400,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));
    group->addAnimation(makeGeomAnim(
        ui->vehicule_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 480,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));
    group->addAnimation(makeGeomAnim(
        ui->missions_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 560,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));
    group->addAnimation(makeGeomAnim(
        ui->parking_icon,
        QRect(collapsing ? collapsedIconX : expandedIconX, 640,
              collapsing ? collapsedIconSize : expandedIconSize,
              collapsing ? collapsedIconSize : expandedIconSize)));

    group->addAnimation(makeGeomAnim(ui->pageVehiculeList, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageAddVehicule, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageStats, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageChatbot, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageMissions, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageAddMission, QRect(targetContentX, 0, targetContentW, 850)));
    group->addAnimation(makeGeomAnim(ui->pageMissionStats, QRect(targetContentX, 0, targetContentW, 850)));

    if (employePages) {
        group->addAnimation(makeGeomAnim(employePages, QRect(targetContentX, 0, targetContentW, 850)));
    }
    if (zonePages) {
        group->addAnimation(makeGeomAnim(zonePages, QRect(targetContentX, 0, targetContentW, 850)));
    }
    if (poubellePages) {
        group->addAnimation(makeGeomAnim(poubellePages, QRect(targetContentX, 0, targetContentW, 850)));
    }
    if (parkingPages) {
        group->addAnimation(makeGeomAnim(parkingPages, QRect(targetContentX, 0, targetContentW, 850)));
    }

    connect(group, &QParallelAnimationGroup::finished, this, [this, group]() {
        // Refresh pixmaps at final target size to keep logo/icons crisp after animation.
        auto scaleLabel = [](QLabel *lbl, const QString &resPath) {
            if (!lbl) return;
            QPixmap src(resPath);
            if (src.isNull()) return;
            lbl->setPixmap(src.scaled(lbl->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        };

        if (ui->logo && !originalLogoPixmap.isNull()) {
            applySmoothPixmap(ui->logo, originalLogoPixmap);
        }
        scaleLabel(ui->missions_icon, ":/images/mission_logo.png");
        scaleLabel(ui->zone_icon, ":/images/zone_icon.png");
        scaleLabel(ui->poubelle_icon, ":/images/poubelle_icon.png");
        scaleLabel(ui->employe_icon, ":/images/employe_icon.png");
        scaleLabel(ui->vehicule_icon, ":/images/truck_icon.png");
        applySmoothPixmap(ui->parking_icon, makeParkingSignPixmap(ui->parking_icon->size()));

        group->deleteLater();
    });
    group->start();

    isCollapsed = collapsing;
}

//==============================================================================
// NAVIGATION SLOTS
//==============================================================================

void MainWindow::on_pushButton_5_clicked()
{
    // Cacher toutes les pages véhicule et missions
    clearAllPages();

    if (employePages) {
        employePages->hide();
    }

    if (poubellePages) {
        poubellePages->hide();
    }

    // Afficher la page Zone
    if (zonePages) {
        zonePages->show();
        zonePages->raise();
    }

    currentPage = PAGE_ZONES;
}

void MainWindow::on_pushButton_6_clicked()  // Poubelle
{
    if (zonePages) {
        zonePages->hide();
    }
    if (employePages) {
        employePages->hide();
    }
    if (poubellePages) {
        poubellePages->show();
    }
    clearAllPages();
    showPoubellePage();
}

void MainWindow::on_pushButton_7_clicked()  // Employe
{
    if (zonePages) {
        zonePages->hide();
    }
    if (poubellePages) {
        poubellePages->hide();
    }
    clearAllPages();
    if (employePages) {
        employePages->show();
        employePages->raise();
    }
    currentPage = PAGE_EMPLOYE;
}

void MainWindow::on_pushButton_8_clicked()  // Missions
{
    if (zonePages) {
        zonePages->hide();
    }
    if (employePages) {
        employePages->hide();
    }
    if (poubellePages) {
        poubellePages->hide();
    }
    clearAllPages();
    showMissionsPage();
}

void MainWindow::on_pushButton_9_clicked()  // Vehicule
{
    if (zonePages) {
        zonePages->hide();
    }
    if (employePages) {
        employePages->hide();
    }
    if (poubellePages) {
        poubellePages->hide();
    }
    clearAllPages();
    showVehiculePage();
}

//==============================================================================
// PARKING PAGE
//==============================================================================
void MainWindow::showParkingPage()
{
    clearAllPages();
    currentPage = PAGE_PARKING;
    if (zonePages)     zonePages->setVisible(false);
    if (employePages)  employePages->setVisible(false);
    if (poubellePages) poubellePages->setVisible(false);
    parkingPages->setVisible(true);
    parkingPages->raise();
    parkingPages->refreshFromDatabase();
}

void MainWindow::on_pushButton_10_clicked()
{
    showParkingPage();
}

//==============================================================================
// CHATBOT — appendChatMessage / onChatSendClicked / response / error
//==============================================================================
void MainWindow::appendChatMessage(const QString &sender, const QString &message, const QString &color)
{
    QString htmlMsg = QString(
        "<p style='margin:8px 0;'>"
        "<span style='font-weight:bold; color:%1; font-size:10pt;'>%2</span><br>"
        "<span style='color:#333; font-size:10pt;'>%3</span>"
        "</p>"
    ).arg(color, sender, message.toHtmlEscaped().replace("\n", "<br>"));

    QString currentHtml = ui->textChatDisplay->toHtml();
    ui->textChatDisplay->setHtml(currentHtml + htmlMsg);

    QTextCursor cursor = ui->textChatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textChatDisplay->setTextCursor(cursor);
    ui->textChatDisplay->ensureCursorVisible();
}

void MainWindow::onChatSendClicked()
{
    QString userInput = ui->lineEditChatInput->text().trimmed();
    if (userInput.isEmpty() || chatWaitingForResponse) return;

    appendChatMessage("👤 Vous", userInput, "#2C3E50");

    chatWaitingForResponse = true;
    ui->btnSendChat->setEnabled(false);
    ui->lineEditChatInput->setEnabled(false);
    ui->lineEditChatInput->clear();

    QString loadingHtml =
        "<p id='loading' style='margin:8px 0; color:#8e944e; font-size:10pt;'>"
        "<b>🤖 EcoBot</b> est en train de réfléchir... ⏳"
        "</p>";
    QString currentHtml = ui->textChatDisplay->toHtml();
    ui->textChatDisplay->setHtml(currentHtml + loadingHtml);

    QTextCursor cursor = ui->textChatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textChatDisplay->setTextCursor(cursor);

    geminiApi->sendMessage(userInput);
}

void MainWindow::onChatResponseReceived(const QString &response)
{
    chatWaitingForResponse = false;
    ui->btnSendChat->setEnabled(true);
    ui->lineEditChatInput->setEnabled(true);
    ui->lineEditChatInput->setFocus();

    QString html = ui->textChatDisplay->toHtml();
    html.replace(QRegularExpression(
        "<p[^>]*>\\s*<b>🤖 EcoBot</b> est en train de réfléchir\\.\\.\\. ⏳\\s*</p>",
        QRegularExpression::DotMatchesEverythingOption), "");
    ui->textChatDisplay->setHtml(html);

    appendChatMessage("🤖 EcoBot", response, "#8e944e");
}

void MainWindow::onChatErrorOccurred(const QString &error)
{
    chatWaitingForResponse = false;
    ui->btnSendChat->setEnabled(true);
    ui->lineEditChatInput->setEnabled(true);
    ui->lineEditChatInput->setFocus();

    QString html = ui->textChatDisplay->toHtml();
    html.replace(QRegularExpression(
        "<p[^>]*>\\s*<b>🤖 EcoBot</b> est en train de réfléchir\\.\\.\\. ⏳\\s*</p>",
        QRegularExpression::DotMatchesEverythingOption), "");
    ui->textChatDisplay->setHtml(html);

    QString errorMsg = QString(
        "<p style='margin:8px 0; padding:10px; background-color:#fff3f3; "
        "border-left:4px solid #dc3545; border-radius:4px;'>"
        "<span style='color:#dc3545; font-weight:bold; font-size:10pt;'>⚠️ Erreur</span><br>"
        "<span style='color:#666; font-size:9pt;'>%1</span><br>"
        "<span style='color:#888; font-size:9pt;'>Veuillez réessayer.</span>"
        "</p>"
    ).arg(error.toHtmlEscaped());

    QString currentHtml = ui->textChatDisplay->toHtml();
    ui->textChatDisplay->setHtml(currentHtml + errorMsg);

    QTextCursor cursor = ui->textChatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textChatDisplay->setTextCursor(cursor);
}

// ─── Mission search ───────────────────────────────────────────────────────────
void MainWindow::on_btnSearchMission_clicked()
{
    QString keyword = ui->lineSearchMission->text().trimmed().toLower();
    ui->tableMissions->setRowCount(0);

    for (const auto &m : std::as_const(missions)) {
        if (keyword.isEmpty() || m.descMission().toLower().contains(keyword))
            addMissionRowWithButtons(ui->tableMissions->rowCount(), m);
    }
}

// ─── Mission sort / group ─────────────────────────────────────────────────────
void MainWindow::on_btnApplySortGroup_clicked()
{
    ui->tableMissions->setRowCount(0);
    int row = 0;

    if (ui->checkSortByZone->isChecked()) {
        QList<Mission> sorted = missions;
        std::sort(sorted.begin(), sorted.end(),
                  [](const Mission& a, const Mission& b) {
                      return a.descMission().toLower() < b.descMission().toLower();
                  });
        for (const auto& m : sorted)
            addMissionRowWithButtons(row++, m);
    } else {
        for (const auto& m : missions)
            addMissionRowWithButtons(row++, m);
    }
}

// ─── Estimate end time (start + 1 hour) ──────────────────────────────────────
void MainWindow::on_btnEstimerFin_clicked()
{
    QString desc = ui->lineEditDesc->text().trimmed();
    QTime debut = ui->timeEditDebut->time();

    if (!debut.isValid()) {
        QMessageBox::warning(this, "Erreur", "Veuillez d'abord sélectionner une heure de début.");
        return;
    }
    if (desc.length() < 5) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer une description de mission avant d'estimer.");
        return;
    }

    // ── Build the AI dialog ──────────────────────────────────────────────
    QDialog *aiDlg = new QDialog(this);
    aiDlg->setWindowTitle("🤖 Estimation IA");
    aiDlg->setFixedSize(520, 380);
    aiDlg->setStyleSheet("background-color: #1e1e2e; border-radius: 12px;");
    aiDlg->setAttribute(Qt::WA_DeleteOnClose);

    QVBoxLayout *dlgLayout = new QVBoxLayout(aiDlg);
    dlgLayout->setContentsMargins(24, 24, 24, 24);
    dlgLayout->setSpacing(14);

    QLabel *titleLbl = new QLabel("🤖 Prédiction avec IA  —  veuillez patienter...");
    titleLbl->setStyleSheet("color: #cdd6f4; font-size: 13pt; font-weight: bold;");
    titleLbl->setAlignment(Qt::AlignCenter);
    dlgLayout->addWidget(titleLbl);

    QLabel *subLbl = new QLabel("Analyse de la mission en cours...");
    subLbl->setStyleSheet("color: #a6adc8; font-size: 10pt;");
    subLbl->setAlignment(Qt::AlignCenter);
    dlgLayout->addWidget(subLbl);

    QTextEdit *thinkBox = new QTextEdit();
    thinkBox->setReadOnly(true);
    thinkBox->setStyleSheet(
        "background-color: #181825; color: #a6e3a1;"
        "font-family: Consolas, monospace; font-size: 10pt;"
        "border: 1px solid #313244; border-radius: 8px; padding: 8px;"
        );
    thinkBox->setPlaceholderText("L'IA réfléchit...");
    dlgLayout->addWidget(thinkBox);

    QLabel *dotsLbl = new QLabel("⏳ Connexion à l'IA");
    dotsLbl->setStyleSheet("color: #89b4fa; font-size: 11pt;");
    dotsLbl->setAlignment(Qt::AlignCenter);
    dlgLayout->addWidget(dotsLbl);

    aiDlg->show();

    // ── Animate dots ─────────────────────────────────────────────────────
    QTimer *dotTimer = new QTimer(aiDlg);
    int *dotCount = new int(0);
    connect(dotTimer, &QTimer::timeout, aiDlg, [=]() {
        *dotCount = (*dotCount + 1) % 4;
        QString dots(*dotCount, '.');
        dotsLbl->setText("⏳ L'IA analyse votre mission" + dots);
    });
    dotTimer->start(400);

    // ── Thinking steps ───────────────────────────────────────────────────
    QStringList thinkingSteps = {
        "→ Lecture de la description de la mission...",
        "→ Identification du type de tâche...",
        "→ Estimation de la complexité...",
        "→ Calcul du temps nécessaire...",
        "→ Vérification des paramètres...",
        "→ Génération de la prédiction finale..."
    };

    int *stepIdx = new int(0);
    QTimer *stepTimer = new QTimer(aiDlg);
    connect(stepTimer, &QTimer::timeout, aiDlg, [=]() {
        if (*stepIdx < thinkingSteps.size()) {
            thinkBox->append(thinkingSteps[*stepIdx]);
            (*stepIdx)++;
        } else {
            stepTimer->stop();
        }
    });
    stepTimer->start(600);

    // ── Call Groq API ─────────────────────────────────────────────────────
    if (!m_nam) m_nam = new QNetworkAccessManager(this);

    QString apiKey = qEnvironmentVariable("GROQ_API_KEY");
    if (apiKey.isEmpty()) {
        dotTimer->stop();
        stepTimer->stop();
        aiDlg->close();
        QMessageBox::warning(this, "Cle API manquante",
                             "Definissez la variable d'environnement GROQ_API_KEY.");
        return;
    }

    QString prompt = QString(
                         "Tu es un expert en planification de missions de collecte de déchets. "
                         "On te donne une description de mission et une heure de début. "
                         "Tu dois estimer l'heure de fin réaliste.\n\n"
                         "Description: %1\n"
                         "Heure de début: %2\n\n"
                         "Réponds UNIQUEMENT avec ce format exact (rien d'autre):\n"
                         "DUREE: X heures Y minutes\n"
                         "HEURE_FIN: HH:MM\n"
                         "RAISON: (une phrase courte expliquant ton estimation)"
                         ).arg(desc).arg(debut.toString("HH:mm"));

    QJsonObject msgObj;
    msgObj["role"] = "user";
    msgObj["content"] = prompt;

    QJsonObject body;
    body["model"] = "llama-3.3-70b-versatile";
    body["max_tokens"] = 150;
    body["temperature"] = 0.3;
    body["messages"] = QJsonArray{ msgObj };

    QNetworkRequest req(QUrl("https://api.groq.com/openai/v1/chat/completions"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", QString("Bearer " + apiKey).toUtf8());

    QNetworkReply *reply = m_nam->post(req, QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        dotTimer->stop();
        stepTimer->stop();
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            aiDlg->close();
            QByteArray errData = reply->readAll();
            QMessageBox::critical(this, "Erreur IA",
                                  "Impossible de contacter l'IA.\n" + reply->errorString() + "\n\n" + QString(errData));
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        QString aiText = doc["choices"][0]["message"]["content"].toString().trimmed();

        thinkBox->append("\n✅ Réponse de l'IA reçue:\n");
        thinkBox->append(aiText);

        QTime estimatedFin;
        QRegularExpression rx("HEURE_FIN:\\s*(\\d{1,2}:\\d{2})");
        QRegularExpressionMatch match = rx.match(aiText);
        if (match.hasMatch()) {
            estimatedFin = QTime::fromString(match.captured(1), "HH:mm");
        }

        if (!estimatedFin.isValid()) {
            estimatedFin = debut.addSecs(3600);
            thinkBox->append("\n⚠️ Format inattendu — fallback: +1h utilisé.");
        }

        QTime finalTime = estimatedFin;

        thinkBox->append("\n🔄 Finalisation de l'estimation...");
        QTimer::singleShot(3000, aiDlg, [=]() {
            dotsLbl->setText("✅ Estimation terminée !");
            dotsLbl->setStyleSheet("color: #a6e3a1; font-size: 11pt; font-weight: bold;");
            titleLbl->setText("🤖 Estimation IA — Terminée");
            subLbl->setText("Heure de fin estimée : " + finalTime.toString("HH:mm"));
            subLbl->setStyleSheet("color: #a6e3a1; font-size: 12pt; font-weight: bold;");

            QPushButton *btnClose = new QPushButton("✔ Appliquer cette estimation");
            btnClose->setStyleSheet(
                "QPushButton { background-color: #a6e3a1; color: #1e1e2e; font-weight: bold;"
                "border-radius: 8px; padding: 10px; font-size: 11pt; }"
                "QPushButton:hover { background-color: #89dceb; }"
                );
            aiDlg->layout()->addWidget(btnClose);

            connect(btnClose, &QPushButton::clicked, aiDlg, [=]() {
                ui->timeEditFin->setTime(finalTime);
                aiDlg->close();
            });
        });
    });
}

// ─── Open mission stats page ──────────────────────────────────────────────────
void MainWindow::onMissionStatsClicked()
{
    showMissionStatsPage();
}

void MainWindow::showMissionStatsPage()
{
    clearAllPages();
    ui->pageMissionStats->setVisible(true);

    disconnect(ui->btnBackFromMissionStats, nullptr, nullptr, nullptr);
    connect(ui->btnBackFromMissionStats, &QPushButton::clicked,
            this, &MainWindow::showMissionsPage);

    const int CW = 530, CH = 700;

    // ── LEFT: summary + recent missions ──────────────────────────────────────
    {
        int total     = missions.size();
        int today     = 0, thisMonth = 0;
        QString todayStr = QDate::currentDate().toString("yyyy-MM-dd");
        QString monthStr = QDate::currentDate().toString("yyyy-MM");
        for (const auto &m : std::as_const(missions)) {
            if (m.date() == todayStr)          ++today;
            if (m.date().startsWith(monthStr)) ++thisMonth;
        }

        QPixmap pix(CW, CH);
        pix.fill(Qt::white);
        QPainter p(&pix);
        p.setRenderHint(QPainter::Antialiasing);

        // title
        p.setFont(QFont("Segoe UI", 13, QFont::Bold));
        p.setPen(QColor("#8e944e"));
        p.drawText(QRect(0, 16, CW, 36), Qt::AlignHCenter, "Résumé des Missions");

        // underline
        p.setPen(QPen(QColor("#8e944e"), 2));
        p.drawLine(CW/2 - 80, 54, CW/2 + 80, 54);

        // stat cards
        auto drawCard = [&](int x, int y, int w, int h,
                            const QString &val, const QString &lbl, QColor col) {
            p.setBrush(col.lighter(170));
            p.setPen(Qt::NoPen);
            p.drawRoundedRect(x, y, w, h, 10, 10);
            p.setFont(QFont("Segoe UI", 22, QFont::Bold));
            p.setPen(col.darker(130));
            p.drawText(QRect(x, y + 8, w, 36), Qt::AlignCenter, val);
            p.setFont(QFont("Segoe UI", 9));
            p.setPen(QColor("#666"));
            p.drawText(QRect(x, y + 46, w, 20), Qt::AlignCenter, lbl);
        };

        int cardW = 140, cardH = 72, cardY = 68, gap = 15;
        int startX = (CW - 3*cardW - 2*gap) / 2;
        drawCard(startX,              cardY, cardW, cardH,
                 QString::number(total),     "Total",         QColor("#8e944e"));
        drawCard(startX + cardW + gap, cardY, cardW, cardH,
                 QString::number(today),     "Aujourd'hui",   QColor("#05668D"));
        drawCard(startX+2*(cardW+gap), cardY, cardW, cardH,
                 QString::number(thisMonth), "Ce mois",       QColor("#02C39A"));

        // recent missions list
        p.setFont(QFont("Segoe UI", 11, QFont::Bold));
        p.setPen(QColor("#8e944e"));
        p.drawText(QRect(20, 158, CW - 40, 28), Qt::AlignLeft, "5 dernières missions");

        p.setPen(QPen(QColor("#e0e0e0"), 1));
        p.drawLine(20, 188, CW - 20, 188);

        int itemY = 196;
        int start = qMax(0, missions.size() - 5);
        for (int i = missions.size() - 1; i >= start; --i) {
            const Mission &m = missions[i];

            // date badge
            p.setBrush(QColor("#f0f3e8"));
            p.setPen(Qt::NoPen);
            p.drawRoundedRect(20, itemY, 90, 22, 6, 6);
            p.setFont(QFont("Segoe UI", 8, QFont::Bold));
            p.setPen(QColor("#5a6130"));
            p.drawText(QRect(20, itemY, 90, 22), Qt::AlignCenter, m.date());

            // time
            p.setFont(QFont("Segoe UI", 8));
            p.setPen(QColor("#888"));
            p.drawText(QRect(118, itemY, 80, 22), Qt::AlignLeft | Qt::AlignVCenter,
                       m.heureDebut() + " → " + m.heureFin());

            // description
            p.setFont(QFont("Segoe UI", 10));
            p.setPen(QColor("#2c2c2a"));
            QString desc = m.descMission();
            if (desc.length() > 35) desc = desc.left(34) + "…";
            p.drawText(QRect(20, itemY + 24, CW - 40, 20), Qt::AlignLeft, desc);

            // zone + vehicle chips
            p.setBrush(QColor("#fcd4d4")); p.setPen(Qt::NoPen);
            p.drawRoundedRect(20, itemY + 46, 80, 18, 5, 5);
            p.setFont(QFont("Segoe UI", 8)); p.setPen(QColor("#a32d2d"));
            p.drawText(QRect(20, itemY + 46, 80, 18), Qt::AlignCenter,
                       "Zone " + QString::number(m.idZone()));

            p.setBrush(QColor("#d4eafc")); p.setPen(Qt::NoPen);
            p.drawRoundedRect(108, itemY + 46, 90, 18, 5, 5);
            p.setFont(QFont("Segoe UI", 8)); p.setPen(QColor("#05668D"));
            p.drawText(QRect(108, itemY + 46, 90, 18), Qt::AlignCenter,
                       "Véhicule " + QString::number(m.idVehicule()));

            // divider
            p.setPen(QPen(QColor("#f0f0f0"), 1));
            p.drawLine(20, itemY + 70, CW - 20, itemY + 70);

            itemY += 76;
        }

        p.end();

        QLabel *lbl = ui->missionStatsLeftContainer->findChild<QLabel*>("lblLeft");
        if (!lbl) {
            lbl = new QLabel(ui->missionStatsLeftContainer);
            lbl->setObjectName("lblLeft");
        }
        lbl->setGeometry(0, 0, CW, CH);
        lbl->setPixmap(pix);
        lbl->show();
        lbl->raise();
    }

    // ── RIGHT: missions per zone bar chart ────────────────────────────────────
    {
        QMap<int, int> perZone;
        for (const auto &m : std::as_const(missions))
            if (m.idZone() > 0) perZone[m.idZone()]++;

        QPixmap pix(CW, CH);
        pix.fill(Qt::white);
        QPainter p(&pix);
        p.setRenderHint(QPainter::Antialiasing);

        p.setFont(QFont("Segoe UI", 13, QFont::Bold));
        p.setPen(QColor("#8e944e"));
        p.drawText(QRect(0, 16, CW, 36), Qt::AlignHCenter, "Missions par Zone");

        p.setPen(QPen(QColor("#8e944e"), 2));
        p.drawLine(CW/2 - 80, 54, CW/2 + 80, 54);

        if (perZone.isEmpty()) {
            p.setFont(QFont("Segoe UI", 12));
            p.setPen(QColor("#aaa"));
            p.drawText(QRect(0, 0, CW, CH), Qt::AlignCenter, "Aucune donnée");
        } else {
            int maxVal = *std::max_element(perZone.cbegin(), perZone.cend());
            if (maxVal == 0) maxVal = 1;

            int mL = 50, mR = 20, mT = 70, mB = 60;
            int chartW = CW - mL - mR;
            int chartH = CH - mT - mB;
            int n = perZone.size();
            int barW = qMin(60, chartW / (n * 2));

            QList<QColor> palette = {
                QColor("#8e944e"), QColor("#05668D"), QColor("#02C39A"),
                QColor("#c0392b"), QColor("#f39c12"), QColor("#8e44ad")
            };

            // Y axis gridlines
            p.setPen(QPen(QColor("#f0f0f0"), 1));
            for (int g = 1; g <= 4; g++) {
                int gy = mT + chartH - (chartH * g / 4);
                p.drawLine(mL, gy, mL + chartW, gy);
                p.setFont(QFont("Segoe UI", 8));
                p.setPen(QColor("#aaa"));
                p.drawText(QRect(0, gy - 8, mL - 4, 16), Qt::AlignRight | Qt::AlignVCenter,
                           QString::number(maxVal * g / 4));
                p.setPen(QPen(QColor("#f0f0f0"), 1));
            }

            int idx = 0;
            int totalBarSpace = n * barW + (n - 1) * barW;
            int startX = mL + (chartW - totalBarSpace) / 2;

            for (auto it = perZone.cbegin(); it != perZone.cend(); ++it, ++idx) {
                int bH  = (int)((double)it.value() / maxVal * chartH);
                int x   = startX + idx * (barW * 2);
                int y   = mT + chartH - bH;
                QColor c = palette[idx % palette.size()];

                // bar shadow
                p.setBrush(QColor(0, 0, 0, 18)); p.setPen(Qt::NoPen);
                p.drawRoundedRect(x + 3, y + 3, barW, bH, 4, 4);

                // bar
                p.setBrush(c); p.setPen(Qt::NoPen);
                p.drawRoundedRect(x, y, barW, bH, 4, 4);

                // value on top
                p.setFont(QFont("Segoe UI", 9, QFont::Bold));
                p.setPen(QColor("#333"));
                p.drawText(QRect(x - 5, y - 22, barW + 10, 20),
                           Qt::AlignCenter, QString::number(it.value()));

                // zone label
                p.setFont(QFont("Segoe UI", 8));
                p.setPen(QColor("#555"));
                p.drawText(QRect(x - 5, mT + chartH + 6, barW + 10, 20),
                           Qt::AlignCenter,
                           QString("Zone %1").arg(it.key()));
            }

            // axes
            p.setPen(QPen(QColor("#ccc"), 1.5));
            p.drawLine(mL, mT, mL, mT + chartH);
            p.drawLine(mL, mT + chartH, mL + chartW, mT + chartH);
        }

        p.end();

        QLabel *lbl = ui->missionStatsRightContainer->findChild<QLabel*>("lblRight");
        if (!lbl) {
            lbl = new QLabel(ui->missionStatsRightContainer);
            lbl->setObjectName("lblRight");
        }
        lbl->setGeometry(0, 0, CW, CH);
        lbl->setPixmap(pix);
        lbl->show();
        lbl->raise();
    }
}
