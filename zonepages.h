#ifndef ZONEPAGES_H
#define ZONEPAGES_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct Zone {
    int     id_zone;
    QString nom;
    QString adresse;
    double  superficie;
    QString typeZone;
};

class ZonePages : public QWidget
{
    Q_OBJECT

public:
    explicit ZonePages(QWidget *parent = nullptr);
    ~ZonePages();

private slots:
    void showListPage();
    void showFormPage();
    void showStatsPage();
    void showMapPage();
    void ajouterZone();
    void modifierZone();
    void supprimerZone();
    void rechercherZone();
    void filtrerParType();
    void trierColonne(int col);
    void trierParNom();
    void trierParType();
    void exporterPDF();
    void exporterCSV();

private:
    QPushButton    *btnListZones;
    QPushButton    *btnAddZone;
    QPushButton    *btnStatistics;
    QPushButton    *btnMap;

    QStackedWidget *pagesStack;
    QWidget        *pageList;
    QWidget        *pageForm;
    QWidget        *pageStats;
    QWidget        *pageMap;

    QLineEdit      *searchBox;
    QPushButton    *btnSearch;
    QComboBox      *sortCombo;
    QPushButton    *btnTriNom;
    QPushButton    *btnTriType;
    QPushButton    *btnExportPdf;
    QPushButton    *btnExportCsv;
    QTableWidget   *zoneTable;
    QLabel         *lblResultCount;

    QLabel         *formTitle;
    QLineEdit      *inputNom;
    QLineEdit      *inputAdresse;
    QDoubleSpinBox *inputSuperficie;
    QComboBox      *inputTypeZone;
    QPushButton    *btnConfirmAdd;
    QPushButton    *btnConfirmUpdate;

    QWidget        *statsLeftContainer;
    QWidget        *statsRightContainer;
    QLabel         *mapPlaceholder;

    int  currentEditId;
    int  sortColumn;
    bool sortAscending;

    void setupZoneTable();
    void setupCharts();
    void chargerTable(const QList<Zone> &liste);
    void rafraichirTable();
    void ajouterLigneTable(const Zone &z, int row);
    void viderFormulaire();
    void remplirFormulaire(const Zone &z);
    bool validerFormulaire();
    int  prochainIdZone();
    void dessinerEntetePDF(QPainter &p, int &y, double sX, double sY);
    void dessinerLignePDF(QPainter &p, int &y, const Zone &z, double sX, double sY, bool grise);
};

#endif // ZONEPAGES_H
