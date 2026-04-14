/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QDate>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTimeEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *logo;
    QFrame *line;
    QPushButton *pushButton;
    QPushButton *pushButton_7;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QPushButton *pushButton_9;
    QPushButton *pushButton_8;
    QLabel *employe_icon;
    QLabel *poubelle_icon;
    QLabel *zone_icon;
    QLabel *vehicule_icon;
    QLabel *missions_icon;
    QWidget *pageVehiculeList;
    QLabel *lblVehiculeTitle;
    QLineEdit *lineEditSearch;
    QPushButton *btnApplySearch;
    QComboBox *comboSortCriteria;
    QPushButton *btnApplySort;
    QPushButton *pushButton_2;
    QPushButton *btnStats;
    QPushButton *btnExportPDF;
    QTableWidget *tableWidget;
    QPushButton *btnChatbot;
    QWidget *pageAddVehicule;
    QWidget *formContainer;
    QLabel *lblFormTitle;
    QLabel *lblType;
    QComboBox *comboType;
    QLabel *lblCapacite;
    QDoubleSpinBox *spinCapacite;
    QLabel *lblEtat;
    QComboBox *comboEtat;
    QLabel *lblCarburant;
    QComboBox *comboCarburant;
    QPushButton *btnSaveVehicule;
    QPushButton *btnCancelForm;
    QWidget *pageStats;
    QLabel *lblStatsTitle;
    QLabel *lblCritereStats;
    QComboBox *comboStatsCritere;
    QPushButton *btnBackFromStats;
    QLabel *lblStatsChart;
    QWidget *pageChatbot;
    QLabel *bgChatbot;
    QWidget *chatbotContainer;
    QLabel *lblChatbotTitle;
    QLabel *lblChatbotQuestion;
    QTextEdit *textChatDisplay;
    QLineEdit *lineEditChatInput;
    QPushButton *btnSendChat;
    QPushButton *btnBackFromChatbot;
    QWidget *pageMissions;
    QLabel *bgMissions;
    QLabel *lblMissionsTitle;
    QLabel *missionsIconBig;
    QPushButton *btnAddMission;
    QLabel *lblSearchMission;
    QLineEdit *lineSearchMission;
    QPushButton *btnSearchMission;
    QCheckBox *checkSortByZone;
    QPushButton *btnApplySortGroup;
    QPushButton *btnMissionStats;
    QTableWidget *tableMissions;
    QWidget *pageMissionStats;
    QLabel *lblMissionStatsTitle;
    QPushButton *btnBackFromMissionStats;
    QWidget *missionStatsLeftContainer;
    QWidget *missionStatsRightContainer;
    QWidget *pageAddMission;
    QLabel *bgAddMission;
    QWidget *formCard;
    QLabel *lblMissionFormTitle;
    QPushButton *btnCloseForm;
    QLabel *lblDate;
    QCalendarWidget *calendarMission;
    QLabel *lblHeureDebut;
    QTimeEdit *timeEditDebut;
    QLabel *lblHeureFin;
    QTimeEdit *timeEditFin;
    QPushButton *btnEstimerFin;
    QLabel *lblDesc;
    QLineEdit *lineEditDesc;
    QLabel *lblIdZone;
    QComboBox *spinIdZone;
    QLabel *lblIdVehicule;
    QComboBox *spinIdVehicule;
    QPushButton *btnSaveMission;
    QPushButton *btnCancelMission;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1400, 850);
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: #fcf7f3;"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        logo = new QLabel(centralwidget);
        logo->setObjectName("logo");
        logo->setGeometry(QRect(0, 10, 241, 221));
        logo->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        logo->setScaledContents(true);
        line = new QFrame(centralwidget);
        line->setObjectName("line");
        line->setGeometry(QRect(220, -130, 4, 1100));
        line->setStyleSheet(QString::fromUtf8("background-color: #8f954f;\n"
"    min-width: 2px;\n"
"    max-width: 2px;"));
        line->setFrameShape(QFrame::Shape::VLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(70, 720, 84, 61));
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8e944e;\n"
"    border: 2px solid black;\n"
"    border-radius: 30px;\n"
"    color: white;\n"
"    font-size: 24pt;\n"
"    font-weight: bold;\n"
"    min-width: 80px;\n"
"    min-height: 50px;\n"
"    text-align: center;\n"
"    padding: 0px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #6d7339;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7339;\n"
"}"));
        pushButton_7 = new QPushButton(centralwidget);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setGeometry(QRect(10, 220, 211, 74));
        pushButton_7->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: transparent;\n"
"    border: 2px solid transparent;\n"
"    border-radius: 20px;\n"
"    color: #8e944e;\n"
"    font-size: 12pt;\n"
"    text-align: center;\n"
"    padding: 15px 20px;\n"
"    min-height: 40px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: green;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7389;\n"
"}"));
        pushButton_6 = new QPushButton(centralwidget);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setGeometry(QRect(10, 300, 211, 74));
        pushButton_6->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: transparent;\n"
