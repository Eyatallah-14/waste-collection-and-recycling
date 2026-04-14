#ifndef EMPLOYEPAGES_H
#define EMPLOYEPAGES_H

#include <QWidget>
#include <QMap>

namespace Ui {
class EmployePages;
}

// ─── Mirrors real Oracle table LOUAY.EMPLOYE exactly ──────────
struct Employe {
    int     id;          // ID_EMPLOYE  (PK, auto via trigger)
    QString nom;         // NOM
    QString prenom;      // PRENOM
    QString motDePasse;  // MOT_DE_PASSE
    QString telephone;   // TELEPHONE
    double  salaire;     // SALAIRE
    QString etat;        // ETAT        (Actif / Inactif)
    QString role;        // ROLE
    int     idMission;   // ID_MISSION  (FK – 0 = none / NULL)
    QString email;       // EMAIL
};

class EmployePages : public QWidget
{
    Q_OBJECT

public:
    explicit EmployePages(QWidget *parent = nullptr);
    ~EmployePages();

private slots:
    // Navigation
    void showListPage();
    void showFormPage();
    void showStatsPage();

    // CRUD
    void onConfirmAdd();
    void onConfirmUpdate();
    void onDeleteEmployee(int employeeId);
    void onEditEmployee(int employeeId);

    // Search / Sort / Filter
    void onSearchTextChanged(const QString &text);
    void onSortChanged(int index);
    void openFilterDialog();

    // Export
    void exportPDF();
    void exportCSV();

    // Keep upload slot (wired to UI button)
    void uploadImage();

private:
    Ui::EmployePages *ui;

    QMap<int, Employe> employees;   // id → Employe (in-memory cache)
    int editingId = -1;             // -1 = Add mode

    // ── DB helpers ────────────────────────────────────────
    void loadFromDB();
    bool addToDB(const Employe &e);
    bool updateInDB(const Employe &e);
    bool deleteFromDB(int id);

    // ── Table helpers ─────────────────────────────────────
    void setupEmployeeTable();
    void refreshTable(const QMap<int, Employe> &data);
    void addRowToTable(int row, const Employe &e);

    // ── Form helpers ──────────────────────────────────────
    bool validateForm(Employe &out);
    void clearForm();
    void populateForm(const Employe &e);
    void setAddMode();
    void setUpdateMode();

    // ── Charts ────────────────────────────────────────────
    void setupCharts();
    void refreshStats();
};

#endif // EMPLOYEPAGES_H
