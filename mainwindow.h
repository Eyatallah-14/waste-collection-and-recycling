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

#include "vehicule.h"
#include "emaildialog.h"
#include "geminiapi.h"

class EmployePages;
class ZonePages;
class GestionPoubellePage;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Mission
{
public:
    Mission(int id = 0, const QString& date = "", const QString& heureDebut = "",
            const QString& heureFin = "", const QString& statutZone = "",
            const QString& listeEmployes = "")
        : m_id(id), m_date(date), m_heureDebut(heureDebut),
          m_heureFin(heureFin), m_statutZone(statutZone), m_listeEmployes(listeEmployes) {}

    int     id()            const { return m_id; }
    QString date()          const { return m_date; }
    QString heureDebut()    const { return m_heureDebut; }
    QString heureFin()      const { return m_heureFin; }
    QString statutZone()    const { return m_statutZone; }
    QString listeEmployes() const { return m_listeEmployes; }

    void setDate(const QString& d)          { m_date = d; }
    void setHeureDebut(const QString& hd)   { m_heureDebut = hd; }
    void setHeureFin(const QString& hf)     { m_heureFin = hf; }
    void setStatutZone(const QString& sz)   { m_statutZone = sz; }
    void setListeEmployes(const QString& le){ m_listeEmployes = le; }

private:
    int m_id; QString m_date, m_heureDebut, m_heureFin, m_statutZone, m_listeEmployes;
};

class ImageButtonHoverFilter : public QObject
{
    Q_OBJECT
public:
    ImageButtonHoverFilter(QPushButton *button, const QString &normalIcon,
                           const QString &hoverIcon, const QString &clickedIcon, QSize iconSize)
        : QObject(button), btn(button), normalIconPath(normalIcon),
          hoverIconPath(hoverIcon), clickedIconPath(clickedIcon), size(iconSize)
    { btn->installEventFilter(this); }
protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (obj == btn) {
            if (event->type() == QEvent::MouseButtonPress) {
                btn->setIcon(QIcon(QPixmap(clickedIconPath).scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation))); btn->setIconSize(size); return false;
            } else if (event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::Enter) {
                btn->setIcon(QIcon(QPixmap(hoverIconPath).scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation))); btn->setIconSize(size); return event->type() == QEvent::Enter;
            } else if (event->type() == QEvent::Leave) {
                btn->setIcon(QIcon(QPixmap(normalIconPath).scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation))); btn->setIconSize(size); return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }
private:
    QPushButton *btn; QString normalIconPath, hoverIconPath, clickedIconPath; QSize size;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
private slots:
    void on_pushButton_clicked();
    void on_pushButton_5_clicked();
    void on_pushButton_6_clicked();
    void on_pushButton_7_clicked();
    void on_pushButton_8_clicked();
    void on_pushButton_9_clicked();
    void onAddVehiculeClicked();
    void onUpdateVehiculeClicked();
    void onDeleteVehiculeClicked();
    void onSendEmailClicked();
    void onStatsClicked();
    void onExportPDFClicked();
    void onChatbotClicked();
    void onSaveVehiculeForm();
    void onCancelForm();
    void onApplySearch();
    void onApplySort();
    void onAddMissionClicked();
    void onUpdateMissionClicked();
    void onDeleteMissionClicked();
    void onSaveMissionForm();
    void onCancelMissionForm();
    void onCloseMissionForm();
    void on_btnSearchMission_clicked();
    void on_btnApplySortGroup_clicked();
    void on_btnEstimerFin_clicked();
    void drawMissionsChart();
    void onChatSendClicked();
    void onChatResponseReceived(const QString &response);
    void onChatErrorOccurred(const QString &error);
private:
    Ui::MainWindow *ui;
    EmployePages *employePages;
    ZonePages *zonePages;
    GestionPoubellePage *poubellePages;
    GeminiApi *geminiApi;

    void addVehiculeRowWithButtons(int row, const Vehicule& vehicule);
    void loadVehicules();
    void refreshVehiculeTable();
    void setupVehiculeTableHeaders();
    void showVehiculeStats();
    void exportVehiculesToPDF();
    void addMissionRowWithButtons(int row, const Mission& mission);
    void loadMissions();
    void refreshMissionsTable();
    void setupMissionsTableHeaders();

    QPixmap originalLogoPixmap;

    enum PageType { PAGE_MISSIONS, PAGE_ZONES, PAGE_POUBELLE, PAGE_EMPLOYE,
                    PAGE_VEHICULE, PAGE_ADD_VEHICULE, PAGE_STATS, PAGE_CHATBOT, PAGE_ADD_MISSION };
    PageType currentPage;

    void clearAllPages();
    void showMissionsPage();
    void showZonesPage();
    void showPoubellePage();
    void showEmployePage();
    void showVehiculePage();
    void showAddVehiculePage();
    void showChatbotPage();
    void showAddMissionPage();
    void showStatsPage();
    void drawStatsChart();

    QList<Vehicule> vehicules;
    QList<Vehicule> allVehicules;
    int editingVehiculeId;
    QList<Mission> missions;
    int nextMissionId;
    int editingMissionId;
    bool chatWaitingForResponse;
    void appendChatMessage(const QString &sender, const QString &message, const QString &color);
};

#endif // MAINWINDOW_H