"    border: 2px solid transparent;\n"
"    border-radius: 20px;\n"
"    color: #8e944e;\n"
"    font-size: 12pt;\n"
"    text-align: center;\n"
"    padding: 15px 20px;\n"
"    min-height: 40px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: green;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7389;\n"
"}"));
        pushButton_5 = new QPushButton(centralwidget);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setGeometry(QRect(10, 380, 211, 74));
        pushButton_5->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: transparent;\n"
"    border: 2px solid transparent;\n"
"    border-radius: 20px;\n"
"    color: #8e944e;\n"
"    font-size: 12pt;\n"
"    text-align: center;\n"
"    padding: 15px 20px;\n"
"    min-height: 40px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: green;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7389;\n"
"}"));
        pushButton_9 = new QPushButton(centralwidget);
        pushButton_9->setObjectName("pushButton_9");
        pushButton_9->setGeometry(QRect(10, 460, 211, 74));
        pushButton_9->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: transparent;\n"
"    border: 2px solid transparent;\n"
"    border-radius: 20px;\n"
"    color: #8e944e;\n"
"    font-size: 12pt;\n"
"    text-align: center;\n"
"    padding: 15px 20px;\n"
"    min-height: 40px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: green;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7389;\n"
"}"));
        pushButton_8 = new QPushButton(centralwidget);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setGeometry(QRect(10, 540, 211, 74));
        pushButton_8->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: transparent;\n"
