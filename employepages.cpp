/*=============================================================
 * employepages.cpp
 *
 * Full CRUD + validation + search/sort/filter + stats + export
 * Oracle DB : LOUAY.EMPLOYE (QODBC connection opened in main.cpp)
 *
 * Table columns used:
 *   ID_EMPLOYE, NOM, PRENOM, MOT_DE_PASSE, TELEPHONE,
 *   SALAIRE, ETAT, ROLE, ID_MISSION
 *=============================================================*/
#include "employepages.h"
#include "ui_employepages.h"
#include "mainwindow.h"   // ImageButtonHoverFilter

#include <QHeaderView>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QSizePolicy>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QRegularExpression>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QPrinter>
#include <QPainter>
#include <QPageSize>
#include <QPageLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <algorithm>

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

#include <QChartView>
#include <QPieSeries>
#include <QPieSlice>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>

// ═════════════════════════════════════════════════════════════
//  HELPERS (file-scope)
// ═════════════════════════════════════════════════════════════
static void styleActive(QPushButton *btn)
{
    btn->setStyleSheet(
        "QPushButton { background-color:#8e944e; color:white; border:none; "
        "border-radius:8px; padding:12px 20px; font-size:11pt; font-weight:bold; }"
        "QPushButton:hover { background-color:#6d7339; }");
}
static void styleInactive(QPushButton *btn)
{
    btn->setStyleSheet(
        "QPushButton { background-color:white; color:#8e944e; border:2px solid #E0E0E0; "
        "border-radius:8px; padding:12px 20px; font-size:11pt; font-weight:bold; }"
        "QPushButton:hover { background-color:#F5F5F5; border-color:#8e944e; }");
}
static void markFieldError(QLineEdit *w)
{
    w->setStyleSheet("border:2px solid #e74c3c; border-radius:6px; padding:6px 10px; "
                     "background-color:#fff0f0; color:#2C3E50;");
}
static void markFieldOk(QLineEdit *w)
{
    w->setStyleSheet("border:2px solid #2ecc71; border-radius:6px; padding:6px 10px; "
                     "background-color:white; color:#2C3E50;");
}
static void resetField(QLineEdit *w)
{
    w->setStyleSheet("border:2px solid #E0E0E0; border-radius:6px; padding:6px 10px; "
                     "background-color:white; color:#2C3E50;");
}

