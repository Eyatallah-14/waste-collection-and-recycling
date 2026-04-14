#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QEvent>
#include <QPushButton>
#include <QIcon>
#include <QPixmap>
#include <QList>
#include <QCalendarWidget>
#include <QTimeEdit>
#include <QWidget>
#include <QMap>
#include <QRect>
#include <QDate>
#include <QPoint>
#include <QMouseEvent>
#include <QPaintEvent>

#include "vehicule.h"
#include "emaildialog.h"
#include "geminiapi.h"

class EmployePages;  // Forward declaration
class ZonePages;
class GestionPoubellePage;
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// Vehicule class is defined in vehicule.h (included above)

//==============================================================================
// MISSION CLASS
//==============================================================================
class Mission
{
public:
    Mission(int id = 0, const QString& date = "", const QString& heureDebut = "",
            const QString& heureFin = "", const QString& descMission = "",
            int idZone = 0, int idVehicule = 0)
        : m_id(id), m_date(date), m_heureDebut(heureDebut),
          m_heureFin(heureFin), m_descMission(descMission),
          m_idZone(idZone), m_idVehicule(idVehicule) {}

    int     id()          const { return m_id; }
    QString date()        const { return m_date; }
    QString heureDebut()  const { return m_heureDebut; }
    QString heureFin()    const { return m_heureFin; }
    QString descMission() const { return m_descMission; }
    int     idZone()      const { return m_idZone; }
    int     idVehicule()  const { return m_idVehicule; }

    void setDate(const QString& date)               { m_date = date; }
    void setHeureDebut(const QString& heureDebut)   { m_heureDebut = heureDebut; }
    void setHeureFin(const QString& heureFin)       { m_heureFin = heureFin; }
    void setDescMission(const QString& descMission) { m_descMission = descMission; }
    void setIdZone(int idZone)                      { m_idZone = idZone; }
    void setIdVehicule(int idVehicule)              { m_idVehicule = idVehicule; }

private:
    int     m_id;
    QString m_date;
    QString m_heureDebut;
    QString m_heureFin;
    QString m_descMission;
    int     m_idZone;
    int     m_idVehicule;
};

//==============================================================================
// MISSION CALENDAR WIDGET CLASS
//==============================================================================

class MissionCalendarWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MissionCalendarWidget(QWidget *parent = nullptr);
    void setMissions(const QList<Mission> &missions);

protected:
    void paintEvent(QPaintEvent *) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *) override;

private:
    QString dateKey(int y, int mo, int d) const;
    void drawTooltip(const QPoint &globalPos, const QString &date);

    int     m_year;
    int     m_month;
    QMap<QString, QList<Mission>> m_byDate;
    QMap<QString, QRect>          m_dayRects;
    QString                       m_hoveredDate;
    QRect                         m_prevBtn;
    QRect                         m_nextBtn;
};