"    border: 2px solid transparent;\n"
"    border-radius: 20px;\n"
"    color: #8e944e;\n"
"    font-size: 12pt;\n"
"    text-align: center;\n"
"    padding: 15px 20px;\n"
"    min-height: 40px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: green;\n"
"    color: white;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #6d7389;\n"
"}"));
        employe_icon = new QLabel(centralwidget);
        employe_icon->setObjectName("employe_icon");
        employe_icon->setGeometry(QRect(30, 240, 41, 41));
        employe_icon->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        employe_icon->setScaledContents(true);
        poubelle_icon = new QLabel(centralwidget);
        poubelle_icon->setObjectName("poubelle_icon");
        poubelle_icon->setGeometry(QRect(30, 310, 41, 41));
        poubelle_icon->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        poubelle_icon->setScaledContents(true);
        zone_icon = new QLabel(centralwidget);
        zone_icon->setObjectName("zone_icon");
        zone_icon->setGeometry(QRect(30, 400, 41, 41));
        zone_icon->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        zone_icon->setScaledContents(true);
        vehicule_icon = new QLabel(centralwidget);
        vehicule_icon->setObjectName("vehicule_icon");
        vehicule_icon->setGeometry(QRect(30, 480, 41, 41));
        vehicule_icon->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        vehicule_icon->setScaledContents(true);
        missions_icon = new QLabel(centralwidget);
        missions_icon->setObjectName("missions_icon");
        missions_icon->setGeometry(QRect(30, 560, 41, 41));
        missions_icon->setStyleSheet(QString::fromUtf8("background-color: transparent;"));
        missions_icon->setScaledContents(true);
        pageVehiculeList = new QWidget(centralwidget);
        pageVehiculeList->setObjectName("pageVehiculeList");
        pageVehiculeList->setGeometry(QRect(230, 0, 1170, 850));
        pageVehiculeList->setVisible(false);
        lblVehiculeTitle = new QLabel(pageVehiculeList);
        lblVehiculeTitle->setObjectName("lblVehiculeTitle");
        lblVehiculeTitle->setGeometry(QRect(20, 15, 600, 45));
        lblVehiculeTitle->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 20pt; font-weight: bold; background-color: transparent;"));
        lineEditSearch = new QLineEdit(pageVehiculeList);
        lineEditSearch->setObjectName("lineEditSearch");
        lineEditSearch->setGeometry(QRect(20, 70, 280, 40));
        lineEditSearch->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        btnApplySearch = new QPushButton(pageVehiculeList);
        btnApplySearch->setObjectName("btnApplySearch");
        btnApplySearch->setGeometry(QRect(310, 70, 50, 40));
        btnApplySearch->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 16pt; } QPushButton:hover { background-color: #6d7339; }"));
        comboSortCriteria = new QComboBox(pageVehiculeList);
        comboSortCriteria->setObjectName("comboSortCriteria");
        comboSortCriteria->setGeometry(QRect(380, 70, 160, 40));
        comboSortCriteria->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        btnApplySort = new QPushButton(pageVehiculeList);
        btnApplySort->setObjectName("btnApplySort");
        btnApplySort->setGeometry(QRect(550, 70, 50, 40));
        btnApplySort->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 16pt; } QPushButton:hover { background-color: #6d7339; }"));
        pushButton_2 = new QPushButton(pageVehiculeList);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(620, 70, 120, 40));
        pushButton_2->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 11pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; }"));
        btnStats = new QPushButton(pageVehiculeList);
        btnStats->setObjectName("btnStats");
        btnStats->setGeometry(QRect(750, 70, 130, 40));
        btnStats->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 11pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; }"));
        btnExportPDF = new QPushButton(pageVehiculeList);
        btnExportPDF->setObjectName("btnExportPDF");
        btnExportPDF->setGeometry(QRect(890, 70, 160, 40));
        btnExportPDF->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 11pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; }"));
        tableWidget = new QTableWidget(pageVehiculeList);
        if (tableWidget->columnCount() < 6)
            tableWidget->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableWidget->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(20, 130, 1130, 700));
        tableWidget->setStyleSheet(QString::fromUtf8("QTableWidget { background-color: white; border: 1px solid #ddd; border-radius: 8px; font-size: 11pt; } QHeaderView::section { background-color: #8e944e; color: white; padding: 8px; font-size: 11pt; font-weight: bold; border: none; } QTableWidget::item { padding: 8px; border-bottom: 1px solid #f0f0f0; } QTableWidget::item:selected { background-color: #e8ebb0; color: #333; }"));
        btnChatbot = new QPushButton(pageVehiculeList);
        btnChatbot->setObjectName("btnChatbot");
        btnChatbot->setGeometry(QRect(1080, 700, 70, 60));
        btnChatbot->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; border: 2px solid #6d7339; border-radius: 28px; color: white; font-size: 24pt; } QPushButton:hover { background-color: #6d7339; }"));
        pageAddVehicule = new QWidget(centralwidget);
        pageAddVehicule->setObjectName("pageAddVehicule");
        pageAddVehicule->setGeometry(QRect(230, 0, 1170, 850));
        pageAddVehicule->setVisible(false);
        pageAddVehicule->setStyleSheet(QString::fromUtf8("background-color: #fcf7f3;"));
        formContainer = new QWidget(pageAddVehicule);
        formContainer->setObjectName("formContainer");
        formContainer->setGeometry(QRect(285, 150, 600, 480));
        formContainer->setStyleSheet(QString::fromUtf8("QWidget#formContainer { background-color: #fcf7f3; border: 3px solid #8e944e; border-radius: 15px; }"));
        lblFormTitle = new QLabel(formContainer);
        lblFormTitle->setObjectName("lblFormTitle");
        lblFormTitle->setGeometry(QRect(20, 20, 560, 45));
        lblFormTitle->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 18pt; font-weight: bold; background-color: transparent; border: none;"));
        lblFormTitle->setAlignment(Qt::AlignmentFlag::AlignCenter);
        lblType = new QLabel(formContainer);
        lblType->setObjectName("lblType");
        lblType->setGeometry(QRect(40, 90, 150, 35));
        lblType->setStyleSheet(QString::fromUtf8("color: #555; font-size: 12pt; font-weight: bold; border: none;"));
        comboType = new QComboBox(formContainer);
        comboType->setObjectName("comboType");
        comboType->setGeometry(QRect(210, 87, 340, 40));
        comboType->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        lblCapacite = new QLabel(formContainer);
        lblCapacite->setObjectName("lblCapacite");
        lblCapacite->setGeometry(QRect(40, 150, 160, 35));
        lblCapacite->setStyleSheet(QString::fromUtf8("color: #555; font-size: 12pt; font-weight: bold; border: none;"));
        spinCapacite = new QDoubleSpinBox(formContainer);
        spinCapacite->setObjectName("spinCapacite");
        spinCapacite->setGeometry(QRect(210, 147, 220, 40));
        spinCapacite->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        spinCapacite->setMaximum(9999.000000000000000);
        spinCapacite->setSingleStep(0.500000000000000);
        lblEtat = new QLabel(formContainer);
        lblEtat->setObjectName("lblEtat");
        lblEtat->setGeometry(QRect(40, 210, 150, 35));
        lblEtat->setStyleSheet(QString::fromUtf8("color: #555; font-size: 12pt; font-weight: bold; border: none;"));
        comboEtat = new QComboBox(formContainer);
        comboEtat->setObjectName("comboEtat");
        comboEtat->setGeometry(QRect(210, 207, 340, 40));
        comboEtat->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        lblCarburant = new QLabel(formContainer);
        lblCarburant->setObjectName("lblCarburant");
        lblCarburant->setGeometry(QRect(40, 270, 150, 35));
        lblCarburant->setStyleSheet(QString::fromUtf8("color: #555; font-size: 12pt; font-weight: bold; border: none;"));
        comboCarburant = new QComboBox(formContainer);
        comboCarburant->setObjectName("comboCarburant");
        comboCarburant->setGeometry(QRect(210, 267, 340, 40));
        comboCarburant->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        btnSaveVehicule = new QPushButton(formContainer);
        btnSaveVehicule->setObjectName("btnSaveVehicule");
        btnSaveVehicule->setGeometry(QRect(130, 370, 160, 50));
        btnSaveVehicule->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; border: none; border-radius: 12px; color: white; font-size: 13pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; } QPushButton:pressed { background-color: #5a5f2d; }"));
        btnCancelForm = new QPushButton(formContainer);
        btnCancelForm->setObjectName("btnCancelForm");
        btnCancelForm->setGeometry(QRect(310, 370, 160, 50));
        btnCancelForm->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #999; border: none; border-radius: 12px; color: white; font-size: 13pt; font-weight: bold; } QPushButton:hover { background-color: #777; } QPushButton:pressed { background-color: #555; }"));
        pageStats = new QWidget(centralwidget);
        pageStats->setObjectName("pageStats");
        pageStats->setGeometry(QRect(230, 0, 1170, 850));
        pageStats->setVisible(false);
        lblStatsTitle = new QLabel(pageStats);
        lblStatsTitle->setObjectName("lblStatsTitle");
        lblStatsTitle->setGeometry(QRect(20, 15, 700, 45));
        lblStatsTitle->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 20pt; font-weight: bold; background-color: transparent;"));
        lblCritereStats = new QLabel(pageStats);
        lblCritereStats->setObjectName("lblCritereStats");
        lblCritereStats->setGeometry(QRect(20, 72, 140, 35));
        lblCritereStats->setStyleSheet(QString::fromUtf8("color: #555; font-size: 12pt; font-weight: bold; background-color: transparent;"));
        comboStatsCritere = new QComboBox(pageStats);
        comboStatsCritere->setObjectName("comboStatsCritere");
        comboStatsCritere->setGeometry(QRect(170, 68, 230, 42));
        comboStatsCritere->setStyleSheet(QString::fromUtf8("QComboBox { background-color: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px 10px; font-size: 12pt; color: #333; } QComboBox QAbstractItemView { background-color: white; border: 2px solid #8e944e; selection-background-color: #e8ebb0; }"));
        btnBackFromStats = new QPushButton(pageStats);
        btnBackFromStats->setObjectName("btnBackFromStats");
        btnBackFromStats->setGeometry(QRect(920, 68, 220, 42));
        btnBackFromStats->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: white; border-radius: 8px; font-size: 11pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; }"));
        lblStatsChart = new QLabel(pageStats);
        lblStatsChart->setObjectName("lblStatsChart");
        lblStatsChart->setGeometry(QRect(20, 120, 1130, 710));
        lblStatsChart->setStyleSheet(QString::fromUtf8("background-color: transparent; border: none;"));
        lblStatsChart->setAlignment(Qt::AlignmentFlag::AlignHCenter|Qt::AlignmentFlag::AlignTop);
        pageChatbot = new QWidget(centralwidget);
        pageChatbot->setObjectName("pageChatbot");
        pageChatbot->setGeometry(QRect(230, 0, 1170, 850));
        pageChatbot->setVisible(false);
        bgChatbot = new QLabel(pageChatbot);
        bgChatbot->setObjectName("bgChatbot");
        bgChatbot->setGeometry(QRect(100, 80, 950, 650));
        bgChatbot->setStyleSheet(QString::fromUtf8("background-color: #8e944e; border-radius: 15px;"));
        chatbotContainer = new QWidget(pageChatbot);
        chatbotContainer->setObjectName("chatbotContainer");
        chatbotContainer->setGeometry(QRect(120, 100, 910, 610));
        chatbotContainer->setStyleSheet(QString::fromUtf8("background-color: white; border-radius: 10px;"));
        lblChatbotTitle = new QLabel(chatbotContainer);
        lblChatbotTitle->setObjectName("lblChatbotTitle");
        lblChatbotTitle->setGeometry(QRect(0, 20, 910, 50));
        lblChatbotTitle->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 20pt; font-weight: bold; background-color: transparent;"));
        lblChatbotTitle->setAlignment(Qt::AlignCenter);
        lblChatbotQuestion = new QLabel(chatbotContainer);
        lblChatbotQuestion->setObjectName("lblChatbotQuestion");
        lblChatbotQuestion->setGeometry(QRect(50, 120, 810, 60));
        lblChatbotQuestion->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 16pt; background-color: transparent;"));
        lblChatbotQuestion->setAlignment(Qt::AlignCenter);
        textChatDisplay = new QTextEdit(chatbotContainer);
        textChatDisplay->setObjectName("textChatDisplay");
        textChatDisplay->setGeometry(QRect(50, 200, 810, 250));
        textChatDisplay->setStyleSheet(QString::fromUtf8("QTextEdit {\n"
"    background-color: #f5f5f5;\n"
"    border: 2px solid #8e944e;\n"
"    border-radius: 10px;\n"
"    padding: 15px;\n"
"    font-size: 11pt;\n"
"    color: #333;\n"
"}\n"
"QTextEdit:focus {\n"
"    border: 3px solid #6d7339;\n"
"}"));
        textChatDisplay->setReadOnly(true);
        lineEditChatInput = new QLineEdit(chatbotContainer);
        lineEditChatInput->setObjectName("lineEditChatInput");
        lineEditChatInput->setGeometry(QRect(50, 470, 660, 50));
        lineEditChatInput->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"    background-color: white;\n"