// ═════════════════════════════════════════════════════════════
//  CONSTRUCTOR
// ═════════════════════════════════════════════════════════════
EmployePages::EmployePages(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EmployePages)
{
    ui->setupUi(this);

    // ── Global stylesheet ────────────────────────────────────
    // ── Stylesheet scoped strictly to EmployePages children ──────────────────
    // QMessageBox is a top-level window (not a child of EmployePages), so
    // these rules do NOT affect it — fixes invisible text in popups.
    setStyleSheet(
        "QWidget#EmployePages { background-color:#F0F3F5; }"

        // Nav buttons styled individually via styleActive/styleInactive helpers

        "EmployePages QPushButton#btnFilter,"
        "EmployePages QPushButton#btnGeneratePdf {"
        "  background-color:#8e944e; color:white; border:none;"
        "  border-radius:8px; padding:8px 16px; font-size:9pt; font-weight:bold; }"

        "EmployePages QPushButton#btnConfirmAdd,"
        "EmployePages QPushButton#btnConfirmUpdate {"
        "  background-color:#8e944e; color:white; border:none;"
        "  border-radius:8px; padding:8px 20px; font-size:10pt; font-weight:bold; }"

        "EmployePages QPushButton#btnUploadImage {"
        "  background-color:#05668D; color:white; border:none;"
        "  border-radius:8px; padding:8px 12px; font-size:9pt; font-weight:bold; }"

        "EmployePages QLineEdit,"
        "EmployePages QComboBox {"
        "  border:2px solid #E0E0E0; border-radius:6px; padding:6px 10px;"
        "  background-color:white; color:#2C3E50; font-size:10pt; }"

        "EmployePages QComboBox QAbstractItemView {"
        "  background-color:white; color:#2C3E50;"
        "  selection-background-color:rgba(142,148,78,0.25);"
        "  selection-color:#2C3E50; outline:none; }"

        "EmployePages QTextEdit#inputProgress {"
        "  border:2px solid #E0E0E0; border-radius:6px; padding:6px;"
        "  background-color:white; font-size:9pt; }"

        // Labels ONLY inside EmployePages — does NOT bleed into QMessageBox
        "EmployePages QLabel { color:#2C3E50; font-size:9pt; font-weight:600; }"
        "EmployePages QLabel#formTitle { color:#8e944e; font-size:16pt; font-weight:800; margin-bottom:8px; }"

        "EmployePages QTableWidget {"
        "  background-color:white; alternate-background-color:#F7F8FA;"
        "  border:2px solid #E0E0E0; border-radius:10px;"
        "  gridline-color:#E0E0E0; font-size:10pt; color:#2C3E50; }"
        "EmployePages QTableWidget::viewport { background-color:white; }"
        "EmployePages QTableWidget::item { padding:10px; border-bottom:1px solid #F0F0F0; }"
        "EmployePages QTableWidget::item:selected { background-color:rgba(142,148,78,0.22); color:#2C3E50; }"
        "EmployePages QHeaderView::section {"
        "  background-color:#8e944e; color:white; padding:12px;"
        "  border:none; font-weight:bold; font-size:10pt; }"

        "QWidget#statsLeftContainer, QWidget#statsRightContainer {"
        "  background-color:white; border:2px solid #E0E0E0; border-radius:15px; }"
        );

    // ── Rebuild pageForm layout entirely in code ────────────────
    // This replaces the .ui grid with a clean, compact 2-column layout
    {
        // 1. Strip the existing layout off pageForm
        if (ui->pageForm->layout()) {
            QLayoutItem *child;
            while ((child = ui->pageForm->layout()->takeAt(0)) != nullptr) {
                if (child->widget()) child->widget()->setParent(nullptr);
                delete child;
            }
            delete ui->pageForm->layout();
        }

        // 2. Outer VBox – slim margins so form starts high
        QVBoxLayout *outerV = new QVBoxLayout(ui->pageForm);
        outerV->setContentsMargins(40, 12, 40, 12);
        outerV->setSpacing(12);

        // 3. Title
        ui->formTitle->setParent(ui->pageForm);
        ui->formTitle->setAlignment(Qt::AlignCenter);
        outerV->addWidget(ui->formTitle);

        // 4. White card
        QWidget *card = new QWidget();
        card->setObjectName("formCard");
        card->setStyleSheet(
            "QWidget#formCard {"
            "  background:white;"
            "  border:2px solid #8e944e;"
            "  border-radius:14px;"
            "}"
            );
        outerV->addWidget(card);

        // 5. Grid inside card: label | field | label | field
        QGridLayout *g = new QGridLayout(card);
        g->setContentsMargins(36, 28, 36, 28);
        g->setHorizontalSpacing(24);
        g->setVerticalSpacing(10);
        g->setColumnStretch(1, 1);
        g->setColumnStretch(3, 1);

        // Helper: add a styled label to the grid
        auto lbl = [&](int row, int col, const QString &txt) {
            QLabel *l = new QLabel(txt, card);
            l->setStyleSheet(
                "color:#5a6032;"          // dark olive — visible on white card
                "font-size:9pt;"
                "font-weight:700;"
                "background:transparent;"
                "border:none;"
                );
            l->setMinimumHeight(22);
            g->addWidget(l, row, col);
        };
        // Helper: place an existing UI widget into the card grid
        auto place = [&](int row, int col, QWidget *w, int colSpan = 1) {
            w->setParent(card);
            w->setMinimumHeight(40);
            w->setMaximumHeight(40);
            w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            g->addWidget(w, row, col, 1, colSpan);
        };

        // ── Row 0-1 : Nom | Rôle ──────────────────────────
        lbl(0, 0, "👤  Nom de famille *");
        lbl(0, 2, "💼  Rôle / Poste *");
        place(1, 0, ui->inputCin);
        place(1, 2, ui->inputType);

        // ── Row 2-3 : Prénom | État ───────────────────────
        lbl(2, 0, "👤  Prénom *");
        lbl(2, 2, "🟢  État de l'employé *");
        place(3, 0, ui->inputFirstName);
        place(3, 2, ui->inputGender);

        // ── Row 4-5 : Mot de passe | Salaire ──────────────
        lbl(4, 0, "🔒  Mot de passe *  (min. 6 caractères)");
        lbl(4, 2, "💰  Salaire mensuel (TND) *");
        place(5, 0, ui->inputLastName);
        place(5, 2, ui->inputAge);

        // ── Row 6-7 : Téléphone | ID Mission ──────────────
        lbl(6, 0, "📞  Téléphone");
        lbl(6, 2, "🎯  ID Mission  (laisser vide si aucune)");
        place(7, 0, ui->inputPhone);
        place(7, 2, ui->inputEnrollment);

        // ── Row 8-9 : Email (full width) ──────────────────
        lbl(8, 0, "📧  Email");
        place(9, 0, ui->inputEmail, 4);

        // Placeholders
        ui->inputCin->setPlaceholderText("Entrez le nom de famille");
        ui->inputFirstName->setPlaceholderText("Entrez le prénom");
        ui->inputLastName->setPlaceholderText("Entrez le mot de passe (min. 6 caractères)");
        ui->inputAge->setPlaceholderText("Entrez le salaire mensuel en TND");
        ui->inputPhone->setPlaceholderText("Entrez le numéro de téléphone");
        ui->inputEnrollment->setPlaceholderText("Entrez l'ID mission (laisser vide si aucune)");
        ui->inputEmail->setPlaceholderText("Entrez l'adresse email");

        // Hide all original UI labels (we created our own above)
        for (QLabel *l : ui->pageForm->findChildren<QLabel*>()) {
            if (l != ui->formTitle) l->hide();
        }
        ui->btnUploadImage->hide();
        ui->inputProgress->hide();

        // 6. Buttons row below the card
        QHBoxLayout *btnRow = new QHBoxLayout();
        btnRow->setSpacing(16);
        btnRow->addStretch();

        ui->btnConfirmUpdate->setParent(ui->pageForm);
        ui->btnConfirmAdd->setParent(ui->pageForm);

        QString btnStyle =
            "QPushButton { background:#8e944e; color:white; border:none;"
            "  border-radius:8px; padding:10px 36px; font-size:10pt; font-weight:bold; }"
            "QPushButton:hover { background:#6d7339; }";
        ui->btnConfirmAdd->setStyleSheet(btnStyle);
        ui->btnConfirmUpdate->setStyleSheet(btnStyle);

        btnRow->addWidget(ui->btnConfirmUpdate);
        btnRow->addWidget(ui->btnConfirmAdd);
        btnRow->addStretch();
        outerV->addLayout(btnRow);
        outerV->addStretch();
    }

    // ── Widget tooltips / sizes ───────────────────────────────
    if (ui->searchBox) {
        ui->searchBox->setClearButtonEnabled(true);
        ui->searchBox->setToolTip("Recherche par nom, prénom ou ID");
    }
    if (ui->btnGeneratePdf) ui->btnGeneratePdf->setToolTip("Exporter en PDF / CSV");
    if (ui->btnFilter)      ui->btnFilter->setToolTip("Filtres avancés");
    if (ui->btnUploadImage) {
        ui->btnUploadImage->setToolTip("Non utilisé dans ce module");
        ui->btnUploadImage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        ui->btnUploadImage->setFixedHeight(36);
    }
    if (ui->inputProgress) {
        ui->inputProgress->setToolTip("Note / mot de passe de l'employé");
        ui->inputProgress->setMinimumHeight(70);
        ui->inputProgress->setMaximumHeight(70);
    }

    // ── Sort combo (Nom, Prénom, ID, Etat) ───────────────────
    ui->sortCombo->clear();
    ui->sortCombo->addItems({"Nom", "Prénom", "ID", "État"});

    // ── Role & Gender combos – reuse UI widgets ───────────────
    // inputType  → ROLE
    ui->inputType->clear();
    ui->inputType->addItems({"Manager", "Technicien", "Chauffeur",
                             "Responsable", "Agent"});
    // "Admin" is intentionally excluded: admin accounts can only be created directly in the database.

    // inputGender → ETAT
    ui->inputGender->clear();
    ui->inputGender->addItems({"Actif", "Inactif"});

    // ── Setup table and placeholder charts ────────────────────
    setupEmployeeTable();
    setupCharts();

    // ── Navigation ────────────────────────────────────────────
    connect(ui->btnListEmployees, &QPushButton::clicked, this, &EmployePages::showListPage);
    connect(ui->btnAddEmployee,   &QPushButton::clicked, this, &EmployePages::showFormPage);
    connect(ui->btnStatistics,    &QPushButton::clicked, this, &EmployePages::showStatsPage);

    // ── CRUD ──────────────────────────────────────────────────
    connect(ui->btnConfirmAdd,    &QPushButton::clicked, this, &EmployePages::onConfirmAdd);
    connect(ui->btnConfirmUpdate, &QPushButton::clicked, this, &EmployePages::onConfirmUpdate);
    connect(ui->btnUploadImage,   &QPushButton::clicked, this, &EmployePages::uploadImage);

    // ── Search / Sort / Filter ────────────────────────────────
    connect(ui->searchBox, &QLineEdit::textChanged,
            this, &EmployePages::onSearchTextChanged);
    connect(ui->sortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EmployePages::onSortChanged);
    connect(ui->btnFilter, &QPushButton::clicked,
            this, &EmployePages::openFilterDialog);

    // ── Export (reuse btnGeneratePdf → show PDF/CSV choice) ───
    connect(ui->btnGeneratePdf, &QPushButton::clicked, this, [this]() {
        QMessageBox menu(this);
        menu.setWindowTitle("Exporter");
        menu.setText("Choisissez le format d'export :");
        QPushButton *pdfBtn = menu.addButton("📄 PDF", QMessageBox::AcceptRole);
        QPushButton *csvBtn = menu.addButton("📊 CSV", QMessageBox::AcceptRole);
        menu.addButton("Annuler", QMessageBox::RejectRole);
        menu.exec();
        if (menu.clickedButton() == pdfBtn) exportPDF();
        else if (menu.clickedButton() == csvBtn) exportCSV();
    });

    // ── Load data & show list ─────────────────────────────────
    loadFromDB();
    showListPage();
    setAddMode();
}