//==============================================================================
// IMAGE BUTTON HOVER FILTER CLASS
//==============================================================================
class ImageButtonHoverFilter : public QObject
{
    Q_OBJECT
public:
    ImageButtonHoverFilter(QPushButton *button, const QString &normalIcon,
                           const QString &hoverIcon, const QString &clickedIcon,
                           QSize iconSize)
        : QObject(button), btn(button), normalIconPath(normalIcon),
          hoverIconPath(hoverIcon), clickedIconPath(clickedIcon), size(iconSize)
    {
        btn->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject *obj, QEvent *event) override
    {
        if (obj == btn) {
            if (event->type() == QEvent::MouseButtonPress) {
                QPixmap clickedPixmap(clickedIconPath);
                clickedPixmap = clickedPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                btn->setIcon(QIcon(clickedPixmap));
                btn->setIconSize(size);
                return false;
            } else if (event->type() == QEvent::MouseButtonRelease) {
                QPixmap hoverPixmap(hoverIconPath);
                hoverPixmap = hoverPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                btn->setIcon(QIcon(hoverPixmap));
                btn->setIconSize(size);
                return false;
            } else if (event->type() == QEvent::Enter) {
                QPixmap hoverPixmap(hoverIconPath);
                hoverPixmap = hoverPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                btn->setIcon(QIcon(hoverPixmap));
                btn->setIconSize(size);
                return true;
            } else if (event->type() == QEvent::Leave) {
                QPixmap normalPixmap(normalIconPath);
                normalPixmap = normalPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                btn->setIcon(QIcon(normalPixmap));
                btn->setIconSize(size);
                return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }

private:
    QPushButton *btn;
    QString normalIconPath;
    QString hoverIconPath;
    QString clickedIconPath;
    QSize size;
};

//==============================================================================
// MAIN WINDOW CLASS
//==============================================================================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    // Navigation slots
    void on_pushButton_clicked();      // Sidebar toggle animation
    void on_pushButton_5_clicked();    // Zone navigation
    void on_pushButton_6_clicked();    // Poubelle navigation
    void on_pushButton_7_clicked();    // Employe navigation
    void on_pushButton_8_clicked();    // Missions navigation
    void on_pushButton_9_clicked();    // Vehicule navigation

    // Vehicule page actions
    void onAddVehiculeClicked();
    void onUpdateVehiculeClicked();
    void onDeleteVehiculeClicked();
    void onSendEmailClicked();

    // Vehicule page buttons
    void onStatsClicked();
    void onExportPDFClicked();
    void onChatbotClicked();

    // Form actions
    void onSaveVehiculeForm();
    void onCancelForm();
    void onApplySearch();
    void onApplySort();
    void onBackToVehiculeList();

    // Chatbot slots
    void onChatSendClicked();
    void onChatResponseReceived(const QString &response);
    void onChatErrorOccurred(const QString &error);

    // Missions page actions
    void onAddMissionClicked();
    void onUpdateMissionClicked();
    void onDeleteMissionClicked();
    void onSaveMissionForm();
    void onCancelMissionForm();
    void onCloseMissionForm();
    void on_btnSearchMission_clicked();
    void on_btnApplySortGroup_clicked();
    void on_btnEstimerFin_clicked();
    void onMissionStatsClicked();

private:
    Ui::MainWindow *ui;
    EmployePages *employePages;
    ZonePages *zonePages;
    GestionPoubellePage *poubellePages;
    GeminiApi *geminiApi;

    // Vehicule related
    void addVehiculeRowWithButtons(int row, const Vehicule& vehicule);
    void loadVehicules();
    void refreshVehiculeTable();
    void setupVehiculeTableHeaders();
    void searchVehicules(const QString& searchText);
    void sortVehicules(const QString& criteria);
    void showVehiculeStats();
    void exportVehiculesToPDF();

    // Missions related
    void addMissionRowWithButtons(int row, const Mission& mission);
    void loadMissions();
    void refreshMissionsTable();
    void setupMissionsTableHeaders();

    QPixmap originalLogoPixmap;

    // Page management
    enum PageType {
        PAGE_MISSIONS,
        PAGE_ZONES,
        PAGE_POUBELLE,
        PAGE_EMPLOYE,
        PAGE_VEHICULE,
        PAGE_ADD_VEHICULE,
        PAGE_STATS,
        PAGE_CHATBOT,
        PAGE_ADD_MISSION,
        PAGE_MISSION_STATS
    };

    PageType currentPage;

    // Vehicules data
    QList<Vehicule> vehicules;
    QList<Vehicule> allVehicules;  // Copie de sauvegarde pour restauration
    int nextVehiculeId;
    int editingVehiculeId;  // Pour savoir quel véhicule on modifie

    // Missions data
    QList<Mission> missions;
    int nextMissionId;
    int editingMissionId;  // Pour savoir quelle mission on modifie

    // Chatbot state
    bool chatWaitingForResponse;
    void appendChatMessage(const QString &sender, const QString &message, const QString &color);

    MissionCalendarWidget *missionCalendar = nullptr;

    // Page management functions
    void clearAllPages();
    void showMissionsPage();
    void showZonesPage();
    void showPoubellePage();
    void showEmployePage();
    void showVehiculePage();
    void showAddVehiculePage();
    void showStatsPage();
    void showChatbotPage();
    void showAddMissionPage();
    void showMissionStatsPage();
    void setupMissionCharts();

    // Chart related
    void drawStatsChart();
};

#endif // MAINWINDOW_H