"    border: 2px solid #8e944e;\n"
"    border-radius: 10px;\n"
"    padding: 10px;\n"
"    font-size: 12pt;\n"
"    color: #333;\n"
"}\n"
"QLineEdit:focus {\n"
"    border: 3px solid #6d7339;\n"
"}"));
        btnSendChat = new QPushButton(chatbotContainer);
        btnSendChat->setObjectName("btnSendChat");
        btnSendChat->setGeometry(QRect(730, 470, 130, 50));
        btnSendChat->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8e944e;\n"
"    border: 2px solid black;\n"
"    border-radius: 12px;\n"
"    color: white;\n"
"    font-size: 12pt;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #6d7339;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #5a5f2d;\n"
"}"));
        btnBackFromChatbot = new QPushButton(chatbotContainer);
        btnBackFromChatbot->setObjectName("btnBackFromChatbot");
        btnBackFromChatbot->setGeometry(QRect(330, 540, 250, 50));
        btnBackFromChatbot->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8e944e;\n"
"    border: 2px solid black;\n"
"    border-radius: 12px;\n"
"    color: white;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #6d7339;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #5a5f2d;\n"
"}"));
        pageMissions = new QWidget(centralwidget);
        pageMissions->setObjectName("pageMissions");
        pageMissions->setGeometry(QRect(230, 0, 1170, 850));
        pageMissions->setVisible(false);
        bgMissions = new QLabel(pageMissions);
        bgMissions->setObjectName("bgMissions");
        bgMissions->setGeometry(QRect(40, 230, 1090, 300));
        bgMissions->setStyleSheet(QString::fromUtf8("background-color: #d3d3d3; border-radius: 10px;"));
        lblMissionsTitle = new QLabel(pageMissions);
        lblMissionsTitle->setObjectName("lblMissionsTitle");
        lblMissionsTitle->setGeometry(QRect(100, 20, 500, 60));
        lblMissionsTitle->setStyleSheet(QString::fromUtf8("font-size: 28pt; font-weight: bold; color: #8e944e; background: transparent;"));
        missionsIconBig = new QLabel(pageMissions);
        missionsIconBig->setObjectName("missionsIconBig");
        missionsIconBig->setGeometry(QRect(20, 10, 80, 80));
        missionsIconBig->setPixmap(QPixmap(QString::fromUtf8(":/images/mission_logo.png")));
        missionsIconBig->setScaledContents(true);
        btnAddMission = new QPushButton(pageMissions);
        btnAddMission->setObjectName("btnAddMission");
        btnAddMission->setGeometry(QRect(50, 165, 220, 55));
        btnAddMission->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8e944e;\n"