EmployePages::~EmployePages()
{
    delete ui;
}

// ═════════════════════════════════════════════════════════════
//  NAVIGATION
// ═════════════════════════════════════════════════════════════
void EmployePages::showListPage()
{
    ui->pagesStack->setCurrentWidget(ui->pageList);
    styleActive(ui->btnListEmployees);
    styleInactive(ui->btnAddEmployee);
    styleInactive(ui->btnStatistics);
    refreshTable(employees);
}

void EmployePages::showFormPage()
{
    ui->pagesStack->setCurrentWidget(ui->pageForm);
    styleInactive(ui->btnListEmployees);
    styleActive(ui->btnAddEmployee);
    styleInactive(ui->btnStatistics);
}

void EmployePages::showStatsPage()
{
    ui->pagesStack->setCurrentWidget(ui->pageStats);
    styleInactive(ui->btnListEmployees);
    styleInactive(ui->btnAddEmployee);
    styleActive(ui->btnStatistics);
    refreshStats();
}

// ═════════════════════════════════════════════════════════════
//  DATABASE – LOAD
// ═════════════════════════════════════════════════════════════
void EmployePages::loadFromDB()
{
    employees.clear();

    QSqlQuery q;
    if (!q.exec(
            "SELECT ID_EMPLOYE, NOM, PRENOM, MOT_DE_PASSE, "
            "       TELEPHONE, SALAIRE, ETAT, ROLE, ID_MISSION, EMAIL "
            "FROM   EMPLOYE "
            "ORDER  BY NOM, PRENOM"))
    {
        QMessageBox::warning(this, "Erreur DB",
                             "Chargement des employés impossible :\n" + q.lastError().text());
        return;
    }

    while (q.next()) {
        Employe e;
        e.id         = q.value(0).toInt();
        e.nom        = q.value(1).toString();
        e.prenom     = q.value(2).toString();
        e.motDePasse = q.value(3).toString();
        e.telephone  = q.value(4).toString();
        e.salaire    = q.value(5).toDouble();
        e.etat       = q.value(6).toString();
        e.role       = q.value(7).toString();
        e.idMission  = q.value(8).isNull() ? 0 : q.value(8).toInt();
        e.email      = q.value(9).toString();
        employees[e.id] = e;
    }

    refreshTable(employees);
}

// ═════════════════════════════════════════════════════════════
//  DATABASE – ADD
// (ID_EMPLOYE is set by the EMPLOYE_TRG trigger automatically)
// ═════════════════════════════════════════════════════════════
bool EmployePages::addToDB(const Employe &e)
{
    QSqlQuery q;
    q.prepare(
        "INSERT INTO EMPLOYE "
        "(NOM, PRENOM, MOT_DE_PASSE, TELEPHONE, SALAIRE, ETAT, ROLE, ID_MISSION, EMAIL) "
        "VALUES (:nom, :prenom, :mdp, :tel, :sal, :etat, :role, :idm, :email)");
    q.bindValue(":nom",    e.nom);
    q.bindValue(":prenom", e.prenom);
    q.bindValue(":mdp",    e.motDePasse);
    // Use typed QVariant for nullable Oracle columns to avoid ORA-00932
    q.bindValue(":tel",    e.telephone.isEmpty()
                            ? QVariant(QMetaType::fromType<QString>()) : e.telephone);
    q.bindValue(":sal",    e.salaire);
    q.bindValue(":etat",   e.etat);
    q.bindValue(":role",   e.role);
    q.bindValue(":idm",    e.idMission == 0
                            ? QVariant(QMetaType::fromType<int>()) : QVariant(e.idMission));
    q.bindValue(":email",  e.email.isEmpty()
                              ? QVariant(QMetaType::fromType<QString>()) : e.email);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur DB",
                              "Ajout impossible :\n" + q.lastError().text());
        return false;
    }
    return true;
}

