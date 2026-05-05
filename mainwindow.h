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
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextEdit>

#include "vehicule.h"
#include "emaildialog.h"
#include "geminiapi.h"
#include "parkingpages.h"

class EmployePages;
class ZonePages;
class GestionPoubellePage;
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Mission {
public:
    Mission(int id=0,const QString&date="",const QString&heureDebut="",
            const QString&heureFin="",const QString&descMission="",
            int idZone=0,int idVehicule=0)
        :m_id(id),m_date(date),m_heureDebut(heureDebut),
         m_heureFin(heureFin),m_descMission(descMission),
         m_idZone(idZone),m_idVehicule(idVehicule){}
    int     id()          const{return m_id;}
    QString date()        const{return m_date;}
    QString heureDebut()  const{return m_heureDebut;}
    QString heureFin()    const{return m_heureFin;}
    QString descMission() const{return m_descMission;}
    int     idZone()      const{return m_idZone;}
    int     idVehicule()  const{return m_idVehicule;}
    void setDate(const QString&d){m_date=d;}
    void setHeureDebut(const QString&h){m_heureDebut=h;}
    void setHeureFin(const QString&h){m_heureFin=h;}
    void setDescMission(const QString&d){m_descMission=d;}
    void setIdZone(int z){m_idZone=z;}
    void setIdVehicule(int v){m_idVehicule=v;}
private:
    int m_id;QString m_date,m_heureDebut,m_heureFin,m_descMission;int m_idZone,m_idVehicule;
};

class MissionCalendarWidget:public QWidget{
    Q_OBJECT
public:
    explicit MissionCalendarWidget(QWidget*parent=nullptr);
    void setMissions(const QList<Mission>&missions);
protected:
    void paintEvent(QPaintEvent*)override;
    void mouseMoveEvent(QMouseEvent*event)override;
    void mousePressEvent(QMouseEvent*event)override;
    void leaveEvent(QEvent*)override;
private:
    QString dateKey(int y,int mo,int d)const;
    void drawTooltip(const QPoint&globalPos,const QString&date);
    int m_year,m_month;
    QMap<QString,QList<Mission>>m_byDate;
    QMap<QString,QRect>m_dayRects;
    QString m_hoveredDate;
    QRect m_prevBtn,m_nextBtn;
};

class ImageButtonHoverFilter:public QObject{
    Q_OBJECT
public:
    ImageButtonHoverFilter(QPushButton*button,const QString&normalIcon,const QString&hoverIcon,const QString&clickedIcon,QSize iconSize)
        :QObject(button),btn(button),normalIconPath(normalIcon),hoverIconPath(hoverIcon),clickedIconPath(clickedIcon),size(iconSize){btn->installEventFilter(this);}
protected:
    bool eventFilter(QObject*obj,QEvent*event)override{
        if(obj==btn){
            if(event->type()==QEvent::MouseButtonPress){QPixmap p(clickedIconPath);p=p.scaled(size,Qt::KeepAspectRatio,Qt::SmoothTransformation);btn->setIcon(QIcon(p));btn->setIconSize(size);return false;}
            else if(event->type()==QEvent::MouseButtonRelease){QPixmap p(hoverIconPath);p=p.scaled(size,Qt::KeepAspectRatio,Qt::SmoothTransformation);btn->setIcon(QIcon(p));btn->setIconSize(size);return false;}
            else if(event->type()==QEvent::Enter){QPixmap p(hoverIconPath);p=p.scaled(size,Qt::KeepAspectRatio,Qt::SmoothTransformation);btn->setIcon(QIcon(p));btn->setIconSize(size);return true;}
            else if(event->type()==QEvent::Leave){QPixmap p(normalIconPath);p=p.scaled(size,Qt::KeepAspectRatio,Qt::SmoothTransformation);btn->setIcon(QIcon(p));btn->setIconSize(size);return true;}
        }
        return QObject::eventFilter(obj,event);
    }
private:
    QPushButton*btn;QString normalIconPath,hoverIconPath,clickedIconPath;QSize size;
};

class MainWindow:public QMainWindow{
    Q_OBJECT
public:
    MainWindow(QWidget*parent=nullptr);
    ~MainWindow();
    void setAdminPrivileges(bool isAdmin);
protected:
    bool eventFilter(QObject*obj,QEvent*event)override;
private slots:
    void on_pushButton_clicked();
    void on_pushButton_5_clicked();
    void on_pushButton_6_clicked();
    void on_pushButton_7_clicked();
    void on_pushButton_8_clicked();
    void on_pushButton_9_clicked();
    void on_pushButton_10_clicked();  // PARKING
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
    void onBackToVehiculeList();
    void onChatSendClicked();
    void onChatResponseReceived(const QString&response);
    void onChatErrorOccurred(const QString&error);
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
    Ui::MainWindow*ui;
    EmployePages*employePages;
    ZonePages*zonePages;
    GestionPoubellePage*poubellePages;
    GeminiApi*geminiApi;
    ParkingPages*parkingPages;  // PARKING
    QNetworkAccessManager *m_nam = nullptr;
    void addVehiculeRowWithButtons(int row,const Vehicule&vehicule);
    void loadVehicules();
    void refreshVehiculeTable();
    void setupVehiculeTableHeaders();
    void searchVehicules(const QString&searchText);
    void sortVehicules(const QString&criteria);
    void showVehiculeStats();
    void exportVehiculesToPDF();
    void addMissionRowWithButtons(int row,const Mission&mission);
    void loadMissions();
    void refreshMissionsTable();
    void setupMissionsTableHeaders();
    QPixmap originalLogoPixmap;
    enum PageType{
        PAGE_MISSIONS,PAGE_ZONES,PAGE_POUBELLE,PAGE_EMPLOYE,
        PAGE_VEHICULE,PAGE_ADD_VEHICULE,PAGE_STATS,PAGE_CHATBOT,
        PAGE_ADD_MISSION,PAGE_MISSION_STATS,PAGE_PARKING
    };
    PageType currentPage;
    QList<Vehicule>vehicules,allVehicules;
    int nextVehiculeId,editingVehiculeId;
    QList<Mission>missions;
    int nextMissionId,editingMissionId;
    bool m_isAdmin = true;
    bool chatWaitingForResponse;
    void appendChatMessage(const QString&sender,const QString&message,const QString&color);
    MissionCalendarWidget*missionCalendar=nullptr;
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
    void showParkingPage();   // PARKING
    void drawStatsChart();
};

#endif