"    border: 2px solid black;\n"
"    border-radius: 12px;\n"
"    color: white;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #6d7339;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #5a5f2d;\n"
"}"));
        lblSearchMission = new QLabel(pageMissions);
        lblSearchMission->setObjectName("lblSearchMission");
        lblSearchMission->setGeometry(QRect(50, 80, 120, 30));
        lineSearchMission = new QLineEdit(pageMissions);
        lineSearchMission->setObjectName("lineSearchMission");
        lineSearchMission->setGeometry(QRect(550, 30, 400, 40));
        lineSearchMission->setStyleSheet(QString::fromUtf8("color:black;background: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 12pt;"));
        btnSearchMission = new QPushButton(pageMissions);
        btnSearchMission->setObjectName("btnSearchMission");
        btnSearchMission->setGeometry(QRect(1000, 30, 120, 40));
        btnSearchMission->setStyleSheet(QString::fromUtf8("QPushButton { color: #000000; background-color: #8e944e; border-radius: 8px; } QPushButton:hover { background-color: #6d7339; }"));
        checkSortByZone = new QCheckBox(pageMissions);
        checkSortByZone->setObjectName("checkSortByZone");
        checkSortByZone->setGeometry(QRect(50, 130, 200, 30));
        checkSortByZone->setStyleSheet(QString::fromUtf8("font-size: 13pt; color: #000000;"));
        checkSortByZone->setTristate(false);
        btnApplySortGroup = new QPushButton(pageMissions);
        btnApplySortGroup->setObjectName("btnApplySortGroup");
        btnApplySortGroup->setGeometry(QRect(1000, 130, 140, 40));
        btnApplySortGroup->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; color: #000000; border-radius: 8px; font-size: 13pt; } QPushButton:hover { background-color: #6d7339; }"));
        btnMissionStats = new QPushButton(pageMissions);
        btnMissionStats->setObjectName("btnMissionStats");
        btnMissionStats->setGeometry(QRect(280, 165, 220, 55));
        btnMissionStats->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #8e944e;\n"
"    border: 2px solid black;\n"
"    border-radius: 12px;\n"
"    color: white;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #6d7339;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #5a5f2d;\n"
"}"));
        tableMissions = new QTableWidget(pageMissions);
        tableMissions->setObjectName("tableMissions");
        tableMissions->setGeometry(QRect(50, 240, 1070, 280));
        tableMissions->setStyleSheet(QString::fromUtf8("QTableWidget {\n"
"    background-color: white;\n"
"    border: 3px solid #8e944e;\n"
"    border-radius: 8px;\n"
"    gridline-color: #8e944e;\n"
"    color: #8e944e;\n"
"    font-size: 11pt;\n"
"}\n"
"QHeaderView::section {\n"
"    background-color: white;\n"
"    color: #8e944e;\n"
"    font-size: 11pt;\n"
"    font-weight: bold;\n"
"    border: none;\n"
"    border-bottom: 2px solid #8e944e;\n"
"    border-right: 1px solid #8e944e;\n"
"    padding: 10px;\n"
"}"));
        tableMissions->setShowGrid(true);
        tableMissions->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        tableMissions->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableMissions->setFocusPolicy(Qt::NoFocus);
        tableMissions->setSelectionMode(QAbstractItemView::NoSelection);
        pageMissionStats = new QWidget(centralwidget);
        pageMissionStats->setObjectName("pageMissionStats");
        pageMissionStats->setGeometry(QRect(230, 0, 1170, 850));
        pageMissionStats->setVisible(false);
        lblMissionStatsTitle = new QLabel(pageMissionStats);
        lblMissionStatsTitle->setObjectName("lblMissionStatsTitle");
        lblMissionStatsTitle->setGeometry(QRect(100, 20, 700, 60));
        lblMissionStatsTitle->setStyleSheet(QString::fromUtf8("font-size: 26pt; font-weight: bold; color: #8e944e; background: transparent;"));
        btnBackFromMissionStats = new QPushButton(pageMissionStats);
        btnBackFromMissionStats->setObjectName("btnBackFromMissionStats");
        btnBackFromMissionStats->setGeometry(QRect(950, 30, 170, 50));
        btnBackFromMissionStats->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #666;\n"
