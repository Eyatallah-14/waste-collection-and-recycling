#pragma once

#include <QWidget>
#include <QStackedWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QScrollArea>
#include <QPainter>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QMap>

// ─────────────────────────────────────────────
//  Structure Zone
// ─────────────────────────────────────────────
struct Zone {
    int     id_zone    = 0;
    QString nom;
    QString adresse;
    double  superficie = 0.0;
    QString typeZone;
};

// ─────────────────────────────────────────────
//  Géocodeur Nominatim (OpenStreetMap) — asynchrone
//  Cache les résultats en mémoire pour éviter les appels répétés
// ─────────────────────────────────────────────
class GeocoderNominatim : public QObject
{
    Q_OBJECT
public:
    explicit GeocoderNominatim(QObject *parent = nullptr);

    // Demande le géocodage d'une adresse + id unique
    void geocode(int zoneId, const QString &adresse, const QString &nom);

    // Vérifie si une adresse est déjà dans le cache
    bool hasResult(int zoneId) const;
    QPointF getResult(int zoneId) const;   // retourne (lat, lng) ou (0,0)

signals:
    void resultReady(int zoneId, double lat, double lng);
    void allDone();

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_nam;
    QMap<int, QPointF>     m_cache;      // zoneId → (lat, lng)
    QMap<QNetworkReply*, int> m_pending; // reply → zoneId
    int m_total   = 0;
    int m_done    = 0;
};

// ─────────────────────────────────────────────
//  Widget carte interactive QPainter (style Maps)
// ─────────────────────────────────────────────
class ZoneMapWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animPop READ animPop WRITE setAnimPop)

public:
    explicit ZoneMapWidget(QWidget *parent = nullptr);
    void setZones(const QList<Zone> &zones, const QString &typeFiltre = "");

    double animPop() const { return m_animPop; }
    void   setAnimPop(double v) { m_animPop = v; update(); }

signals:
    void zoneCliquee(const Zone &z);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *ev) override;
    void mouseMoveEvent(QMouseEvent *ev) override;
    void leaveEvent(QEvent *) override;
    void wheelEvent(QWheelEvent *ev) override;

private slots:
    void onGeoResult(int zoneId, double lat, double lng);
    void onGeoAllDone();

private:
    struct ZonePoint {
        Zone    zone;
        QPointF gps;        // (lat, lng) — peut être (0,0) si pas encore géocodé
        bool    geocoded = false;
    };
    QList<ZonePoint>  m_points;
    QList<Zone>       m_pendingZones;   // zones en attente de géocodage
    QString           m_pendingFilter;
    int    m_hovered  = -1;
    int    m_selected = -1;
    double m_animPop  = 1.0;
    bool   m_loading  = false;
    int    m_loadProgress = 0;
    int    m_loadTotal    = 0;

    double  m_zoom   = 12.0;
    QPointF m_center = {36.8190, 10.1658};

    GeocoderNominatim *m_geocoder = nullptr;

    // fallback GPS par mot-clé
    QPointF fallbackGps(const Zone &z) const;

    QColor  colorForType(const QString &type) const;
    QPointF gpsToScreen(double lat, double lng) const;
    int     hitTest(QPointF mouse) const;
    void    recalcCenter();

    void drawMapBackground(QPainter &p) const;
    void drawWater(QPainter &p) const;
    void drawRoads(QPainter &p) const;
    void drawPin(QPainter &p, QPointF center, QColor col,
                 const QString &letter, bool hovered, bool selected, double scale) const;
    void drawPopup(QPainter &p, int idx) const;
    void drawLegend(QPainter &p) const;
    void drawCompass(QPainter &p) const;
    void drawScale(QPainter &p) const;
    void drawLoadingOverlay(QPainter &p) const;
};

// ─────────────────────────────────────────────
//  Widget priorisation intelligente
// ─────────────────────────────────────────────
class PrioritisationWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PrioritisationWidget(QWidget *parent = nullptr);
    void setZones(const QList<Zone> &zones);

    struct ScoreDetail {
        int total     = 0;
        int typeScore = 0;  // /40
        int supScore  = 0;  // /35
        int densScore = 0;  // /25
    };

private:
    QTableWidget *m_table   = nullptr;
    QWidget      *m_summary = nullptr;

    ScoreDetail calculerScore(const Zone &z) const;
    QString     niveauPriorite(int score)   const;
    QColor      couleurPriorite(int score)  const;
    void        updateSummary(const QList<QPair<Zone,ScoreDetail>> &ranked);
    QWidget    *makeSummaryCard(const QString &label, int count, const QColor &col);
    QWidget    *makeScoreBar(int score, const QColor &col);
};

// ─────────────────────────────────────────────
//  Page principale ZonePages
// ─────────────────────────────────────────────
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
    void showPriorityPage();

    void ajouterZone();
    void modifierZone();
    void supprimerZone();

    void rechercherZone();
    void filtrerParType();
    void trierParNom();
    void trierParType();
    void trierColonne(int col);

    void exporterPDF();
    void exporterCSV();

    void rafraichirCarte();
    void rafraichirPriorisation();
    void onZoneCliquee(const Zone &z);

private:
    QPushButton    *btnListZones;
    QPushButton    *btnAddZone;
    QPushButton    *btnStatistics;
    QPushButton    *btnMap;
    QPushButton    *btnPriority;
    QStackedWidget *pagesStack;

    QWidget        *pageList;
    QTableWidget   *zoneTable;
    QLineEdit      *searchBox;
    QComboBox      *sortCombo;
    QPushButton    *btnSearch;
    QPushButton    *btnTriNom;
    QPushButton    *btnTriType;
    QPushButton    *btnExportPdf;
    QPushButton    *btnExportCsv;
    QLabel         *lblResultCount;
    int             sortColumn;
    bool            sortAscending;

    QWidget        *pageForm;
    QLabel         *formTitle;
    QLineEdit      *inputNom;
    QLineEdit      *inputAdresse;
    QDoubleSpinBox *inputSuperficie;
    QComboBox      *inputTypeZone;
    QPushButton    *btnConfirmAdd;
    QPushButton    *btnConfirmUpdate;
    int             currentEditId;

    QWidget        *pageStats;
    QWidget        *statsLeftContainer;
    QWidget        *statsRightContainer;

    QWidget        *pageMap;
    ZoneMapWidget  *mapWidget;
    QLabel         *mapInfoLabel;
    QComboBox      *mapFilterCombo;
    QLabel         *mapZoneDetail;

    QWidget              *pagePriority;
    PrioritisationWidget *prioWidget;
    QLabel               *prioInfoLabel;

    void setupZoneTable();
    void setupCharts();
    void chargerTable(const QList<Zone> &liste);
    void rafraichirTable();
    void ajouterLigneTable(const Zone &z, int row);

    void viderFormulaire();
    void remplirFormulaire(const Zone &z);
    bool validerFormulaire();
    bool validerReglesMetier(int excludeId = -1);

    double  getSuperficieMin(const QString &type);
    double  getSuperficieMax(const QString &type);
    QString getClassificationZone(double superficie);
    bool    nomExisteDeja(const QString &nom, int excludeId = -1);
    bool    adresseTypeExiste(const QString &adresse, const QString &type, int excludeId = -1);
    int     prochainIdZone();

    void dessinerEntetePDF(QPainter &p, int &y, double sX, double sY);
    void dessinerLignePDF(QPainter &p, int &y, const Zone &z,
                          double sX, double sY, bool grise);
};
