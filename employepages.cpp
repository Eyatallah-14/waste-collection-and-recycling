/*=============================================================
 * employepages.cpp
 *
 * Full CRUD + validation + search/sort/filter + stats + export
 * Oracle DB : LOUAY.EMPLOYE (QODBC connection opened in main.cpp)
 *
 * Table columns used:
 *   ID_EMPLOYE, NOM, PRENOM, MOT_DE_PASSE, TELEPHONE,
 *   SALAIRE, ETAT, ROLE, ID_MISSION, EMAIL, AGE, GENRE, PHOTO_PATH
 *=============================================================*/
#include "employepages.h"
#include "ui_employepages.h"
#include "mainwindow.h"   // ImageButtonHoverFilter

#include <QHeaderView>
#include <QFrame>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QResizeEvent>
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
#include <QDir>
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <QPageSize>
#include <QPageLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTimer>
#include <QFileInfo>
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

static QStringList loadAllowedGenreValuesFromDb()
{
    QStringList values;
    QSqlQuery q;
    if (q.exec("SELECT DISTINCT GENRE FROM EMPLOYE WHERE GENRE IS NOT NULL ORDER BY GENRE")) {
        while (q.next()) {
            const QString v = q.value(0).toString().trimmed();
            if (!v.isEmpty() && !values.contains(v)) {
                values << v;
            }
        }
    }

    // Safe fallback for new/empty datasets; common Oracle checks use M/F.
    if (values.isEmpty()) {
        values << "M" << "F";
    }
    return values;
}

