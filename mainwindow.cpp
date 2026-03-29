// ============================================================
// mainwindow.cpp — Couche Vue (MODIFIE v3)
//
// Corrections v3 :
//   - btnChatbot est enfant de pageVehiculeList uniquement
//     → il n'apparait que sur la page liste des vehicules
//   - Plus de raise() dans clearAllPages()
// ============================================================

#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "vehicule.h"
#include "employepages.h"
#include "zonepages.h"
#include "gestionpoubellepages.h"
#include "emaildialog.h"

#include <QPushButton>
#include <QWidget>
#include <QHBoxLayout>
#include <QIcon>
#include <QDebug>
#include <QPropertyAnimation>
#include <QTimer>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QTextCursor>
#include <algorithm>
#include <cmath>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentPage(PAGE_MISSIONS)
    , editingVehiculeId(-1)
    , nextMissionId(1)
    , editingMissionId(-1)
    , chatWaitingForResponse(false)
{
    ui->setupUi(this);

    // ── Initialisation du Chatbot via Groq (gratuit, rapide, sans restriction) ──
    geminiApi = new GeminiApi(this);
    // Clé Groq gratuite : https://console.groq.com → API Keys → Create
    geminiApi->setApiKey("removedapikey");
    connect(geminiApi, &GeminiApi::responseReceived,
            this, &MainWindow::onChatResponseReceived);
    connect(geminiApi, &GeminiApi::errorOccurred,
            this, &MainWindow::onChatErrorOccurred);

    ui->comboGroupStatus->addItem("Tous les statuts");
    ui->comboGroupStatus->addItem("Planifiée");
    ui->comboGroupStatus->addItem("En cours");
    ui->comboGroupStatus->addItem("Terminée");
    ui->comboGroupStatus->addItem("Annulée");

    ui->tableWidget->setShowGrid(true);
    ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setFocusPolicy(Qt::NoFocus);
    ui->tableWidget->setSelectionMode(QAbstractItemView::NoSelection);

    originalLogoPixmap = QPixmap(":/images/logo.png");
    ui->logo->setPixmap(originalLogoPixmap);
    ui->logo->setScaledContents(true);

    ui->missions_icon->setPixmap(QPixmap(":/images/mission_logo.png").scaled(ui->missions_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->zone_icon->setPixmap(QPixmap(":/images/zone_icon.png").scaled(ui->zone_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->poubelle_icon->setPixmap(QPixmap(":/images/poubelle_icon.png").scaled(ui->poubelle_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->employe_icon->setPixmap(QPixmap(":/images/employe_icon.png").scaled(ui->employe_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->vehicule_icon->setPixmap(QPixmap(":/images/truck_icon.png").scaled(ui->vehicule_icon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    // Chatbot : icone ou emoji fallback
    QPixmap chatbotPixmap(":/images/chatbot.png");
    if (!chatbotPixmap.isNull()) {
        chatbotPixmap = chatbotPixmap.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->btnChatbot->setIcon(QIcon(chatbotPixmap));
        ui->btnChatbot->setIconSize(QSize(40, 40));
    } else {
        QFont font = ui->btnChatbot->font();
        font.setPointSize(24);
        ui->btnChatbot->setFont(font);
        ui->btnChatbot->setText("🤖");
    }

    ui->missions_icon->installEventFilter(this);
    ui->zone_icon->installEventFilter(this);
    ui->poubelle_icon->installEventFilter(this);
    ui->employe_icon->installEventFilter(this);
    ui->vehicule_icon->installEventFilter(this);

    ui->comboType->addItems({"Camion Benne", "Camion Compacteur", "Camionnette", "Tracteur", "Poids Lourd"});
    ui->comboEtat->addItems({"disponible", "en panne", "en maintenance"});
    ui->comboCarburant->addItems({"diesel", "essence", "hybride", "électrique"});
    ui->comboSortCriteria->addItems({"ID", "Type", "Carburant"});
    ui->comboStatsCritere->addItem("Par État", "etat");
    ui->comboStatsCritere->addItem("Par Carburant", "carburant");

    connect(ui->btnSaveVehicule, &QPushButton::clicked, this, &MainWindow::onSaveVehiculeForm);
    connect(ui->btnCancelForm,   &QPushButton::clicked, this, &MainWindow::onCancelForm);
    connect(ui->btnBackFromStats,&QPushButton::clicked, this, &MainWindow::showVehiculePage);

    connect(ui->btnSendChat, &QPushButton::clicked, this, &MainWindow::onChatSendClicked);
    connect(ui->lineEditChatInput, &QLineEdit::returnPressed, this, &MainWindow::onChatSendClicked);
    connect(ui->btnBackFromChatbot, &QPushButton::clicked, this, &MainWindow::showVehiculePage);

    connect(ui->btnEstimerFin,    &QPushButton::clicked, this, &MainWindow::on_btnEstimerFin_clicked);
    connect(ui->btnAddMission,    &QPushButton::clicked, this, &MainWindow::onAddMissionClicked);
    connect(ui->btnSaveMission,   &QPushButton::clicked, this, &MainWindow::onSaveMissionForm);
    connect(ui->btnCancelMission, &QPushButton::clicked, this, &MainWindow::onCancelMissionForm);
    connect(ui->btnCloseForm,     &QPushButton::clicked, this, &MainWindow::onCloseMissionForm);

    ui->checkSortByZone->setStyleSheet(
        "QCheckBox { color: black; }"
        "QCheckBox::indicator { width: 20px; height: 20px; }"
        "QCheckBox::indicator:unchecked { background: white; border: 2px solid green; }"
        "QCheckBox::indicator:checked { background: green; border: 2px solid green; }");

    loadVehicules();
    loadMissions();

    employePages = new EmployePages(this);
    employePages->setGeometry(230, 0, 1170, 850);
    employePages->setVisible(false);

    zonePages = new ZonePages(this);
    zonePages->setGeometry(230, 0, 1170, 850);
    zonePages->setVisible(false);

    poubellePages = new GestionPoubellePage(this);
    poubellePages->setGeometry(230, 0, 1170, 850);
    poubellePages->setVisible(false);

    zonePages->hide();
    showMissionsPage();
}

MainWindow::~MainWindow()
{
    delete employePages;
    delete zonePages;
    delete poubellePages;
    delete ui;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if      (obj == ui->missions_icon) { on_pushButton_8_clicked(); return true; }
        else if (obj == ui->zone_icon)     { on_pushButton_5_clicked(); return true; }
        else if (obj == ui->poubelle_icon) { on_pushButton_6_clicked(); return true; }
        else if (obj == ui->employe_icon)  { on_pushButton_7_clicked(); return true; }
        else if (obj == ui->vehicule_icon) { on_pushButton_9_clicked(); return true; }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::loadVehicules()
{
    vehicules = Vehicule::afficher();
    allVehicules = vehicules;
}

void MainWindow::loadMissions()
{
    missions.clear();
    missions.append(Mission(nextMissionId++, "2025-02-10", "07:30", "13:00", "Rue France", "1,4,6"));
    missions.append(Mission(nextMissionId++, "2025-02-11", "08:00", "16:30", "Avenue Habib Bourguiba", "2,5"));
    missions.append(Mission(nextMissionId++, "2025-02-12", "06:45", "14:15", "Lac 1", "3"));
}

// ============================================================
// PAGE MANAGEMENT
// ============================================================
void MainWindow::clearAllPages()
{
    ui->pageVehiculeList->setVisible(false);
    ui->pageAddVehicule->setVisible(false);
    ui->pageStats->setVisible(false);
    ui->pageChatbot->setVisible(false);
    ui->pageMissions->setVisible(false);
    ui->pageAddMission->setVisible(false);
    if (employePages) employePages->setVisible(false);
    ui->tableWidget->setRowCount(0);
    // PAS de raise() ici — btnChatbot est enfant de pageVehiculeList,
    // il se cache/affiche automatiquement avec sa page parente
}

void MainWindow::showMissionsPage()
{
    clearAllPages();
    currentPage = PAGE_MISSIONS;
    ui->pageMissions->setVisible(true);
    setupMissionsTableHeaders();
    refreshMissionsTable();

    ui->statsContainer->setVisible(false);
    QPropertyAnimation *anim = new QPropertyAnimation(ui->statsContainer, "geometry");
    anim->setDuration(700);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    QRect startRect = ui->statsContainer->geometry();
    startRect.setWidth(startRect.width() * 95 / 100);
    startRect.setHeight(startRect.height() * 95 / 100);
    anim->setStartValue(startRect);
    anim->setEndValue(ui->statsContainer->geometry());
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    ui->statsContainer->setVisible(true);
    drawMissionsChart();
}

void MainWindow::showZonesPage()    { clearAllPages(); currentPage = PAGE_ZONES; }
void MainWindow::showPoubellePage() { clearAllPages(); currentPage = PAGE_POUBELLE; if (poubellePages) poubellePages->setVisible(true); }
void MainWindow::showEmployePage()  { clearAllPages(); currentPage = PAGE_EMPLOYE;  if (employePages) employePages->setVisible(true); }

void MainWindow::showVehiculePage()
{
    clearAllPages();
    currentPage = PAGE_VEHICULE;
    loadVehicules();
    ui->pageVehiculeList->setVisible(true);
    ui->btnChatbot->raise();  // Afficher au-dessus du tableau
    // btnChatbot est enfant de pageVehiculeList → visible automatiquement

    disconnect(ui->pushButton_2,   nullptr, nullptr, nullptr);
    disconnect(ui->lineEditSearch, nullptr, nullptr, nullptr);
    disconnect(ui->btnApplySearch, nullptr, nullptr, nullptr);
    disconnect(ui->btnApplySort,   nullptr, nullptr, nullptr);
    disconnect(ui->btnStats,       nullptr, nullptr, nullptr);
    disconnect(ui->btnExportPDF,   nullptr, nullptr, nullptr);
    disconnect(ui->btnChatbot,     nullptr, nullptr, nullptr);

    connect(ui->pushButton_2,   &QPushButton::clicked,      this, &MainWindow::onAddVehiculeClicked);
    connect(ui->lineEditSearch, &QLineEdit::returnPressed,  this, &MainWindow::onApplySearch);
    connect(ui->btnApplySearch, &QPushButton::clicked,      this, &MainWindow::onApplySearch);
    connect(ui->btnApplySort,   &QPushButton::clicked,      this, &MainWindow::onApplySort);
    connect(ui->btnStats,       &QPushButton::clicked,      this, &MainWindow::onStatsClicked);
    connect(ui->btnExportPDF,   &QPushButton::clicked,      this, &MainWindow::onExportPDFClicked);
    connect(ui->btnChatbot,     &QPushButton::clicked,      this, &MainWindow::onChatbotClicked);

    setupVehiculeTableHeaders();
    refreshVehiculeTable();
}

void MainWindow::showAddVehiculePage()
{
    clearAllPages();
    currentPage = PAGE_ADD_VEHICULE;
    ui->pageAddVehicule->setVisible(true);

    ui->comboType->setCurrentIndex(0);
    ui->spinCapacite->setValue(0.0);
    ui->comboEtat->setCurrentIndex(0);
    ui->comboCarburant->setCurrentIndex(0);

    if (editingVehiculeId >= 0) {
        ui->lblFormTitle->setText("Modifier le véhicule");
        for (const auto& v : std::as_const(allVehicules)) {
            if (v.id() == editingVehiculeId) {
                ui->comboType->setCurrentText(v.type());
                ui->spinCapacite->setValue(static_cast<double>(v.capaciteMax()));
                ui->comboEtat->setCurrentText(v.etat());
                ui->comboCarburant->setCurrentText(v.carburant());
                break;
            }
        }
    } else {
        ui->lblFormTitle->setText("Ajouter un nouveau véhicule");
    }
}

void MainWindow::showStatsPage()
{
    clearAllPages();
    currentPage = PAGE_STATS;
    ui->pageStats->setVisible(true);
    disconnect(ui->comboStatsCritere, nullptr, nullptr, nullptr);
    connect(ui->comboStatsCritere, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { drawStatsChart(); });
    drawStatsChart();
}

void MainWindow::showChatbotPage()
{
    clearAllPages();
    currentPage = PAGE_CHATBOT;
    ui->pageChatbot->setVisible(true);
    ui->textChatDisplay->clear();
    ui->lineEditChatInput->clear();
    chatWaitingForResponse = false;

    // Message d'accueil du chatbot écologique
    ui->textChatDisplay->setHtml(
        "<div style='padding:8px;'>"
        "<p style='color:#8e944e; font-size:13pt; font-weight:bold;'>"
        "🤖 EcoBot — Assistant Écologique</p>"
        "<p style='color:#555; font-size:10pt;'>"
        "Bonjour ! Je suis <b>EcoBot</b>, votre expert en écologie et recyclage. ♻️🌍</p>"
        "<p style='color:#555; font-size:10pt;'>"
        "Posez-moi vos questions sur :</p>"
        "<p style='color:#666; font-size:9pt; margin-left:15px;'>"
        "🗑️ Les types de déchets et le tri sélectif<br>"
        "♻️ Les idées de recyclage et d'upcycling<br>"
        "🌱 Les conseils éco-responsables<br>"
        "🌍 L'impact environnemental et la sensibilisation</p>"
        "</div>"
    );

    // Réinitialiser l'historique Gemini pour une nouvelle session
    geminiApi->clearHistory();
}

void MainWindow::showAddMissionPage()
{
    clearAllPages();
    currentPage = PAGE_ADD_MISSION;
    ui->pageAddMission->setVisible(true);
    ui->calendarMission->setSelectedDate(QDate::currentDate());
    ui->timeEditDebut->setTime(QTime(8, 0));
    ui->timeEditFin->setTime(QTime(16, 0));
    ui->lineEditZone->clear();
    ui->lineEditEmployes->clear();
    if (editingMissionId >= 0) {
        ui->lblMissionFormTitle->setText("Modifier la mission");
        for (const auto& m : std::as_const(missions)) {
            if (m.id() == editingMissionId) {
                ui->calendarMission->setSelectedDate(QDate::fromString(m.date(), "yyyy-MM-dd"));
                ui->timeEditDebut->setTime(QTime::fromString(m.heureDebut(), "HH:mm"));
                ui->timeEditFin->setTime(QTime::fromString(m.heureFin(), "HH:mm"));
                ui->lineEditZone->setText(m.statutZone());
                ui->lineEditEmployes->setText(m.listeEmployes());
                break;
            }
        }
    } else {
        ui->lblMissionFormTitle->setText("Ajouter une nouvelle mission");
    }
}


// ============================================================
// MISSIONS
// ============================================================
void MainWindow::setupMissionsTableHeaders()
{
    ui->tableMissions->setColumnCount(7);
    ui->tableMissions->setHorizontalHeaderLabels({"ID","Date","Heure Début","Heure Fin","Zone","Statut","Employés"});
    ui->tableMissions->setColumnWidth(0,100); ui->tableMissions->setColumnWidth(1,150);
    ui->tableMissions->setColumnWidth(2,120); ui->tableMissions->setColumnWidth(3,120);
    ui->tableMissions->setColumnWidth(4,200); ui->tableMissions->setColumnWidth(5,180);
    ui->tableMissions->setColumnWidth(6,180);
    ui->tableMissions->setShowGrid(true);
    ui->tableMissions->verticalHeader()->setVisible(false);
    ui->tableMissions->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableMissions->setFocusPolicy(Qt::NoFocus);
    ui->tableMissions->setSelectionMode(QAbstractItemView::NoSelection);
}

void MainWindow::refreshMissionsTable()
{
    ui->tableMissions->setRowCount(0);
    int row = 0;
    for (const auto& m : missions) addMissionRowWithButtons(row++, m);
}

void MainWindow::addMissionRowWithButtons(int row, const Mission& mission)
{
    ui->tableMissions->insertRow(row);
    ui->tableMissions->setRowHeight(row, 60);
    ui->tableMissions->setItem(row, 0, new QTableWidgetItem(QString::number(mission.id())));
    ui->tableMissions->setItem(row, 1, new QTableWidgetItem(mission.date()));
    ui->tableMissions->setItem(row, 2, new QTableWidgetItem(mission.heureDebut()));
    ui->tableMissions->setItem(row, 3, new QTableWidgetItem(mission.heureFin()));
    ui->tableMissions->setItem(row, 4, new QTableWidgetItem(mission.statutZone()));
    ui->tableMissions->setItem(row, 5, new QTableWidgetItem("Planifiée"));
    ui->tableMissions->setItem(row, 6, new QTableWidgetItem(mission.listeEmployes()));

    QWidget *bw = new QWidget(); QHBoxLayout *layout = new QHBoxLayout(bw);
    layout->setContentsMargins(0,0,0,0); layout->setSpacing(10); layout->setAlignment(Qt::AlignCenter);
    QSize sz(35,35);
    QPushButton *btnUpd = new QPushButton();
    btnUpd->setIcon(QIcon(QPixmap(":/images/update.png").scaled(sz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnUpd->setIconSize(sz); btnUpd->setFixedSize(sz); btnUpd->setFlat(true);
    btnUpd->setProperty("missionId", mission.id());
    connect(btnUpd, &QPushButton::clicked, this, &MainWindow::onUpdateMissionClicked);
    QPushButton *btnDel = new QPushButton();
    btnDel->setIcon(QIcon(QPixmap(":/images/delete.png").scaled(sz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnDel->setIconSize(sz); btnDel->setFixedSize(sz); btnDel->setFlat(true);
    btnDel->setProperty("missionId", mission.id());
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::onDeleteMissionClicked);
    layout->addWidget(btnUpd); layout->addWidget(btnDel);
    ui->tableMissions->setCellWidget(row, 6, bw);
}

void MainWindow::onAddMissionClicked()
{
    editingMissionId = -1;
    ui->calendarMission->setSelectedDate(QDate::currentDate());
    ui->timeEditDebut->setTime(QTime(8,0)); ui->timeEditFin->setTime(QTime(9,0));
    ui->lineEditZone->clear(); ui->lineEditEmployes->clear();
    ui->lblMissionFormTitle->setText("Ajouter une Mission");
    ui->pageMissions->setVisible(false); ui->pageAddMission->setVisible(true);
}

void MainWindow::onUpdateMissionClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender()); if (!btn) return;
    editingMissionId = btn->property("missionId").toInt();
    for (const auto& m : missions) {
        if (m.id() == editingMissionId) {
            ui->calendarMission->setSelectedDate(QDate::fromString(m.date(), "yyyy-MM-dd"));
            ui->timeEditDebut->setTime(QTime::fromString(m.heureDebut(), "HH:mm"));
            ui->timeEditFin->setTime(QTime::fromString(m.heureFin(), "HH:mm"));
            ui->lineEditZone->setText(m.statutZone());
            ui->lineEditEmployes->setText(m.listeEmployes());
            break;
        }
    }
    ui->lblMissionFormTitle->setText("Modifier la Mission #" + QString::number(editingMissionId));
    ui->pageMissions->setVisible(false); ui->pageAddMission->setVisible(true);
}

void MainWindow::onDeleteMissionClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender()); if (!btn) return;
    int id = btn->property("missionId").toInt();
    if (QMessageBox::question(this, "Confirmation", QString("Supprimer la mission ID %1 ?").arg(id),
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        for (int i = 0; i < missions.size(); ++i)
            if (missions[i].id() == id) { missions.removeAt(i); break; }
        refreshMissionsTable();
        QMessageBox::information(this, "Succès", "Mission supprimée.");
    }
}

void MainWindow::onSaveMissionForm()
{
    QString date = ui->calendarMission->selectedDate().toString("yyyy-MM-dd");
    QString hdebut = ui->timeEditDebut->time().toString("HH:mm");
    QString hfin = ui->timeEditFin->time().toString("HH:mm");
    QString zone = ui->lineEditZone->text().trimmed();
    QString employes = ui->lineEditEmployes->text().trimmed();
    if (zone.isEmpty() || employes.isEmpty()) { QMessageBox::warning(this, "Erreur", "Veuillez remplir la zone et les employés."); return; }
    if (ui->timeEditDebut->time() >= ui->timeEditFin->time()) { QMessageBox::warning(this, "Erreur", "L'heure de fin doit être après l'heure de début."); return; }
    if (editingMissionId >= 0) {
        for (auto& m : missions) {
            if (m.id() == editingMissionId) { m.setDate(date); m.setHeureDebut(hdebut); m.setHeureFin(hfin); m.setStatutZone(zone); m.setListeEmployes(employes); break; }
        }
        QMessageBox::information(this, "Succès", "Mission modifiée avec succès.");
    } else {
        missions.append(Mission(nextMissionId++, date, hdebut, hfin, zone, employes));
        QMessageBox::information(this, "Succès", "Mission ajoutée avec succès.");
    }
    editingMissionId = -1;
    ui->pageAddMission->setVisible(false); ui->pageMissions->setVisible(true);
    refreshMissionsTable();
}

void MainWindow::onCancelMissionForm() { editingMissionId = -1; ui->pageAddMission->setVisible(false); ui->pageMissions->setVisible(true); }
void MainWindow::onCloseMissionForm()  { onCancelMissionForm(); }

void MainWindow::on_btnSearchMission_clicked()
{
    QString text = ui->lineSearchMission->text().trimmed().toLower();
    ui->tableMissions->setRowCount(0); int row = 0;
    for (const auto& m : missions)
        if (text.isEmpty() || m.date().toLower().contains(text) || m.statutZone().toLower().contains(text) || m.listeEmployes().toLower().contains(text))
            addMissionRowWithButtons(row++, m);
}

void MainWindow::on_btnApplySortGroup_clicked()
{
    QList<Mission> filtered = missions;
    QString sel = ui->comboGroupStatus->currentText();
    if (sel != "Tous les statuts") { filtered.clear(); for (const auto& m : missions) if ("Planifiée" == sel) filtered.append(m); }
    if (ui->checkSortByZone->isChecked()) std::sort(filtered.begin(), filtered.end(), [](const Mission& a, const Mission& b){ return a.id() < b.id(); });
    ui->tableMissions->setRowCount(0); int row = 0;
    for (const auto& m : filtered) addMissionRowWithButtons(row++, m);
}

void MainWindow::on_btnEstimerFin_clicked()
{
    QTime debut = ui->timeEditDebut->time();
    if (!debut.isValid()) { QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une heure de début."); return; }
    QTime fin = debut.addSecs(3600);
    QMessageBox *wait = new QMessageBox(this);
    wait->setIcon(QMessageBox::Information); wait->setWindowTitle("Estimation");
    wait->setText("Estimation en cours..."); wait->setStandardButtons(QMessageBox::NoButton);
    wait->setAttribute(Qt::WA_DeleteOnClose); wait->setModal(false); wait->show();
    QTimer::singleShot(1500, this, [=]() mutable {
        ui->timeEditFin->setTime(fin); wait->close();
        QMessageBox::information(this, "Estimation terminée", "Heure de fin estimée : " + fin.toString("HH:mm"));
    });
}

void MainWindow::drawMissionsChart()
{
    int total = missions.size(), today = 0, planned = 0, ongoing = 0, completed = 0;
    QDate todayDate = QDate::currentDate();
    for (const auto& m : missions) {
        if (QDate::fromString(m.date(), "yyyy-MM-dd") == todayDate) today++;
        if (m.statutZone().contains("Planifiée")) planned++; else if (m.statutZone().contains("En cours")) ongoing++; else completed++;
    }
    QPixmap pix(1010, 220); pix.fill(Qt::transparent);
    QPainter p(&pix); p.setRenderHint(QPainter::Antialiasing);
    QLinearGradient bg(0,0,0,220); bg.setColorAt(0, QColor(40,40,70)); bg.setColorAt(1, QColor(20,20,40));
    p.fillRect(pix.rect(), bg);
    int bw=180, sp=40, maxH=160, baseY=180;
    struct Bar { QString lbl; int val; QColor col; };
    QVector<Bar> bars = {{"Total",total,QColor(100,180,255)},{"Today",today,QColor(100,255,200)},
        {"Planned",planned,QColor(255,180,100)},{"Ongoing",ongoing,QColor(255,120,120)},{"Completed",completed,QColor(120,255,120)}};
    int x = 50;
    for (const auto& b : bars) {
        int h = (b.val*maxH)/qMax(1,total);
        QLinearGradient g(x,baseY-h,x,baseY); g.setColorAt(0,b.col.lighter(120)); g.setColorAt(1,b.col);
        p.setBrush(g); p.setPen(Qt::NoPen); p.drawRoundedRect(x,baseY-h,bw,h,12,12);
        p.setPen(QColor(220,220,255)); p.setFont(QFont("Arial",12,QFont::Bold));
        p.drawText(QRect(x,baseY-h-30,bw,30),Qt::AlignCenter,QString::number(b.val));
        p.drawText(QRect(x,baseY+10,bw,30),Qt::AlignCenter,b.lbl);
        x += bw+sp;
    }
    ui->lblMissionsChart->setPixmap(pix);
}


// ============================================================
// VEHICULE — Affichage
// ============================================================
void MainWindow::setupVehiculeTableHeaders()
{
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels({"ID","Type","Capacité (m³)","État","Carburant","Opérations"});
    ui->tableWidget->setColumnWidth(0,80); ui->tableWidget->setColumnWidth(1,200);
    ui->tableWidget->setColumnWidth(2,150); ui->tableWidget->setColumnWidth(3,150);
    ui->tableWidget->setColumnWidth(4,120); ui->tableWidget->setColumnWidth(5,250);
}

void MainWindow::refreshVehiculeTable()
{
    ui->tableWidget->setRowCount(0);
    for (int i = 0; i < vehicules.size(); ++i)
        addVehiculeRowWithButtons(ui->tableWidget->rowCount(), vehicules[i]);
}

void MainWindow::addVehiculeRowWithButtons(int row, const Vehicule& vehicule)
{
    ui->tableWidget->insertRow(row); ui->tableWidget->setRowHeight(row, 60);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(vehicule.id())));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(vehicule.type()));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(vehicule.capaciteMax(), 'f', 1)));
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(vehicule.etat()));
    ui->tableWidget->setItem(row, 4, new QTableWidgetItem(vehicule.carburant()));

    QWidget *bw = new QWidget(); QHBoxLayout *layout = new QHBoxLayout(bw);
    layout->setContentsMargins(0,0,0,0); layout->setSpacing(8); layout->setAlignment(Qt::AlignCenter);
    QSize sz(35,35);

    QPushButton *btnUpd = new QPushButton();
    btnUpd->setIcon(QIcon(QPixmap(":/images/update.png").scaled(sz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnUpd->setIconSize(sz); btnUpd->setFixedSize(sz); btnUpd->setFlat(true);
    btnUpd->setProperty("vehiculeId", vehicule.id());
    connect(btnUpd, &QPushButton::clicked, this, &MainWindow::onUpdateVehiculeClicked);

    QPushButton *btnDel = new QPushButton();
    btnDel->setIcon(QIcon(QPixmap(":/images/delete.png").scaled(sz, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnDel->setIconSize(sz); btnDel->setFixedSize(sz); btnDel->setFlat(true);
    btnDel->setProperty("vehiculeId", vehicule.id());
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::onDeleteVehiculeClicked);

    QPushButton *btnEmail = new QPushButton("📧");
    btnEmail->setFixedSize(35,35);
    btnEmail->setStyleSheet("QPushButton { background-color:#8e944e; color:white; border-radius:8px; font-size:14pt; } QPushButton:hover { background-color:#6d7339; }");
    btnEmail->setProperty("vehiculeId", vehicule.id());
    connect(btnEmail, &QPushButton::clicked, this, &MainWindow::onSendEmailClicked);

    layout->addWidget(btnUpd); layout->addWidget(btnDel); layout->addWidget(btnEmail);
    ui->tableWidget->setCellWidget(row, 5, bw);
}


// ============================================================
// VEHICULE — Actions CRUD
// ============================================================
void MainWindow::onAddVehiculeClicked()    { editingVehiculeId = -1; showAddVehiculePage(); }
void MainWindow::onUpdateVehiculeClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender()); if (!btn) return;
    editingVehiculeId = btn->property("vehiculeId").toInt();
    showAddVehiculePage();
}

void MainWindow::onDeleteVehiculeClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender()); if (!btn) return;
    int vehiculeId = btn->property("vehiculeId").toInt();
    if (QMessageBox::question(this, "Confirmation", QString("Supprimer le véhicule ID %1 ?").arg(vehiculeId),
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        Vehicule v; v.setId(vehiculeId);
        if (v.supprimer()) { QMessageBox::information(this, "Succès", "Véhicule supprimé !"); loadVehicules(); refreshVehiculeTable(); }
        else QMessageBox::critical(this, "Erreur", "La suppression a échoué.");
    }
}

void MainWindow::onSendEmailClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int vehiculeId = btn->property("vehiculeId").toInt();

    // Chercher le vehicule dans la liste chargee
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
        QMessageBox::warning(this, "Erreur", "Vehicule introuvable.");
        return;
    }

    // Ouvrir le dialog d'envoi d'email
    EmailDialog dialog(vehiculeId, type, capacite, etat, carburant, this);
    dialog.exec();
}
void MainWindow::onStatsClicked()     { showStatsPage(); }
void MainWindow::onExportPDFClicked() { exportVehiculesToPDF(); }
void MainWindow::onChatbotClicked()   { showChatbotPage(); }

void MainWindow::onSaveVehiculeForm()
{
    QString type = ui->comboType->currentText();
    float capacite = static_cast<float>(ui->spinCapacite->value());
    QString etat = ui->comboEtat->currentText();
    QString carburant = ui->comboCarburant->currentText();
    if (capacite <= 0) { QMessageBox::warning(this, "Erreur", "La capacité doit être supérieure à 0 !"); return; }
    if (editingVehiculeId >= 0) {
        Vehicule v(editingVehiculeId, type, capacite, etat, carburant);
        if (v.modifier()) QMessageBox::information(this, "Succès", "Véhicule modifié !");
        else { QMessageBox::critical(this, "Erreur", "La modification a échoué."); return; }
    } else {
        Vehicule v(0, type, capacite, etat, carburant);
        if (v.ajouter()) QMessageBox::information(this, "Succès", "Véhicule ajouté !");
        else { QMessageBox::critical(this, "Erreur", "L'ajout a échoué."); return; }
    }
    editingVehiculeId = -1; showVehiculePage();
}

void MainWindow::onCancelForm() { editingVehiculeId = -1; showVehiculePage(); }

void MainWindow::onApplySearch()
{
    QString texte = ui->lineEditSearch->text().trimmed();
    if (texte.isEmpty()) vehicules = allVehicules;
    else {
        vehicules = Vehicule::rechercher(texte);
        if (vehicules.isEmpty()) { QMessageBox::information(this, "Recherche", "Aucun véhicule trouvé."); vehicules = allVehicules; }
    }
    refreshVehiculeTable();
}

void MainWindow::onApplySort()
{
    vehicules = Vehicule::trier(ui->comboSortCriteria->currentText());
    refreshVehiculeTable();
}

void MainWindow::showVehiculeStats()
{
    QMap<QString, int> stats = Vehicule::statistiques("etat");
    QMessageBox::information(this, "Statistiques",
        QString("Total: %1\nDisponibles: %2\nEn panne: %3\nMaintenance: %4")
            .arg(stats["total"]).arg(stats["disponible"]).arg(stats["en panne"]).arg(stats["en maintenance"]));
}


// ============================================================
// STATISTIQUES — Pie chart centre, charte graphique
// ============================================================
void MainWindow::drawStatsChart()
{
    QString critere = ui->comboStatsCritere->currentData().toString();
    if (critere.isEmpty()) critere = "etat";
    QMap<QString, int> stats = Vehicule::statistiques(critere);
    int total = stats.value("total", 0);

    const int W = 1100, H = 600;
    const int PIE_D = 300;
    const int PIE_X = (W / 2) - PIE_D - 40;
    const int PIE_Y = (H - PIE_D) / 2 - 10;
    const int CX = PIE_X + PIE_D / 2;
    const int CY = PIE_Y + PIE_D / 2;
    const int HOLE_R = PIE_D / 5;

    QPixmap pixmap(W, H);
    pixmap.fill(QColor("#fcf7f3"));
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);

    p.setPen(QPen(QColor("#8e944e"), 2)); p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(pixmap.rect().adjusted(1,1,-1,-1), 12, 12);

    p.setFont(QFont("Segoe UI", 16, QFont::Bold)); p.setPen(QColor("#8e944e"));
    QString titre = (critere == "carburant") ? "Répartition par Carburant" : "Répartition par État";
    p.drawText(QRect(0, 15, W, 40), Qt::AlignHCenter, titre);
    p.setPen(QPen(QColor("#8e944e"), 2)); p.drawLine(W/2-150, 55, W/2+150, 55);

    if (total == 0) {
        p.setPen(QColor("#999")); p.setFont(QFont("Segoe UI", 12));
        p.drawText(QRect(0,0,W,H), Qt::AlignCenter, "Aucune donnée disponible");
        ui->lblStatsChart->setPixmap(pixmap); return;
    }

    QMap<QString, QColor> palette;
    if (critere == "etat") {
        palette["disponible"] = QColor("#8e944e"); palette["en panne"] = QColor("#c0392b"); palette["en maintenance"] = QColor("#d4a843");
    } else {
        QList<QColor> cy = {QColor("#8e944e"),QColor("#6d7339"),QColor("#d4a843"),QColor("#5a8f5a"),QColor("#a3b86c"),QColor("#c9d99e"),QColor("#4a7c59"),QColor("#b8c76f"),QColor("#e8ebb0")};
        int ci = 0;
        for (auto it = stats.constBegin(); it != stats.constEnd(); ++it)
            if (it.key() != "total") palette[it.key()] = cy[ci++ % cy.size()];
    }

    QList<QPair<QString, int>> segments;
    for (auto it = stats.constBegin(); it != stats.constEnd(); ++it)
        if (it.key() != "total" && it.value() > 0) segments.append({it.key(), it.value()});

    QRect pieRect(PIE_X, PIE_Y, PIE_D, PIE_D);
    p.setPen(Qt::NoPen); p.setBrush(QColor(0,0,0,25)); p.drawEllipse(pieRect.adjusted(5,7,5,7));

    int startAngle = 90 * 16;
    for (const auto& seg : segments) {
        int spanAngle = qRound((double)seg.second / total * 360.0 * 16);
        p.setBrush(palette.value(seg.first, QColor("#999"))); p.setPen(QPen(QColor("#fcf7f3"), 2));
        p.drawPie(pieRect, startAngle, spanAngle); startAngle += spanAngle;
    }

    startAngle = 90 * 16;
    for (const auto& seg : segments) {
        int spanAngle = qRound((double)seg.second / total * 360.0 * 16);
        double pct = (double)seg.second / total * 100.0;
        if (pct >= 5.0) {
            double midRad = qDegreesToRadians((startAngle + spanAngle / 2.0) / 16.0);
            double r = PIE_D / 2.0 * 0.65;
            int lx = CX + (int)(r * qCos(-midRad)), ly = CY + (int)(r * qSin(-midRad));
            p.setFont(QFont("Segoe UI", 10, QFont::Bold)); p.setPen(Qt::white);
            p.drawText(QRect(lx-25,ly-10,50,20), Qt::AlignCenter, QString::number(pct,'f',0)+"%");
        }
        startAngle += spanAngle;
    }

    p.setBrush(QColor("#fcf7f3")); p.setPen(Qt::NoPen); p.drawEllipse(QPoint(CX,CY), HOLE_R, HOLE_R);
    p.setPen(QPen(QColor("#8e944e"), 2)); p.setBrush(Qt::NoBrush); p.drawEllipse(QPoint(CX,CY), HOLE_R, HOLE_R);
    p.setFont(QFont("Segoe UI", 18, QFont::Bold)); p.setPen(QColor("#8e944e"));
    p.drawText(QRect(CX-HOLE_R,CY-16,HOLE_R*2,22), Qt::AlignCenter, QString::number(total));
    p.setFont(QFont("Segoe UI", 8)); p.setPen(QColor("#888"));
    p.drawText(QRect(CX-HOLE_R,CY+6,HOLE_R*2,14), Qt::AlignCenter, "véhicules");

    const int LGD_X = PIE_X + PIE_D + 70, BOX_SZ = 18, LINE_H = 55;
    int lgdTotalH = segments.size() * LINE_H;
    int ly = PIE_Y + (PIE_D - lgdTotalH) / 2;
    for (const auto& seg : segments) {
        QColor col = palette.value(seg.first, QColor("#999"));
        double pct = (double)seg.second / total * 100.0;
        QPainterPath box; box.addRoundedRect(LGD_X, ly+2, BOX_SZ, BOX_SZ, 4, 4); p.fillPath(box, col);
        QString nom = seg.first; if (nom.length() > 16) nom = nom.left(15) + ".";
        p.setFont(QFont("Segoe UI", 11, QFont::Bold)); p.setPen(QColor("#333"));
        p.drawText(QRect(LGD_X+BOX_SZ+12, ly, 250, 22), Qt::AlignVCenter|Qt::AlignLeft, nom);
        int barW=220, barH=6, barY=ly+25, fillW=qRound(barW*pct/100.0);
        p.setBrush(QColor("#e0e0d0")); p.setPen(Qt::NoPen); p.drawRoundedRect(LGD_X+BOX_SZ+12, barY, barW, barH, 3, 3);
        if (fillW > 0) { p.setBrush(col); p.drawRoundedRect(LGD_X+BOX_SZ+12, barY, fillW, barH, 3, 3); }
        p.setFont(QFont("Segoe UI", 9)); p.setPen(QColor("#777"));
        p.drawText(QRect(LGD_X+BOX_SZ+12, barY+9, 250, 16), Qt::AlignLeft, QString("%1 véhicule(s) — %2%").arg(seg.second).arg(QString::number(pct,'f',1)));
        p.setPen(QPen(QColor("#ddd"), 1)); p.drawLine(LGD_X, ly+LINE_H-3, LGD_X+280, ly+LINE_H-3);
        ly += LINE_H;
    }
    p.setFont(QFont("Segoe UI", 9)); p.setPen(QColor("#8e944e"));
    p.drawText(QRect(0, H-30, W, 24), Qt::AlignCenter,
        QString("Total : %1 véhicule(s)   |   Critère : %2").arg(total).arg((critere=="carburant")?"Carburant":"État"));
    ui->lblStatsChart->setPixmap(pixmap);
}


// ============================================================
// EXPORT
// ============================================================
void MainWindow::exportVehiculesToPDF()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter les véhicules", "vehicules.html", "Fichiers HTML (*.html)");
    if (fileName.isEmpty()) return;
    if (Vehicule::exporterPDF(fileName)) QMessageBox::information(this, "Export réussi", "Fichier exporté !");
    else QMessageBox::critical(this, "Erreur", "Impossible de créer le fichier.");
}


// ============================================================
// CHATBOT — Gemini AI (Expert Écologie)
// ============================================================
void MainWindow::appendChatMessage(const QString &sender, const QString &message, const QString &color)
{
    QString htmlMsg = QString(
        "<p style='margin:8px 0;'>"
        "<span style='font-weight:bold; color:%1; font-size:10pt;'>%2</span><br>"
        "<span style='color:#333; font-size:10pt;'>%3</span>"
        "</p>"
    ).arg(color, sender, message.toHtmlEscaped().replace("\n", "<br>"));

    // Append au contenu existant
    QString currentHtml = ui->textChatDisplay->toHtml();
    ui->textChatDisplay->setHtml(currentHtml + htmlMsg);

    // Scroll vers le bas
    QTextCursor cursor = ui->textChatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textChatDisplay->setTextCursor(cursor);
    ui->textChatDisplay->ensureCursorVisible();
}

void MainWindow::onChatSendClicked()
{
    QString userInput = ui->lineEditChatInput->text().trimmed();
    if (userInput.isEmpty() || chatWaitingForResponse) return;

    // Afficher le message utilisateur
    appendChatMessage("👤 Vous", userInput, "#2C3E50");

    // Afficher indicateur de chargement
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

    // Scroll vers le bas
    QTextCursor cursor = ui->textChatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textChatDisplay->setTextCursor(cursor);

    // Envoyer à Gemini
    geminiApi->sendMessage(userInput);
}

void MainWindow::onChatResponseReceived(const QString &response)
{
    chatWaitingForResponse = false;
    ui->btnSendChat->setEnabled(true);
    ui->lineEditChatInput->setEnabled(true);
    ui->lineEditChatInput->setFocus();

    // Retirer le message "en train de réfléchir"
    QString html = ui->textChatDisplay->toHtml();
    // Supprimer la ligne de chargement en cherchant le texte
    html.replace(QRegularExpression(
        "<p[^>]*>\\s*<b>🤖 EcoBot</b> est en train de réfléchir\\.\\.\\. ⏳\\s*</p>",
        QRegularExpression::DotMatchesEverythingOption), "");
    ui->textChatDisplay->setHtml(html);

    // Afficher la réponse de Gemini
    appendChatMessage("🤖 EcoBot", response, "#8e944e");
}

void MainWindow::onChatErrorOccurred(const QString &error)
{
    chatWaitingForResponse = false;
    ui->btnSendChat->setEnabled(true);
    ui->lineEditChatInput->setEnabled(true);
    ui->lineEditChatInput->setFocus();

    // Retirer le message de chargement
    QString html = ui->textChatDisplay->toHtml();
    html.replace(QRegularExpression(
        "<p[^>]*>\\s*<b>🤖 EcoBot</b> est en train de réfléchir\\.\\.\\. ⏳\\s*</p>",
        QRegularExpression::DotMatchesEverythingOption), "");
    ui->textChatDisplay->setHtml(html);

    // Afficher l'erreur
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


// ============================================================
// SIDEBAR / NAVIGATION
// ============================================================
void MainWindow::on_pushButton_clicked()
{
    static bool collapsed = false;
    if (!collapsed) {
        ui->pushButton->setText(">"); ui->pushButton_5->setVisible(false); ui->pushButton_6->setVisible(false);
        ui->pushButton_7->setVisible(false); ui->pushButton_8->setVisible(false); ui->pushButton_9->setVisible(false);
    } else {
        ui->pushButton->setText("<"); ui->pushButton_5->setVisible(true); ui->pushButton_6->setVisible(true);
        ui->pushButton_7->setVisible(true); ui->pushButton_8->setVisible(true); ui->pushButton_9->setVisible(true);
    }
    collapsed = !collapsed;
}

void MainWindow::on_pushButton_5_clicked() { clearAllPages(); if (employePages) employePages->hide(); if (poubellePages) poubellePages->hide(); if (zonePages) { zonePages->show(); zonePages->raise(); } currentPage = PAGE_ZONES; }
void MainWindow::on_pushButton_6_clicked() { if (zonePages) zonePages->hide(); if (employePages) employePages->hide(); clearAllPages(); showPoubellePage(); }
void MainWindow::on_pushButton_7_clicked() { if (zonePages) zonePages->hide(); if (poubellePages) poubellePages->hide(); clearAllPages(); if (employePages) { employePages->show(); employePages->raise(); } currentPage = PAGE_EMPLOYE; }
void MainWindow::on_pushButton_8_clicked() { if (zonePages) zonePages->hide(); if (employePages) employePages->hide(); if (poubellePages) poubellePages->hide(); clearAllPages(); showMissionsPage(); }
void MainWindow::on_pushButton_9_clicked() { if (zonePages) zonePages->hide(); if (employePages) employePages->hide(); if (poubellePages) poubellePages->hide(); clearAllPages(); showVehiculePage(); }