"    border: 2px solid black;\n"
"    border-radius: 12px;\n"
"    color: white;\n"
"    font-size: 13pt;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #444;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #333;\n"
"}"));
        missionStatsLeftContainer = new QWidget(pageMissionStats);
        missionStatsLeftContainer->setObjectName("missionStatsLeftContainer");
        missionStatsLeftContainer->setGeometry(QRect(40, 100, 530, 700));
        missionStatsLeftContainer->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #E0E0E0; border-radius: 15px;"));
        missionStatsRightContainer = new QWidget(pageMissionStats);
        missionStatsRightContainer->setObjectName("missionStatsRightContainer");
        missionStatsRightContainer->setGeometry(QRect(600, 100, 530, 700));
        missionStatsRightContainer->setStyleSheet(QString::fromUtf8("background-color: white; border: 2px solid #E0E0E0; border-radius: 15px;"));
        pageAddMission = new QWidget(centralwidget);
        pageAddMission->setObjectName("pageAddMission");
        pageAddMission->setGeometry(QRect(230, 0, 1170, 850));
        pageAddMission->setVisible(false);
        bgAddMission = new QLabel(pageAddMission);
        bgAddMission->setObjectName("bgAddMission");
        bgAddMission->setGeometry(QRect(0, 0, 1170, 850));
        bgAddMission->setStyleSheet(QString::fromUtf8("background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #f8f7f4, stop:1 #e8e6e0);"));
        formCard = new QWidget(pageAddMission);
        formCard->setObjectName("formCard");
        formCard->setGeometry(QRect(200, 50, 770, 740));
        formCard->setStyleSheet(QString::fromUtf8("background-color: white; border-radius: 16px; border: 1px solid #d0d0d0;"));
        lblMissionFormTitle = new QLabel(formCard);
        lblMissionFormTitle->setObjectName("lblMissionFormTitle");
        lblMissionFormTitle->setGeometry(QRect(30, 20, 640, 50));
        lblMissionFormTitle->setStyleSheet(QString::fromUtf8("font-size: 22pt; font-weight: bold; color: #8e944e; background: transparent;"));
        lblMissionFormTitle->setAlignment(Qt::AlignCenter);
        btnCloseForm = new QPushButton(formCard);
        btnCloseForm->setObjectName("btnCloseForm");
        btnCloseForm->setGeometry(QRect(710, 20, 40, 40));
        btnCloseForm->setStyleSheet(QString::fromUtf8("QPushButton { background: transparent; color: #8e944e; font-size: 22pt; border: none; } QPushButton:hover { color: #6d7339; }"));
        btnCloseForm->setFlat(true);
        lblDate = new QLabel(formCard);
        lblDate->setObjectName("lblDate");
        lblDate->setGeometry(QRect(40, 80, 200, 30));
        lblDate->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        calendarMission = new QCalendarWidget(formCard);
        calendarMission->setObjectName("calendarMission");
        calendarMission->setGeometry(QRect(40, 115, 680, 200));
        calendarMission->setStyleSheet(QString::fromUtf8("\n"
"     QCalendarWidget { background-color: #fff; color: #000; font-size: 11pt; border: 2px solid #e0e0e0; border-radius: 8px; }\n"
"     QCalendarWidget QAbstractItemView { background-color: #fff; color: #000; selection-background-color: #8e944e; selection-color: white; }\n"
"     QCalendarWidget QWidget#qt_calendar_navigationbar { background-color: #8e944e; }\n"
"     QCalendarWidget QToolButton { color: white; font-weight: bold; }\n"
"    "));
        calendarMission->setGridVisible(true);
        calendarMission->setHorizontalHeaderFormat(QCalendarWidget::ShortDayNames);
        calendarMission->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
        calendarMission->setMinimumDate(QDate(2020, 1, 1));
        calendarMission->setMaximumDate(QDate(2030, 12, 31));
        lblHeureDebut = new QLabel(formCard);
        lblHeureDebut->setObjectName("lblHeureDebut");
        lblHeureDebut->setGeometry(QRect(40, 330, 150, 30));
        lblHeureDebut->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        timeEditDebut = new QTimeEdit(formCard);
        timeEditDebut->setObjectName("timeEditDebut");
        timeEditDebut->setGeometry(QRect(200, 325, 150, 38));
        timeEditDebut->setStyleSheet(QString::fromUtf8("background: white; border: 2px solid #8e944e; border-radius: 8px; padding: 4px; font-size: 12pt; color: #333;"));
        lblHeureFin = new QLabel(formCard);
        lblHeureFin->setObjectName("lblHeureFin");
        lblHeureFin->setGeometry(QRect(380, 330, 130, 30));
        lblHeureFin->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        timeEditFin = new QTimeEdit(formCard);
        timeEditFin->setObjectName("timeEditFin");
        timeEditFin->setGeometry(QRect(520, 325, 150, 38));
        timeEditFin->setStyleSheet(QString::fromUtf8("background: #f0f0f0; border: 2px solid #ccc; border-radius: 8px; padding: 4px; font-size: 12pt; color: #666;"));
        timeEditFin->setReadOnly(true);
        btnEstimerFin = new QPushButton(formCard);
        btnEstimerFin->setObjectName("btnEstimerFin");
        btnEstimerFin->setGeometry(QRect(520, 370, 160, 36));
        btnEstimerFin->setStyleSheet(QString::fromUtf8("QPushButton { background: #8e944e; color: white; border-radius: 8px; font-size: 11pt; font-weight: bold; } QPushButton:hover { background: #6d7339; }"));
        lblDesc = new QLabel(formCard);
        lblDesc->setObjectName("lblDesc");
        lblDesc->setGeometry(QRect(40, 425, 150, 30));
        lblDesc->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        lineEditDesc = new QLineEdit(formCard);
        lineEditDesc->setObjectName("lineEditDesc");
        lineEditDesc->setGeometry(QRect(200, 420, 510, 38));
        lineEditDesc->setStyleSheet(QString::fromUtf8("background: white; border: 2px solid #8e944e; border-radius: 8px; padding: 5px; font-size: 11pt; color: #333;"));
        lblIdZone = new QLabel(formCard);
        lblIdZone->setObjectName("lblIdZone");
        lblIdZone->setGeometry(QRect(40, 480, 150, 30));
        lblIdZone->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        spinIdZone = new QComboBox(formCard);
        spinIdZone->setObjectName("spinIdZone");
        spinIdZone->setGeometry(QRect(200, 475, 150, 38));
        spinIdZone->setStyleSheet(QString::fromUtf8("background: white; border: 2px solid #8e944e; border-radius: 8px; padding: 4px; font-size: 12pt; color: #333;"));
        lblIdVehicule = new QLabel(formCard);
        lblIdVehicule->setObjectName("lblIdVehicule");
        lblIdVehicule->setGeometry(QRect(380, 480, 150, 30));
        lblIdVehicule->setStyleSheet(QString::fromUtf8("color: #8e944e; font-size: 12pt; font-weight: bold; background: transparent;"));
        spinIdVehicule = new QComboBox(formCard);
        spinIdVehicule->setObjectName("spinIdVehicule");
        spinIdVehicule->setGeometry(QRect(540, 475, 150, 38));
        spinIdVehicule->setStyleSheet(QString::fromUtf8("background: white; border: 2px solid #8e944e; border-radius: 8px; padding: 4px; font-size: 12pt; color: #333;"));
        btnSaveMission = new QPushButton(formCard);
        btnSaveMission->setObjectName("btnSaveMission");
        btnSaveMission->setGeometry(QRect(180, 630, 180, 50));
        btnSaveMission->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #8e944e; border: 2px solid black; border-radius: 12px; color: white; font-size: 13pt; font-weight: bold; } QPushButton:hover { background-color: #6d7339; } QPushButton:pressed { background-color: #5a5f2d; }"));
        btnCancelMission = new QPushButton(formCard);
        btnCancelMission->setObjectName("btnCancelMission");
        btnCancelMission->setGeometry(QRect(400, 630, 180, 50));
        btnCancelMission->setStyleSheet(QString::fromUtf8("QPushButton { background-color: #999; border: 2px solid #666; border-radius: 12px; color: white; font-size: 13pt; font-weight: bold; } QPushButton:hover { background-color: #777; } QPushButton:pressed { background-color: #555; }"));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1400, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Gestion des V\303\251hicules", nullptr));
        logo->setText(QString());
        pushButton->setText(QCoreApplication::translate("MainWindow", "<", nullptr));
        pushButton_7->setText(QCoreApplication::translate("MainWindow", "Employ\303\251", nullptr));
        pushButton_6->setText(QCoreApplication::translate("MainWindow", "Poubelle", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "Zone", nullptr));
        pushButton_9->setText(QCoreApplication::translate("MainWindow", "V\303\251hicule", nullptr));
        pushButton_8->setText(QCoreApplication::translate("MainWindow", "Missions", nullptr));
        employe_icon->setText(QString());
        poubelle_icon->setText(QString());
        zone_icon->setText(QString());
        vehicule_icon->setText(QString());
        missions_icon->setText(QString());
        lblVehiculeTitle->setText(QCoreApplication::translate("MainWindow", "Gestion des Vehicules", nullptr));
        lineEditSearch->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher (type, etat, carburant...)", nullptr));
        btnApplySearch->setText(QCoreApplication::translate("MainWindow", "\360\237\224\215", nullptr));
        btnApplySort->setText(QCoreApplication::translate("MainWindow", "\342\207\205", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "+ Ajouter", nullptr));
        btnStats->setText(QCoreApplication::translate("MainWindow", "\360\237\223\212 Stats", nullptr));
        btnExportPDF->setText(QCoreApplication::translate("MainWindow", "\360\237\223\204 Exporter PDF", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Type", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Capacite (m3)", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "Etat", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "Carburant", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableWidget->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "Operations", nullptr));
        btnChatbot->setText(QString());