static QStringList genreFallbackCandidates(const QString &genre)
{
    const QString g = genre.trimmed();
    const QString l = g.toLower();
    QStringList out;

    auto appendUnique = [&out](const QString &v) {
        if (!v.isEmpty() && !out.contains(v)) {
            out << v;
        }
    };

    appendUnique(g);

    if (l == "homme" || l == "male" || l == "masculin" || l == "m" || l == "h") {
        appendUnique("M");
        appendUnique("H");
        appendUnique("Male");
        appendUnique("Homme");
        appendUnique("Masculin");
    } else if (l == "femme" || l == "female" || l == "feminin" || l == "f" ) {
        appendUnique("F");
        appendUnique("Female");
        appendUnique("Femme");
        appendUnique("Feminin");
    }

    return out;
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
    // This keeps the same visual direction but uses all DB attributes.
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

        // ── Row 2-3 : Prénom | Genre ──────────────────────
        lbl(2, 0, "👤  Prénom *");
        lbl(2, 2, "🧬  Genre *");
        place(3, 0, ui->inputFirstName);
        place(3, 2, ui->inputGender);

        // Create extra controls for missing attributes while preserving layout.
        m_salaryInput = new QLineEdit(card);
        m_etatCombo = new QComboBox(card);

        // ── Row 4-5 : Mot de passe | Salaire ──────────────
        lbl(4, 0, "🔒  Mot de passe *  (min. 6 caractères)");
        lbl(4, 2, "💰  Salaire mensuel (TND) *");
        place(5, 0, ui->inputLastName);
        place(5, 2, m_salaryInput);

        // ── Row 6-7 : Âge | État ──────────────────────────
        lbl(6, 0, "🎂  Âge *");
        lbl(6, 2, "🟢  État de l'employé *");
        place(7, 0, ui->inputAge);
        place(7, 2, m_etatCombo);

        // ── Row 8-9 : Téléphone | ID Mission ──────────────
        lbl(8, 0, "📞  Téléphone");
        lbl(8, 2, "🎯  ID Mission  (laisser vide si aucune)");
        place(9, 0, ui->inputPhone);
        place(9, 2, ui->inputEnrollment);

        // ── Row 10-11 : Email (full width) ────────────────
        lbl(10, 0, "📧  Email");
        place(11, 0, ui->inputEmail, 4);

        // ── Row 12-13 : Photo path + upload ───────────────
        lbl(12, 0, "🖼️  Photo (PHOTO_PATH)");
        place(13, 0, ui->inputProgress, 3);
        place(13, 3, ui->btnUploadImage);

        ui->inputProgress->setAcceptRichText(false);
        ui->inputProgress->setMaximumHeight(40);
        ui->inputProgress->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        ui->inputProgress->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

        // Placeholders
        ui->inputCin->setPlaceholderText("Entrez le nom de famille");
        ui->inputFirstName->setPlaceholderText("Entrez le prénom");
        ui->inputLastName->setPlaceholderText("Entrez le mot de passe (min. 6 caractères)");
        m_salaryInput->setPlaceholderText("Entrez le salaire mensuel en TND");
        ui->inputAge->setPlaceholderText("Entrez l'âge");
        ui->inputPhone->setPlaceholderText("Entrez le numéro de téléphone");
        ui->inputEnrollment->setPlaceholderText("Entrez l'ID mission (laisser vide si aucune)");
        ui->inputEmail->setPlaceholderText("Entrez l'adresse email");
        ui->inputProgress->setPlaceholderText("Chemin de la photo (auto après upload)");

        // Hide all original UI labels (we created our own above)
        for (QLabel *l : ui->pageForm->findChildren<QLabel*>()) {
            if (l != ui->formTitle) l->hide();
        }

        // Keep these visible now (PHOTO_PATH support)
        ui->btnUploadImage->show();
        ui->inputProgress->show();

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
        ui->btnUploadImage->setToolTip("Sélectionner une image de profil");
        ui->btnUploadImage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        ui->btnUploadImage->setFixedHeight(40);
    }
    if (ui->inputProgress) {
        ui->inputProgress->setToolTip("PHOTO_PATH");
        ui->inputProgress->setMinimumHeight(40);
        ui->inputProgress->setMaximumHeight(40);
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

    // inputGender → GENRE (values loaded from DB to match Oracle check constraint)
    ui->inputGender->clear();
    ui->inputGender->addItems(loadAllowedGenreValuesFromDb());

    // m_etatCombo → ETAT
    if (m_etatCombo) {
        m_etatCombo->clear();
        m_etatCombo->addItems({"Actif", "Inactif"});
    }

    if (m_salaryInput) {
        m_salaryInput->setStyleSheet(
            "border:2px solid #E0E0E0; border-radius:6px; padding:6px 10px;"
            "background-color:white; color:#2C3E50; font-size:10pt;");
    }

    // ── Setup table, nav indicator and placeholder charts ─────
    setupEmployeeTable();
    setupNavIndicator();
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

void EmployePages::setAdminMode(bool isAdmin)
{
    m_isAdmin = isAdmin;

    ui->btnAddEmployee->setVisible(m_isAdmin);

    if (!m_isAdmin && ui->pagesStack->currentWidget() == ui->pageForm) {
        showListPage();
    }

    if (m_isAdmin) {
        ui->btnConfirmAdd->setVisible(editingId == -1);
        ui->btnConfirmUpdate->setVisible(editingId != -1);
    } else {
        ui->btnConfirmAdd->setVisible(false);
        ui->btnConfirmUpdate->setVisible(false);
    }

    refreshTable(employees);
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
    moveNavIndicatorTo(ui->btnListEmployees, true);
    refreshTable(employees);
}

void EmployePages::showFormPage()
{
    if (!m_isAdmin) {
        QMessageBox::warning(this, "Acces refuse",
                             "Seuls les administrateurs peuvent ajouter ou modifier des employes.");
        showListPage();
        return;
    }

    ui->pagesStack->setCurrentWidget(ui->pageForm);
    styleInactive(ui->btnListEmployees);
    styleActive(ui->btnAddEmployee);
    styleInactive(ui->btnStatistics);
    moveNavIndicatorTo(ui->btnAddEmployee, true);
}

void EmployePages::showStatsPage()
{
    ui->pagesStack->setCurrentWidget(ui->pageStats);
    styleInactive(ui->btnListEmployees);
    styleInactive(ui->btnAddEmployee);
    styleActive(ui->btnStatistics);
    moveNavIndicatorTo(ui->btnStatistics, true);
    refreshStats();
}

void EmployePages::setupNavIndicator()
{
    if (m_navIndicator) {
        return;
    }

    m_navIndicator = new QFrame(this);
    m_navIndicator->setObjectName("employeeNavIndicator");
    m_navIndicator->setFixedHeight(4);
    m_navIndicator->setStyleSheet(
        "QFrame#employeeNavIndicator {"
        "background-color:#8e944e;"
        "border-radius:2px;"
        "}");
    m_navIndicator->hide();
    m_navIndicator->raise();

    m_navAnim = new QPropertyAnimation(m_navIndicator, "geometry", this);
    m_navAnim->setDuration(230);
    m_navAnim->setEasingCurve(QEasingCurve::OutCubic);

    QTimer::singleShot(0, this, [this]() {
        moveNavIndicatorTo(ui->btnListEmployees, false);
    });
}

void EmployePages::moveNavIndicatorTo(QPushButton *button, bool animated)
{
    if (!m_navIndicator || !button) {
        return;
    }

    QPoint topLeft = button->mapTo(this, QPoint(0, 0));
    const int indicatorWidth = qMax(56, button->width() - 26);
    const int x = topLeft.x() + (button->width() - indicatorWidth) / 2;
    const int y = topLeft.y() + button->height() + 2;
    QRect targetRect(x, y, indicatorWidth, m_navIndicator->height());

    if (!m_navIndicator->isVisible()) {
        m_navIndicator->setGeometry(targetRect);
        m_navIndicator->show();
        return;
    }

    if (animated && m_navAnim) {
        m_navAnim->stop();
        m_navAnim->setStartValue(m_navIndicator->geometry());
        m_navAnim->setEndValue(targetRect);
        m_navAnim->start();
    } else {
        m_navIndicator->setGeometry(targetRect);
    }
}

void EmployePages::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    if (ui->pagesStack->currentWidget() == ui->pageForm) {
        moveNavIndicatorTo(ui->btnAddEmployee, false);
    } else if (ui->pagesStack->currentWidget() == ui->pageStats) {
        moveNavIndicatorTo(ui->btnStatistics, false);
    } else {
        moveNavIndicatorTo(ui->btnListEmployees, false);
    }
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
            "       TELEPHONE, SALAIRE, ETAT, ROLE, ID_MISSION, EMAIL, AGE, GENRE, PHOTO_PATH "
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
        e.age        = q.value(10).isNull() ? 0 : q.value(10).toInt();
        e.genre      = q.value(11).toString();
        e.photoPath  = q.value(12).toString();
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
    QString lastErr;
    auto runInsertWithGenre = [&](const QString &genreValue) -> bool {
        QSqlQuery q;
        q.prepare(
            "INSERT INTO EMPLOYE "
            "(NOM, PRENOM, MOT_DE_PASSE, TELEPHONE, SALAIRE, ETAT, ROLE, ID_MISSION, EMAIL, AGE, GENRE, PHOTO_PATH) "
            "VALUES (:nom, :prenom, :mdp, :tel, :sal, :etat, :role, :idm, :email, :age, :genre, :photo)");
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
        q.bindValue(":age",    e.age > 0 ? QVariant(e.age) : QVariant(QMetaType::fromType<int>()));
        q.bindValue(":genre",  genreValue.isEmpty()
                                  ? QVariant(QMetaType::fromType<QString>()) : genreValue);
        q.bindValue(":photo",  e.photoPath.isEmpty()
                                  ? QVariant(QMetaType::fromType<QString>()) : e.photoPath);

        if (q.exec()) {
            return true;
        }
        lastErr = q.lastError().text();
        return false;
    };

    if (runInsertWithGenre(e.genre)) {
        return true;
    }

    if (lastErr.contains("ORA-02290", Qt::CaseInsensitive)
        && lastErr.contains("GENRE", Qt::CaseInsensitive)) {
        const QStringList candidates = genreFallbackCandidates(e.genre);
        for (const QString &candidate : candidates) {
            if (candidate == e.genre) {
                continue;
            }
            if (runInsertWithGenre(candidate)) {
                return true;
            }
        }
    }

    QMessageBox::critical(this, "Erreur DB",
                          "Ajout impossible :\n" + lastErr);
    return false;
}