// ═════════════════════════════════════════════════════════════
//  DATABASE – UPDATE
// ═════════════════════════════════════════════════════════════
bool EmployePages::updateInDB(const Employe &e)
{
    QSqlQuery q;
    q.prepare(
        "UPDATE EMPLOYE SET "
        "  NOM=:nom, PRENOM=:prenom, MOT_DE_PASSE=:mdp, TELEPHONE=:tel, "
        "  SALAIRE=:sal, ETAT=:etat, ROLE=:role, ID_MISSION=:idm, EMAIL=:email "
        "WHERE ID_EMPLOYE=:id");
    q.bindValue(":nom",    e.nom);
    q.bindValue(":prenom", e.prenom);
    q.bindValue(":mdp",    e.motDePasse);
    q.bindValue(":tel",    e.telephone.isEmpty()
                            ? QVariant(QMetaType::fromType<QString>()) : e.telephone);
    q.bindValue(":sal",    e.salaire);
    q.bindValue(":etat",   e.etat);
    q.bindValue(":role",   e.role);
    q.bindValue(":idm",    e.idMission == 0
                            ? QVariant(QMetaType::fromType<int>()) : QVariant(e.idMission));
    q.bindValue(":email",  e.email.isEmpty()
                              ? QVariant(QMetaType::fromType<QString>()) : e.email);
    q.bindValue(":id",     e.id);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur DB",
                              "Mise à jour impossible :\n" + q.lastError().text());
        return false;
    }
    return true;
}

// ═════════════════════════════════════════════════════════════
//  DATABASE – DELETE
// ═════════════════════════════════════════════════════════════
bool EmployePages::deleteFromDB(int id)
{
    QSqlQuery q;
    q.prepare("DELETE FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    q.bindValue(":id", id);
    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur DB",
                              "Suppression impossible :\n" + q.lastError().text());
        return false;
    }
    return true;
}

// ═════════════════════════════════════════════════════════════
//  TABLE SETUP
//  Columns: ID | Nom | Prénom | Rôle | Salaire | État | Tél | Ops
// ═════════════════════════════════════════════════════════════
void EmployePages::setupEmployeeTable()
{
    ui->employeeTable->setColumnCount(8);
    ui->employeeTable->setHorizontalHeaderLabels({
        "ID", "Nom", "Prénom", "Rôle", "Salaire (TND)", "État", "Téléphone", "Opérations"
    });

    ui->employeeTable->horizontalHeader()->setStretchLastSection(false);
    ui->employeeTable->verticalHeader()->setVisible(false);
    ui->employeeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->employeeTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->employeeTable->setAlternatingRowColors(true);
    ui->employeeTable->setShowGrid(true);
    ui->employeeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->employeeTable->setFocusPolicy(Qt::NoFocus);

    // Fixed columns – sized to content
    ui->employeeTable->setColumnWidth(0, 50);   // ID
    ui->employeeTable->setColumnWidth(3, 110);  // Rôle
    ui->employeeTable->setColumnWidth(4, 120);  // Salaire
    ui->employeeTable->setColumnWidth(5, 80);   // État
    ui->employeeTable->setColumnWidth(6, 120);  // Téléphone
    ui->employeeTable->setColumnWidth(7, 100);  // Opérations (2 × 35px buttons + margins)

    // Nom & Prénom stretch to fill remaining space
    ui->employeeTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->employeeTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
}

// ─────────────────────────────────────────────────────────────
void EmployePages::refreshTable(const QMap<int, Employe> &data)
{
    ui->employeeTable->setRowCount(0);
    int row = 0;
    for (auto it = data.constBegin(); it != data.constEnd(); ++it) {
        ui->employeeTable->insertRow(row);
        addRowToTable(row, it.value());
        ++row;
    }
}