#if QT_CONFIG(tooltip)
        btnChatbot->setToolTip(QCoreApplication::translate("MainWindow", "Assistant Chatbot", nullptr));
#endif // QT_CONFIG(tooltip)
        lblFormTitle->setText(QCoreApplication::translate("MainWindow", "Ajouter un nouveau vehicule", nullptr));
        lblType->setText(QCoreApplication::translate("MainWindow", "Type :", nullptr));
        lblCapacite->setText(QCoreApplication::translate("MainWindow", "Capacite (m3) :", nullptr));
        lblEtat->setText(QCoreApplication::translate("MainWindow", "Etat :", nullptr));
        lblCarburant->setText(QCoreApplication::translate("MainWindow", "Carburant :", nullptr));
        btnSaveVehicule->setText(QCoreApplication::translate("MainWindow", "Enregistrer", nullptr));
        btnCancelForm->setText(QCoreApplication::translate("MainWindow", "Annuler", nullptr));
        lblStatsTitle->setText(QCoreApplication::translate("MainWindow", "Statistiques des Vehicules", nullptr));
        lblCritereStats->setText(QCoreApplication::translate("MainWindow", "Critere :", nullptr));
        btnBackFromStats->setText(QCoreApplication::translate("MainWindow", "\342\206\220 Retour aux Vehicules", nullptr));
        lblStatsChart->setText(QString());
        lblChatbotTitle->setText(QCoreApplication::translate("MainWindow", "\360\237\244\226 Assistant Chatbot", nullptr));
        lblChatbotQuestion->setText(QCoreApplication::translate("MainWindow", "Comment puis-je vous aider ?", nullptr));
        lineEditChatInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Posez votre question ici...", nullptr));
        btnSendChat->setText(QCoreApplication::translate("MainWindow", "Envoyer", nullptr));
        btnBackFromChatbot->setText(QCoreApplication::translate("MainWindow", "\342\206\220 Retour \303\240 la liste", nullptr));
        bgMissions->setText(QString());
        lblMissionsTitle->setText(QCoreApplication::translate("MainWindow", "Gestion des Missions", nullptr));
        btnAddMission->setText(QCoreApplication::translate("MainWindow", "Ajouter Mission", nullptr));
        lineSearchMission->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher par description", nullptr));
        btnSearchMission->setText(QCoreApplication::translate("MainWindow", "Rechercher", nullptr));
        checkSortByZone->setText(QCoreApplication::translate("MainWindow", "Trier par description", nullptr));
        btnApplySortGroup->setText(QCoreApplication::translate("MainWindow", "Appliquer", nullptr));
        btnMissionStats->setText(QCoreApplication::translate("MainWindow", "\360\237\223\212 Statistiques", nullptr));
        lblMissionStatsTitle->setText(QCoreApplication::translate("MainWindow", "\360\237\223\212 Statistiques des Missions", nullptr));
        btnBackFromMissionStats->setText(QCoreApplication::translate("MainWindow", "\342\206\220 Retour", nullptr));
        lblMissionFormTitle->setText(QCoreApplication::translate("MainWindow", "Ajouter une Mission", nullptr));
        btnCloseForm->setText(QCoreApplication::translate("MainWindow", "\303\227", nullptr));
        lblDate->setText(QCoreApplication::translate("MainWindow", "Date de la mission :", nullptr));
        lblHeureDebut->setText(QCoreApplication::translate("MainWindow", "Heure d\303\251but :", nullptr));
        timeEditDebut->setDisplayFormat(QCoreApplication::translate("MainWindow", "HH:mm", nullptr));
        lblHeureFin->setText(QCoreApplication::translate("MainWindow", "Heure fin :", nullptr));
        timeEditFin->setDisplayFormat(QCoreApplication::translate("MainWindow", "HH:mm", nullptr));
        btnEstimerFin->setText(QCoreApplication::translate("MainWindow", "\342\217\261 Estimer", nullptr));
        lblDesc->setText(QCoreApplication::translate("MainWindow", "Description :", nullptr));
        lineEditDesc->setPlaceholderText(QCoreApplication::translate("MainWindow", "Description de la mission...", nullptr));
        lblIdZone->setText(QCoreApplication::translate("MainWindow", "ID Zone :", nullptr));
        lblIdVehicule->setText(QCoreApplication::translate("MainWindow", "ID V\303\251hicule :", nullptr));
        btnSaveMission->setText(QCoreApplication::translate("MainWindow", "Enregistrer", nullptr));
        btnCancelMission->setText(QCoreApplication::translate("MainWindow", "Annuler", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