// ═════════════════════════════════════════════════════════════
//  DATABASE – UPDATE
// ═════════════════════════════════════════════════════════════
bool EmployePages::updateInDB(const Employe &e)
{
    QString lastErr;
    auto runUpdateWithGenre = [&](const QString &genreValue) -> bool {
        QSqlQuery q;
        q.prepare(
            "UPDATE EMPLOYE SET "
            "  NOM=:nom, PRENOM=:prenom, MOT_DE_PASSE=:mdp, TELEPHONE=:tel, "
            "  SALAIRE=:sal, ETAT=:etat, ROLE=:role, ID_MISSION=:idm, EMAIL=:email, "
            "  AGE=:age, GENRE=:genre, PHOTO_PATH=:photo "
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
        q.bindValue(":age",    e.age > 0 ? QVariant(e.age) : QVariant(QMetaType::fromType<int>()));
        q.bindValue(":genre",  genreValue.isEmpty()
                                  ? QVariant(QMetaType::fromType<QString>()) : genreValue);
        q.bindValue(":photo",  e.photoPath.isEmpty()
                                  ? QVariant(QMetaType::fromType<QString>()) : e.photoPath);
        q.bindValue(":id",     e.id);

        if (q.exec()) {
            return true;
        }
        lastErr = q.lastError().text();
        return false;
    };

    if (runUpdateWithGenre(e.genre)) {
        return true;
    }

    if (lastErr.contains("ORA-02290", Qt::CaseInsensitive)
        && lastErr.contains("GENRE", Qt::CaseInsensitive)) {
        const QStringList candidates = genreFallbackCandidates(e.genre);
        for (const QString &candidate : candidates) {
            if (candidate == e.genre) {
                continue;
            }
            if (runUpdateWithGenre(candidate)) {
                return true;
            }
        }
    }

    QMessageBox::critical(this, "Erreur DB",
                          "Mise à jour impossible :\n" + lastErr);
    return false;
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
//  Columns: ID | Nom | Prénom | Rôle | Salaire | Âge | Genre | État | Tél | Ops
// ═════════════════════════════════════════════════════════════
void EmployePages::setupEmployeeTable()
{
    ui->employeeTable->setColumnCount(10);
    ui->employeeTable->setHorizontalHeaderLabels({
        "ID", "Nom", "Prénom", "Rôle", "Salaire (TND)", "Âge", "Genre", "État", "Téléphone", "Opérations"
    });

    ui->employeeTable->horizontalHeader()->setStretchLastSection(false);
    ui->employeeTable->verticalHeader()->setVisible(false);
    ui->employeeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->employeeTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->employeeTable->setAlternatingRowColors(true);
    ui->employeeTable->setShowGrid(true);
    ui->employeeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->employeeTable->setFocusPolicy(Qt::NoFocus);
    ui->employeeTable->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    ui->employeeTable->horizontalHeader()->setMinimumSectionSize(70);
    ui->employeeTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);

    // Fixed columns – sized for readability and full action icons.
    ui->employeeTable->setColumnWidth(0, 60);   // ID
    ui->employeeTable->setColumnWidth(3, 120);  // Rôle
    ui->employeeTable->setColumnWidth(4, 130);  // Salaire
    ui->employeeTable->setColumnWidth(5, 75);   // Âge
    ui->employeeTable->setColumnWidth(6, 95);   // Genre
    ui->employeeTable->setColumnWidth(7, 90);   // État
    ui->employeeTable->setColumnWidth(8, 135);  // Téléphone
    ui->employeeTable->setColumnWidth(9, 170);  // Opérations

    // Nom & Prénom stretch to fill remaining space.
    ui->employeeTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->employeeTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->employeeTable->horizontalHeader()->setSectionResizeMode(9, QHeaderView::Fixed);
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
    ui->employeeTable->setRowHeight(row, 64);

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
    ui->employeeTable->setItem(row, 5, mkItem(e.age > 0 ? QString::number(e.age) : "-"));
    ui->employeeTable->setItem(row, 6, mkItem(e.genre.isEmpty() ? "-" : e.genre));

    // État with color
    QTableWidgetItem *etatItem = mkItem(e.etat);
    if (e.etat.toLower() == "actif")
        etatItem->setForeground(QColor("#27ae60"));
    else
        etatItem->setForeground(QColor("#c0392b"));
    ui->employeeTable->setItem(row, 7, etatItem);

    ui->employeeTable->setItem(row, 8, mkItem(e.telephone));

    // ── Action buttons ─────────────────────────────────────
    QWidget *cell = new QWidget();
    cell->setStyleSheet("background:transparent;");
    QHBoxLayout *lay = new QHBoxLayout(cell);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(10);
    lay->setAlignment(Qt::AlignCenter);

    QSize buttonSize(46, 46);

    QPushButton *btnEdit = new QPushButton();
    QPixmap updatePixmap(":/images/update.png");
    btnEdit->setIcon(QIcon(updatePixmap.scaled(buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
    btnEdit->setIconSize(buttonSize);
    btnEdit->setFixedSize(buttonSize);
    btnEdit->setFlat(true);
    btnEdit->setStyleSheet("QPushButton { background: transparent; border: none; }");
    btnEdit->setCursor(Qt::PointingHandCursor);
    btnEdit->setToolTip("Modifier");
    btnEdit->setVisible(m_isAdmin);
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
    btnDel->setVisible(m_isAdmin);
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
    ui->employeeTable->setCellWidget(row, 9, cell);
}

// ═════════════════════════════════════════════════════════════
//  FORM HELPERS
//  Widget → Column mapping (layout built in constructor):
//    inputCin        → NOM
//    inputFirstName  → PRENOM
//    inputLastName   → MOT_DE_PASSE
//    m_salaryInput   → SALAIRE
//    inputAge        → AGE
//    inputPhone      → TELEPHONE
//    inputEnrollment → ID_MISSION
//    inputEmail      → EMAIL
//    inputType       → ROLE  (combo)
//    inputGender     → GENRE (combo)
//    m_etatCombo     → ETAT  (combo)
//    inputProgress   → PHOTO_PATH
// ═════════════════════════════════════════════════════════════
void EmployePages::setAddMode()
{
    editingId = -1;
    ui->formTitle->setText("Ajouter un Employé");
    ui->btnConfirmAdd->setVisible(m_isAdmin);
    ui->btnConfirmUpdate->setVisible(false);
    clearForm();
}

void EmployePages::setUpdateMode()
{
    ui->formTitle->setText("Modifier l'Employé");
    ui->btnConfirmAdd->setVisible(false);
    ui->btnConfirmUpdate->setVisible(m_isAdmin);
}

void EmployePages::clearForm()
{
    ui->inputCin->clear();           // NOM
    ui->inputFirstName->clear();     // PRENOM
    ui->inputLastName->clear();      // MOT_DE_PASSE
    if (m_salaryInput) m_salaryInput->clear(); // SALAIRE
    ui->inputAge->clear();           // AGE
    ui->inputPhone->clear();         // TELEPHONE
    ui->inputEnrollment->clear();    // ID_MISSION
    ui->inputEmail->clear();         // EMAIL
    ui->inputProgress->clear();      // PHOTO_PATH
    ui->inputType->setCurrentIndex(0);
    ui->inputGender->setCurrentIndex(0);
    if (m_etatCombo) m_etatCombo->setCurrentIndex(0);

    resetField(ui->inputCin);
    resetField(ui->inputFirstName);
    resetField(ui->inputLastName);
    if (m_salaryInput) resetField(m_salaryInput);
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
    if (m_salaryInput) m_salaryInput->setText(QString::number(e.salaire, 'f', 2));
    ui->inputAge->setText(e.age > 0 ? QString::number(e.age) : "");
    ui->inputPhone->setText(e.telephone);
    ui->inputEnrollment->setText(e.idMission > 0 ? QString::number(e.idMission) : "");
    ui->inputEmail->setText(e.email);
    ui->inputProgress->setText(e.photoPath);
    ui->inputType->setCurrentText(e.role);
    if (e.genre.isEmpty()) {
        ui->inputGender->setCurrentIndex(0);
    } else {
        ui->inputGender->setCurrentText(e.genre);
    }
    if (m_etatCombo) m_etatCombo->setCurrentText(e.etat);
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
    double sal = m_salaryInput ? m_salaryInput->text().trimmed().toDouble(&salOk) : 0.0;
    if (!salOk || sal < 0 || sal > 99999.99) {
        if (m_salaryInput) markFieldError(m_salaryInput);
        errors << "• Salaire invalide (nombre positif, ex: 1500.00).";
        valid = false;
    } else if (m_salaryInput) { markFieldOk(m_salaryInput); }
    out.salaire = salOk ? sal : 0.0;

    // AGE – required positive integer
    bool ageOk = false;
    int age = ui->inputAge->text().trimmed().toInt(&ageOk);
    if (!ageOk || age < 18 || age > 80) {
        markFieldError(ui->inputAge);
        errors << "• Âge invalide (entre 18 et 80).";
        valid = false;
    } else {
        markFieldOk(ui->inputAge);
    }
    out.age = ageOk ? age : 0;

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
    out.genre = ui->inputGender->currentText();
    out.etat = m_etatCombo ? m_etatCombo->currentText() : "Actif";
    out.photoPath = ui->inputProgress->toPlainText().trimmed();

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
    if (!m_isAdmin) {
        QMessageBox::warning(this, "Acces refuse",
                             "Seuls les administrateurs peuvent modifier un employe.");
        return;
    }

    if (!employees.contains(employeeId)) return;
    editingId = employeeId;
    setUpdateMode();
    populateForm(employees[employeeId]);
    showFormPage();
}

void EmployePages::onDeleteEmployee(int employeeId)
{
    if (!m_isAdmin) {
        QMessageBox::warning(this, "Acces refuse",
                             "Seuls les administrateurs peuvent supprimer un employe.");
        return;
    }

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
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Sélectionner une photo",
        QString(),
        "Images (*.png *.jpg *.jpeg *.bmp *.webp)");

    if (filePath.isEmpty()) {
        return;
    }

    ui->inputProgress->setPlainText(QDir::toNativeSeparators(filePath));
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
    printer.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);

    auto esc = [](const QString &value) {
        return value.toHtmlEscaped();
    };

    const int total = employees.size();
    int actifs = 0;
    for (const auto &e : employees) {
        if (e.etat.toLower() == "actif") {
            ++actifs;
        }
    }

    QString html;
    html += "<html><head><meta charset='utf-8'>";
    html += "<style>";
    html += "body { font-family:'Segoe UI', Arial, sans-serif; color:#1f2937; }";
    html += ".title { color:#8e944e; font-size:28px; font-weight:800; margin:0 0 6px 0; }";
    html += ".subtitle { font-size:12px; color:#6b7280; margin:0 0 14px 0; }";
    html += ".summary { border:1px solid #d8dde3; border-radius:10px; padding:12px 14px; background:#fafafa; margin-bottom:16px; }";
    html += ".summary span { display:inline-block; margin-right:22px; font-size:12px; }";
    html += "table { width:100%; border-collapse:collapse; table-layout:fixed; }";
    html += "th { background:#8e944e; color:#fff; text-align:left; font-size:12px; padding:10px 8px; }";
    html += "td { font-size:11px; padding:10px 8px; border-bottom:1px solid #e5e7eb; vertical-align:top; word-wrap:break-word; line-height:1.25; }";
    html += "tr:nth-child(even) td { background:#f7f8fa; }";
    html += ".center { text-align:center; }";
    html += ".right { text-align:right; }";
    html += ".active { color:#1f8f4b; font-weight:700; }";
    html += ".inactive { color:#b42318; font-weight:700; }";
    html += "</style></head><body>";
    html += "<div class='title'>Liste des Employés - Smart Waste App</div>";
    html += "<div class='subtitle'>Généré le : " + esc(QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm")) + "</div>";
    html += QString("<div class='summary'><span><b>Total :</b> %1</span><span><b>Actifs :</b> %2</span><span><b>Inactifs :</b> %3</span></div>")
                .arg(total)
                .arg(actifs)
                .arg(total - actifs);

    html += "<table>";
    html += "<thead><tr>";
    html += "<th style='width:6%;'>ID</th>";
    html += "<th style='width:14%;'>Nom</th>";
    html += "<th style='width:14%;'>Prénom</th>";
    html += "<th style='width:10%;'>Rôle</th>";
    html += "<th style='width:12%;'>Salaire</th>";
    html += "<th style='width:10%;'>État</th>";
    html += "<th style='width:13%;'>Téléphone</th>";
    html += "<th style='width:8%;'>Mission</th>";
    html += "<th style='width:13%;'>Email</th>";
    html += "</tr></thead><tbody>";

    for (auto it = employees.constBegin(); it != employees.constEnd(); ++it) {
        const Employe &e = it.value();
        const QString stateClass = (e.etat.toLower() == "actif") ? "active" : "inactive";
        html += "<tr>";
        html += "<td class='center'>" + QString::number(e.id) + "</td>";
        html += "<td>" + esc(e.nom) + "</td>";
        html += "<td>" + esc(e.prenom) + "</td>";
        html += "<td>" + esc(e.role) + "</td>";
        html += "<td class='right'>" + QString::number(e.salaire, 'f', 2) + "</td>";
        html += "<td class='" + stateClass + "'>" + esc(e.etat) + "</td>";
        html += "<td>" + esc(e.telephone) + "</td>";
        html += "<td class='center'>" + (e.idMission > 0 ? QString::number(e.idMission) : "-") + "</td>";
        html += "<td>" + esc(e.email) + "</td>";
        html += "</tr>";
    }

    html += "</tbody></table></body></html>";

    QTextDocument doc;
    doc.setHtml(html);
    const QSizeF pageSize = printer.pageLayout().paintRect(QPageLayout::Point).size();
    doc.setPageSize(pageSize);
    doc.setDefaultFont(QFont("Segoe UI", 11));
    doc.print(&printer);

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
    out << "ID,Nom,Prénom,Téléphone,Salaire,État,Rôle,ID Mission,Email,Age,Genre,PhotoPath\n";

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
            << (e.idMission > 0 ? QString::number(e.idMission) : "") << ","
            << esc(e.email)            << ","
            << (e.age > 0 ? QString::number(e.age) : "") << ","
            << esc(e.genre)            << ","
            << esc(e.photoPath)        << "\n";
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