void EmployePages::addRowToTable(int row, const Employe &e)
{
    ui->employeeTable->setRowHeight(row, 50);

    auto mkItem = [](const QString &text, Qt::Alignment align = Qt::AlignCenter) {
        QTableWidgetItem *i = new QTableWidgetItem(text);
        i->setTextAlignment(align);
        return i;
    };

    ui->employeeTable->setItem(row, 0, mkItem(QString::number(e.id)));
    ui->employeeTable->setItem(row, 1, mkItem(e.nom,    Qt::AlignVCenter | Qt::AlignLeft));
    ui->employeeTable->setItem(row, 2, mkItem(e.prenom, Qt::AlignVCenter | Qt::AlignLeft));
    ui->employeeTable->setItem(row, 3, mkItem(e.role));
    ui->employeeTable->setItem(row, 4, mkItem(QString::number(e.salaire, 'f', 2)));

    // État with color
    QTableWidgetItem *etatItem = mkItem(e.etat);
    if (e.etat.toLower() == "actif")
        etatItem->setForeground(QColor("#27ae60"));
    else
        etatItem->setForeground(QColor("#c0392b"));
    ui->employeeTable->setItem(row, 5, etatItem);

    ui->employeeTable->setItem(row, 6, mkItem(e.telephone));

    // ── Action buttons ─────────────────────────────────────
    QWidget *cell = new QWidget();
    cell->setStyleSheet("background:transparent;");
    QHBoxLayout *lay = new QHBoxLayout(cell);
    lay->setContentsMargins(4, 4, 4, 4);
    lay->setSpacing(6);
    lay->setAlignment(Qt::AlignCenter);

    QSize buttonSize(35, 35);

    QPushButton *btnEdit = new QPushButton();
    QPixmap updatePixmap(":/images/update.png");
    btnEdit->setIcon(QIcon(updatePixmap.scaled(buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnEdit->setIconSize(buttonSize);
    btnEdit->setFixedSize(buttonSize);
    btnEdit->setFlat(true);
    btnEdit->setStyleSheet("QPushButton { background: transparent; border: none; }");
    btnEdit->setCursor(Qt::PointingHandCursor);
    btnEdit->setToolTip("Modifier");
    new ImageButtonHoverFilter(btnEdit,
                               ":/images/update.png",
                               ":/images/update_hover.png",
                               ":/images/update_clicked.png",
                               buttonSize);

    QPushButton *btnDel = new QPushButton();
    QPixmap deletePixmap(":/images/delete.png");
    btnDel->setIcon(QIcon(deletePixmap.scaled(buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnDel->setIconSize(buttonSize);
    btnDel->setFixedSize(buttonSize);
    btnDel->setFlat(true);
    btnDel->setStyleSheet("QPushButton { background: transparent; border: none; }");
    btnDel->setCursor(Qt::PointingHandCursor);
    btnDel->setToolTip("Supprimer");
    new ImageButtonHoverFilter(btnDel,
                               ":/images/delete.png",
                               ":/images/delete_hover.png",
                               ":/images/delete_clicked.png",
                               buttonSize);

    int eid = e.id;
    connect(btnEdit, &QPushButton::clicked, this, [this, eid]() { onEditEmployee(eid); });
    connect(btnDel,  &QPushButton::clicked, this, [this, eid]() { onDeleteEmployee(eid); });

    lay->addWidget(btnEdit);
    lay->addWidget(btnDel);
    ui->employeeTable->setCellWidget(row, 7, cell);
}

// ═════════════════════════════════════════════════════════════
//  FORM HELPERS
//  Widget → Column mapping (layout built in constructor):
//    inputCin        → NOM
//    inputFirstName  → PRENOM
//    inputLastName   → MOT_DE_PASSE
//    inputAge        → SALAIRE
//    inputPhone      → TELEPHONE
//    inputEnrollment → ID_MISSION
//    inputEmail      → EMAIL
//    inputType       → ROLE  (combo)
//    inputGender     → ETAT  (combo: Actif/Inactif)
// ═════════════════════════════════════════════════════════════
void EmployePages::setAddMode()
{
    editingId = -1;
    ui->formTitle->setText("Ajouter un Employé");
    ui->btnConfirmAdd->setVisible(true);
    ui->btnConfirmUpdate->setVisible(false);
    clearForm();
}

void EmployePages::setUpdateMode()
{
    ui->formTitle->setText("Modifier l'Employé");
    ui->btnConfirmAdd->setVisible(false);
    ui->btnConfirmUpdate->setVisible(true);
}

void EmployePages::clearForm()
{
    ui->inputCin->clear();           // NOM
    ui->inputFirstName->clear();     // PRENOM
    ui->inputLastName->clear();      // MOT_DE_PASSE
    ui->inputAge->clear();           // SALAIRE
    ui->inputPhone->clear();         // TELEPHONE
    ui->inputEnrollment->clear();    // ID_MISSION
    ui->inputEmail->clear();         // EMAIL
    ui->inputType->setCurrentIndex(0);
    ui->inputGender->setCurrentIndex(0);

    resetField(ui->inputCin);
    resetField(ui->inputFirstName);
    resetField(ui->inputLastName);
    resetField(ui->inputAge);
    resetField(ui->inputPhone);
    resetField(ui->inputEnrollment);
    resetField(ui->inputEmail);
}

void EmployePages::populateForm(const Employe &e)
{
    ui->inputCin->setText(e.nom);
    ui->inputFirstName->setText(e.prenom);
    ui->inputLastName->setText(e.motDePasse);
    ui->inputAge->setText(QString::number(e.salaire, 'f', 2));
    ui->inputPhone->setText(e.telephone);
    ui->inputEnrollment->setText(e.idMission > 0 ? QString::number(e.idMission) : "");
    ui->inputEmail->setText(e.email);
    ui->inputType->setCurrentText(e.role);
    ui->inputGender->setCurrentText(e.etat);
}

// ═════════════════════════════════════════════════════════════
//  VALIDATION
// ═════════════════════════════════════════════════════════════
bool EmployePages::validateForm(Employe &out)
{
    bool valid = true;
    QStringList errors;

    // NOM
    QString nom = ui->inputCin->text().trimmed();
    if (nom.isEmpty() || nom.length() > 50) {
        markFieldError(ui->inputCin);
        errors << "• Nom obligatoire (max 50 caractères).";
        valid = false;
    } else { markFieldOk(ui->inputCin); }
    out.nom = nom;

    // PRENOM
    QString prenom = ui->inputFirstName->text().trimmed();
    if (prenom.isEmpty() || prenom.length() > 50) {
        markFieldError(ui->inputFirstName);
        errors << "• Prénom obligatoire (max 50 caractères).";
        valid = false;
    } else { markFieldOk(ui->inputFirstName); }
    out.prenom = prenom;

    // MOT_DE_PASSE – min 6 chars
    QString mdp = ui->inputLastName->text().trimmed();
    if (mdp.length() < 6) {
        markFieldError(ui->inputLastName);
        errors << "• Mot de passe obligatoire (min 6 caractères).";
        valid = false;
    } else { markFieldOk(ui->inputLastName); }
    out.motDePasse = mdp;

    // SALAIRE – positive number
    bool salOk = false;
    double sal = ui->inputAge->text().trimmed().toDouble(&salOk);
    if (!salOk || sal < 0 || sal > 99999.99) {
        markFieldError(ui->inputAge);
        errors << "• Salaire invalide (nombre positif, ex: 1500.00).";
        valid = false;
    } else { markFieldOk(ui->inputAge); }
    out.salaire = salOk ? sal : 0.0;

    // TELEPHONE – optional, if filled: digits/spaces/+/-
    QString tel = ui->inputPhone->text().trimmed();
    if (!tel.isEmpty()) {
        QRegularExpression phoneRx(R"(^[\d\s\+\-]{6,20}$)");
        if (!phoneRx.match(tel).hasMatch()) {
            markFieldError(ui->inputPhone);
            errors << "• Numéro de téléphone invalide.";
            valid = false;
        } else { markFieldOk(ui->inputPhone); }
    } else { resetField(ui->inputPhone); }
    out.telephone = tel;

    // ID_MISSION – optional int
    QString idmStr = ui->inputEnrollment->text().trimmed();
    if (idmStr.isEmpty()) {
        out.idMission = 0;
        resetField(ui->inputEnrollment);
    } else {
        bool idmOk = false;
        int idm = idmStr.toInt(&idmOk);
        if (!idmOk || idm <= 0) {
            markFieldError(ui->inputEnrollment);
            errors << "• ID Mission doit être un entier positif (ou laisser vide).";
            valid = false;
        } else {
            markFieldOk(ui->inputEnrollment);
            out.idMission = idm;
        }
    }

    // EMAIL – optional but validated if filled
    QString email = ui->inputEmail->text().trimmed();
    if (!email.isEmpty()) {
        QRegularExpression emailRx(R"(^[\w.+\-]+@[a-zA-Z0-9\-]+\.[a-zA-Z]{2,}$)");
        if (!emailRx.match(email).hasMatch()) {
            markFieldError(ui->inputEmail);
            errors << "• Email invalide (ex: nom@domaine.com).";
            valid = false;
        } else { markFieldOk(ui->inputEmail); }
    } else { resetField(ui->inputEmail); }
    out.email = email;

    out.role = ui->inputType->currentText();
    out.etat = ui->inputGender->currentText();

    if (!valid) {
        QMessageBox::warning(this, "Saisie invalide",
                             "Veuillez corriger les erreurs :\n\n" + errors.join("\n"));
    }
    return valid;
}

// ═════════════════════════════════════════════════════════════
//  CRUD SLOTS
// ═════════════════════════════════════════════════════════════
void EmployePages::onConfirmAdd()
{
    Employe e;
    if (!validateForm(e)) return;

    if (addToDB(e)) {
        QMessageBox::information(this, "Succès", "Employé ajouté avec succès !");
        loadFromDB();
        clearForm();
        showListPage();
    }
}

void EmployePages::onConfirmUpdate()
{
    if (editingId == -1) return;
    Employe e;
    if (!validateForm(e)) return;
    e.id = editingId;

    if (updateInDB(e)) {
        QMessageBox::information(this, "Succès", "Employé mis à jour avec succès !");
        loadFromDB();
        setAddMode();
        showListPage();
    }
}

void EmployePages::onEditEmployee(int employeeId)
{
    if (!employees.contains(employeeId)) return;
    editingId = employeeId;
    setUpdateMode();
    populateForm(employees[employeeId]);
    showFormPage();
}

void EmployePages::onDeleteEmployee(int employeeId)
{
    if (!employees.contains(employeeId)) return;
    const Employe &e = employees[employeeId];

    auto reply = QMessageBox::question(
        this, "Confirmer la suppression",
        QString("Supprimer l'employé %1 %2 (ID %3) ?")
            .arg(e.prenom, e.nom).arg(e.id),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes && deleteFromDB(employeeId)) {
        QMessageBox::information(this, "Succès", "Employé supprimé.");
        loadFromDB();
    }
}

void EmployePages::uploadImage()
{
    QMessageBox::information(this, "Photo", "La gestion des photos n'est pas disponible "
                                            "pour ce module (pas de colonne PHOTO dans la table).");
}

// ═════════════════════════════════════════════════════════════
//  SEARCH
// ═════════════════════════════════════════════════════════════
void EmployePages::onSearchTextChanged(const QString &text)
{
    QString f = text.trimmed().toLower();
    if (f.isEmpty()) { refreshTable(employees); return; }

    QMap<int, Employe> result;
    for (auto it = employees.constBegin(); it != employees.constEnd(); ++it) {
        const Employe &e = it.value();
        if (e.nom.toLower().contains(f)    ||
            e.prenom.toLower().contains(f)  ||
            QString::number(e.id).contains(f))
        {
            result[it.key()] = e;
        }
    }
    refreshTable(result);
}

// ═════════════════════════════════════════════════════════════
//  SORT
// ═════════════════════════════════════════════════════════════
void EmployePages::onSortChanged(int index)
{
    QList<Employe> list = employees.values();

    switch (index) {
    case 0: // Nom
        std::sort(list.begin(), list.end(), [](const Employe &a, const Employe &b){
            return a.nom.toLower() < b.nom.toLower(); });
        break;
    case 1: // Prénom
        std::sort(list.begin(), list.end(), [](const Employe &a, const Employe &b){
            return a.prenom.toLower() < b.prenom.toLower(); });
        break;
    case 2: // ID
        std::sort(list.begin(), list.end(), [](const Employe &a, const Employe &b){
            return a.id < b.id; });
        break;
    case 3: // État
        std::sort(list.begin(), list.end(), [](const Employe &a, const Employe &b){
            return a.etat < b.etat; });
        break;
    default: break;
    }

    ui->employeeTable->setRowCount(0);
    for (int i = 0; i < list.size(); ++i) {
        ui->employeeTable->insertRow(i);
        addRowToTable(i, list[i]);
    }
}

// ═════════════════════════════════════════════════════════════
//  FILTER DIALOG  (Rôle × État)
// ═════════════════════════════════════════════════════════════
void EmployePages::openFilterDialog()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Filtrer les employés");
    dlg.setMinimumWidth(320);
    dlg.setStyleSheet("QDialog{background:white;} QLabel{font-weight:600;color:#2C3E50;}"
                      "QComboBox{border:2px solid #E0E0E0;border-radius:6px;padding:5px;}");

    QVBoxLayout *lay = new QVBoxLayout(&dlg);
    lay->setSpacing(12);
    lay->setContentsMargins(20, 20, 20, 20);

    QLabel *lblRole = new QLabel("Rôle :");
    QComboBox *cbRole = new QComboBox();
    cbRole->addItems({"Tous", "Manager", "Technicien", "Chauffeur",
                      "Responsable", "Agent", "Admin"});

    QLabel *lblEtat = new QLabel("État :");
    QComboBox *cbEtat = new QComboBox();
    cbEtat->addItems({"Tous", "Actif", "Inactif"});

    QDialogButtonBox *btns = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    lay->addWidget(lblRole);  lay->addWidget(cbRole);
    lay->addWidget(lblEtat);  lay->addWidget(cbEtat);
    lay->addWidget(btns);

    if (dlg.exec() != QDialog::Accepted) return;

    QString rFilter = cbRole->currentText();
    QString eFilter = cbEtat->currentText();

    QMap<int, Employe> filtered;
    for (auto it = employees.constBegin(); it != employees.constEnd(); ++it) {
        const Employe &e = it.value();
        bool rOk = (rFilter == "Tous" || e.role == rFilter);
        bool eOk = (eFilter == "Tous" || e.etat == eFilter);
        if (rOk && eOk) filtered[it.key()] = e;
    }
    refreshTable(filtered);
}

// ═════════════════════════════════════════════════════════════
//  EXPORT – PDF
// ═════════════════════════════════════════════════════════════
void EmployePages::exportPDF()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "Exporter en PDF", "employes.pdf", "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize::A4);
    printer.setPageOrientation(QPageLayout::Landscape);

    QPainter p;
    if (!p.begin(&printer)) {
        QMessageBox::warning(this, "Erreur", "Impossible de créer le PDF.");
        return;
    }

    // ── Header ─────────────────────────────────────────────
    p.setFont(QFont("Arial", 18, QFont::Bold));
    p.setPen(QColor("#8e944e"));
    p.drawText(80, 110, "Liste des Employés – Smart Waste App");

    p.setFont(QFont("Arial", 9));
    p.setPen(Qt::black);
    p.drawText(80, 155, "Généré le : " +
                            QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm"));

    // Summary
    int total  = employees.size();
    int actifs = 0;
    for (auto &e : employees) if (e.etat.toLower() == "actif") ++actifs;
    p.drawText(80, 185,
               QString("Total : %1  |  Actifs : %2  |  Inactifs : %3")
                   .arg(total).arg(actifs).arg(total - actifs));

    // ── Column layout ─────────────────────────────────────
    int colX[]  = {80, 180, 330, 480, 600, 750, 880, 1040};
    QStringList hdrs = {"ID","Nom","Prénom","Rôle","Salaire (TND)","État","Téléphone","ID Mission"};

    int y = 240;
    p.setFont(QFont("Arial", 8, QFont::Bold));
    p.fillRect(60, y - 18, 1130, 26, QColor("#8e944e"));
    p.setPen(Qt::white);
    for (int c = 0; c < hdrs.size(); ++c)
        p.drawText(colX[c], y, hdrs[c]);
    y += 28;

    p.setFont(QFont("Arial", 8));
    bool alt = false;
    for (auto it = employees.constBegin(); it != employees.constEnd(); ++it) {
        const Employe &e = it.value();
        if (alt) p.fillRect(60, y - 16, 1130, 22, QColor("#F7F8FA"));
        p.setPen(Qt::black);
        p.drawText(colX[0], y, QString::number(e.id));
        p.drawText(colX[1], y, e.nom.left(18));
        p.drawText(colX[2], y, e.prenom.left(18));
        p.drawText(colX[3], y, e.role.left(15));
        p.drawText(colX[4], y, QString::number(e.salaire,'f',2));
        p.setPen(e.etat.toLower() == "actif" ? QColor("#27ae60") : QColor("#c0392b"));
        p.drawText(colX[5], y, e.etat);
        p.setPen(Qt::black);
        p.drawText(colX[6], y, e.telephone);
        p.drawText(colX[7], y, e.idMission > 0 ? QString::number(e.idMission) : "-");
        y   += 22;
        alt  = !alt;
        if (y > 3500) { printer.newPage(); y = 80; }
    }

    p.end();
    QMessageBox::information(this, "Succès", "PDF exporté avec succès !");
}

// ═════════════════════════════════════════════════════════════
//  EXPORT – CSV
// ═════════════════════════════════════════════════════════════
void EmployePages::exportCSV()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "Exporter en CSV", "employes.csv", "CSV Files (*.csv)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible de créer le fichier CSV.");
        return;
    }

    QTextStream out(&file);
    // UTF-8 BOM so Excel opens it correctly
    out.setEncoding(QStringConverter::Utf8);
    out << "\xEF\xBB\xBF";
    out << "ID,Nom,Prénom,Téléphone,Salaire,État,Rôle,ID Mission\n";

    auto esc = [](const QString &s) {
        return "\"" + QString(s).replace("\"", "\"\"") + "\"";
    };

    for (auto it = employees.constBegin(); it != employees.constEnd(); ++it) {
        const Employe &e = it.value();
        out << e.id                    << ","
            << esc(e.nom)              << ","
            << esc(e.prenom)           << ","
            << esc(e.telephone)        << ","
            << QString::number(e.salaire,'f',2) << ","
            << esc(e.etat)             << ","
            << esc(e.role)             << ","
            << (e.idMission > 0 ? QString::number(e.idMission) : "") << "\n";
    }

    file.close();
    QMessageBox::information(this, "Succès", "CSV exporté avec succès !");
}

// ═════════════════════════════════════════════════════════════
//  CHARTS – initial empty setup
// ═════════════════════════════════════════════════════════════
void EmployePages::setupCharts()
{
    if (!ui->statsLeftContainer || !ui->statsRightContainer) return;

    // ── LEFT: Pie chart – Rôle distribution ────────────────
    QVBoxLayout *leftLay = new QVBoxLayout(ui->statsLeftContainer);
    leftLay->setContentsMargins(20, 20, 20, 20);

    QLabel *pieTitle = new QLabel("Répartition par Rôle");
    pieTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    pieTitle->setAlignment(Qt::AlignCenter);
    leftLay->addWidget(pieTitle);

    QPieSeries *pie = new QPieSeries();
    pie->append("Aucune donnée", 1);
    pie->slices().first()->setColor(QColor("#E0E0E0"));
    pie->slices().first()->setLabelVisible(false);

    QChart *pieChart = new QChart();
    pieChart->addSeries(pie);
    pieChart->legend()->setAlignment(Qt::AlignBottom);
    pieChart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *pieView = new QChartView(pieChart);
    pieView->setRenderHint(QPainter::Antialiasing);
    pieView->setMinimumHeight(320);
    leftLay->addWidget(pieView);

    // ── RIGHT: Bar chart – Actif vs Inactif ────────────────
    QVBoxLayout *rightLay = new QVBoxLayout(ui->statsRightContainer);
    rightLay->setContentsMargins(20, 20, 20, 20);

    QLabel *barTitle = new QLabel("Employés Actifs vs Inactifs");
    barTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    barTitle->setAlignment(Qt::AlignCenter);
    rightLay->addWidget(barTitle);

    QBarSet *sActif   = new QBarSet("Actifs");
    QBarSet *sInactif = new QBarSet("Inactifs");
    *sActif   << 0;
    *sInactif << 0;
    sActif->setColor(QColor("#27ae60"));
    sInactif->setColor(QColor("#e74c3c"));

    QBarSeries *bars = new QBarSeries();
    bars->append(sActif);
    bars->append(sInactif);

    QChart *barChart = new QChart();
    barChart->addSeries(bars);
    barChart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(QString("Statut"));   // ← QString overload – no ambiguity
    barChart->addAxis(axisX, Qt::AlignBottom);
    bars->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, 10);
    barChart->addAxis(axisY, Qt::AlignLeft);
    bars->attachAxis(axisY);
    barChart->legend()->setAlignment(Qt::AlignTop);

    QChartView *barView = new QChartView(barChart);
    barView->setRenderHint(QPainter::Antialiasing);
    barView->setMinimumHeight(320);
    rightLay->addWidget(barView);
}

// ─────────────────────────────────────────────────────────────
//  CHARTS – refresh with live data
// ─────────────────────────────────────────────────────────────
void EmployePages::refreshStats()
{
    // Count stats
    int total  = employees.size();
    int actifs = 0;
    QMap<QString, int> roleCounts;
    for (auto &e : employees) {
        if (e.etat.toLower() == "actif") ++actifs;
        roleCounts[e.role]++;
    }
    int inactifs = total - actifs;

    // Utility: clear a container's layout completely
    auto clearContainer = [](QWidget *w) {
        if (!w->layout()) return;
        QLayoutItem *child;
        while ((child = w->layout()->takeAt(0)) != nullptr) {
            delete child->widget();
            delete child;
        }
        delete w->layout();
    };

    clearContainer(ui->statsLeftContainer);
    clearContainer(ui->statsRightContainer);

    // ── LEFT: Pie – Rôle ──────────────────────────────────
    QVBoxLayout *leftLay = new QVBoxLayout(ui->statsLeftContainer);
    leftLay->setContentsMargins(20, 20, 20, 20);

    QLabel *pieTitle = new QLabel("Répartition par Rôle");
    pieTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    pieTitle->setAlignment(Qt::AlignCenter);
    leftLay->addWidget(pieTitle);

    QLabel *summary = new QLabel(
        QString("👥 Total : <b>%1</b>  |  ✅ Actifs : <b>%2</b>  |  ❌ Inactifs : <b>%3</b>")
            .arg(total).arg(actifs).arg(inactifs));
    summary->setAlignment(Qt::AlignCenter);
    summary->setStyleSheet("font-size:10pt;color:#2C3E50;background:transparent;");
    summary->setTextFormat(Qt::RichText);
    leftLay->addWidget(summary);

    QPieSeries *pie = new QPieSeries();
    QList<QColor> colors = { QColor("#8e944e"), QColor("#05668D"), QColor("#02C39A"),
                            QColor("#F4A261"), QColor("#E76F51"), QColor("#457B9D") };
    if (roleCounts.isEmpty()) {
        pie->append("Aucun employé", 1);
        pie->slices().first()->setColor(QColor("#E0E0E0"));
    } else {
        int ci = 0;
        for (auto it = roleCounts.constBegin(); it != roleCounts.constEnd(); ++it, ++ci) {
            QPieSlice *sl = pie->append(
                QString("%1 (%2)").arg(it.key()).arg(it.value()), it.value());
            sl->setColor(colors[ci % colors.size()]);
            sl->setLabelVisible(true);
        }
    }

    QChart *pieChart = new QChart();
    pieChart->addSeries(pie);
    pieChart->legend()->setAlignment(Qt::AlignBottom);
    pieChart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *pieView = new QChartView(pieChart);
    pieView->setRenderHint(QPainter::Antialiasing);
    pieView->setMinimumHeight(320);
    leftLay->addWidget(pieView);

    // ── RIGHT: Bar – Actif vs Inactif ─────────────────────
    QVBoxLayout *rightLay = new QVBoxLayout(ui->statsRightContainer);
    rightLay->setContentsMargins(20, 20, 20, 20);

    QLabel *barTitle = new QLabel("Employés Actifs vs Inactifs");
    barTitle->setStyleSheet("font-size:13pt;font-weight:bold;color:#2C3E50;background:transparent;");
    barTitle->setAlignment(Qt::AlignCenter);
    rightLay->addWidget(barTitle);

    QBarSet *sActif   = new QBarSet("Actifs");
    QBarSet *sInactif = new QBarSet("Inactifs");
    *sActif   << actifs;
    *sInactif << inactifs;
    sActif->setColor(QColor("#27ae60"));
    sInactif->setColor(QColor("#e74c3c"));

    QBarSeries *bars = new QBarSeries();
    bars->append(sActif);
    bars->append(sInactif);

    QChart *barChart = new QChart();
    barChart->addSeries(bars);
    barChart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(QString("Statut"));   // ← explicit QString – no ambiguity
    barChart->addAxis(axisX, Qt::AlignBottom);
    bars->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, qMax(10, total + 2));
    barChart->addAxis(axisY, Qt::AlignLeft);
    bars->attachAxis(axisY);
    barChart->legend()->setAlignment(Qt::AlignTop);

    QChartView *barView = new QChartView(barChart);
    barView->setRenderHint(QPainter::Antialiasing);
    barView->setMinimumHeight(320);
    rightLay->addWidget(barView);
}
