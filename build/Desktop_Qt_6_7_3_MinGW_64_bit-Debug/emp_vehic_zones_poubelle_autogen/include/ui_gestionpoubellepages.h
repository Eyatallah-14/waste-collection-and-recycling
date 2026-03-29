/********************************************************************************
** Form generated from reading UI file 'gestionpoubellepages.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GESTIONPOUBELLEPAGES_H
#define UI_GESTIONPOUBELLEPAGES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GestionPoubellePage
{
public:
    QVBoxLayout *mainLayout;
    QWidget *topButtonBar;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnListPoubelles;
    QPushButton *btnAddPoubelle;
    QPushButton *btnStatistics;
    QPushButton *btnHistorique;
    QSpacerItem *horizontalSpacer;
    QStackedWidget *pagesStack;
    QWidget *pageList;
    QVBoxLayout *pageListOuter;
    QScrollArea *listScrollArea;
    QWidget *listScrollContents;
    QVBoxLayout *verticalLayout;
    QWidget *searchBar;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *searchBox;
    QPushButton *btnSearch;
    QComboBox *sortCombo;
    QPushButton *btnTri;
    QPushButton *btnExportPdf;
    QTableWidget *poubelleTable;
    QWidget *pageForm;
    QVBoxLayout *formLayout;
    QScrollArea *formScrollArea;
    QWidget *formScrollContents;
    QVBoxLayout *formScrollLayout;
    QLabel *formTitle;
    QWidget *formFieldsContainer;
    QVBoxLayout *verticalLayout_3;
    QGridLayout *formGrid;
    QLabel *label;
    QComboBox *inputTypeDechet;
    QLabel *label_2;
    QComboBox *inputEtat;
    QLabel *label_3;
    QSpinBox *inputTauxRemplissage;
    QLabel *label_4;
    QLineEdit *inputLocalisation;
    QLabel *label_5;
    QDateEdit *inputDateInstallation;
    QLabel *label_6;
    QDateEdit *inputDateCollecte;
    QCheckBox *checkEndommagee;
    QLabel *label_7;
    QTextEdit *inputNotes;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *btnConfirmAdd;
    QPushButton *btnConfirmUpdate;
    QSpacerItem *horizontalSpacer_3;
    QSpacerItem *verticalSpacer;
    QWidget *pageStats;
    QVBoxLayout *pageStatsOuter;
    QScrollArea *statsScrollArea;
    QWidget *statsScrollContents;
    QVBoxLayout *verticalLayout_4;
    QLabel *statsTitle;
    QHBoxLayout *horizontalLayout_4;
    QWidget *statsLeftContainer;
    QWidget *statsRightContainer;
    QWidget *pageHistorique;
    QVBoxLayout *pageHistoriqueOuter;
    QScrollArea *historiqueScrollArea;
    QWidget *historiqueScrollContents;
    QVBoxLayout *verticalLayout_5;
    QLabel *historiqueTitle;
    QTableWidget *historiqueTable;

    void setupUi(QWidget *GestionPoubellePage)
    {
        if (GestionPoubellePage->objectName().isEmpty())
            GestionPoubellePage->setObjectName("GestionPoubellePage");
        GestionPoubellePage->resize(900, 650);
        mainLayout = new QVBoxLayout(GestionPoubellePage);
        mainLayout->setSpacing(0);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(0, 0, 0, 0);
        topButtonBar = new QWidget(GestionPoubellePage);
        topButtonBar->setObjectName("topButtonBar");
        topButtonBar->setMinimumSize(QSize(0, 40));
        topButtonBar->setMaximumSize(QSize(16777215, 40));
        horizontalLayout = new QHBoxLayout(topButtonBar);
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(15, 6, 15, 6);
        btnListPoubelles = new QPushButton(topButtonBar);
        btnListPoubelles->setObjectName("btnListPoubelles");

        horizontalLayout->addWidget(btnListPoubelles);

        btnAddPoubelle = new QPushButton(topButtonBar);
        btnAddPoubelle->setObjectName("btnAddPoubelle");

        horizontalLayout->addWidget(btnAddPoubelle);

        btnStatistics = new QPushButton(topButtonBar);
        btnStatistics->setObjectName("btnStatistics");

        horizontalLayout->addWidget(btnStatistics);

        btnHistorique = new QPushButton(topButtonBar);
        btnHistorique->setObjectName("btnHistorique");

        horizontalLayout->addWidget(btnHistorique);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        mainLayout->addWidget(topButtonBar);

        pagesStack = new QStackedWidget(GestionPoubellePage);
        pagesStack->setObjectName("pagesStack");
        pageList = new QWidget();
        pageList->setObjectName("pageList");
        pageListOuter = new QVBoxLayout(pageList);
        pageListOuter->setSpacing(0);
        pageListOuter->setObjectName("pageListOuter");
        pageListOuter->setContentsMargins(0, 0, 0, 0);
        listScrollArea = new QScrollArea(pageList);
        listScrollArea->setObjectName("listScrollArea");
        listScrollArea->setWidgetResizable(true);
        listScrollArea->setFrameShape(QFrame::NoFrame);
        listScrollContents = new QWidget();
        listScrollContents->setObjectName("listScrollContents");
        verticalLayout = new QVBoxLayout(listScrollContents);
        verticalLayout->setSpacing(8);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(12, 10, 12, 10);
        searchBar = new QWidget(listScrollContents);
        searchBar->setObjectName("searchBar");
        searchBar->setMinimumSize(QSize(0, 26));
        searchBar->setMaximumSize(QSize(16777215, 26));
        horizontalLayout_2 = new QHBoxLayout(searchBar);
        horizontalLayout_2->setSpacing(8);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        searchBox = new QLineEdit(searchBar);
        searchBox->setObjectName("searchBox");
        searchBox->setMinimumSize(QSize(0, 26));

        horizontalLayout_2->addWidget(searchBox);

        btnSearch = new QPushButton(searchBar);
        btnSearch->setObjectName("btnSearch");
        btnSearch->setMinimumSize(QSize(80, 26));
        btnSearch->setMaximumSize(QSize(80, 26));

        horizontalLayout_2->addWidget(btnSearch);

        sortCombo = new QComboBox(searchBar);
        sortCombo->setObjectName("sortCombo");
        sortCombo->setMinimumSize(QSize(90, 26));
        sortCombo->setMaximumSize(QSize(90, 26));

        horizontalLayout_2->addWidget(sortCombo);

        btnTri = new QPushButton(searchBar);
        btnTri->setObjectName("btnTri");
        btnTri->setMinimumSize(QSize(60, 26));
        btnTri->setMaximumSize(QSize(60, 26));

        horizontalLayout_2->addWidget(btnTri);

        btnExportPdf = new QPushButton(searchBar);
        btnExportPdf->setObjectName("btnExportPdf");
        btnExportPdf->setMinimumSize(QSize(60, 26));
        btnExportPdf->setMaximumSize(QSize(60, 26));

        horizontalLayout_2->addWidget(btnExportPdf);


        verticalLayout->addWidget(searchBar);

        poubelleTable = new QTableWidget(listScrollContents);
        poubelleTable->setObjectName("poubelleTable");
        poubelleTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

        verticalLayout->addWidget(poubelleTable);

        listScrollArea->setWidget(listScrollContents);

        pageListOuter->addWidget(listScrollArea);

        pagesStack->addWidget(pageList);
        pageForm = new QWidget();
        pageForm->setObjectName("pageForm");
        formLayout = new QVBoxLayout(pageForm);
        formLayout->setSpacing(0);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        formScrollArea = new QScrollArea(pageForm);
        formScrollArea->setObjectName("formScrollArea");
        formScrollArea->setWidgetResizable(true);
        formScrollArea->setFrameShape(QFrame::NoFrame);
        formScrollContents = new QWidget();
        formScrollContents->setObjectName("formScrollContents");
        formScrollLayout = new QVBoxLayout(formScrollContents);
        formScrollLayout->setSpacing(10);
        formScrollLayout->setObjectName("formScrollLayout");
        formScrollLayout->setContentsMargins(10, 8, 10, 8);
        formTitle = new QLabel(formScrollContents);
        formTitle->setObjectName("formTitle");
        formTitle->setAlignment(Qt::AlignCenter);

        formScrollLayout->addWidget(formTitle);

        formFieldsContainer = new QWidget(formScrollContents);
        formFieldsContainer->setObjectName("formFieldsContainer");
        verticalLayout_3 = new QVBoxLayout(formFieldsContainer);
        verticalLayout_3->setSpacing(0);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(10, 8, 10, 8);
        formGrid = new QGridLayout();
        formGrid->setObjectName("formGrid");
        formGrid->setHorizontalSpacing(15);
        formGrid->setVerticalSpacing(6);
        label = new QLabel(formFieldsContainer);
        label->setObjectName("label");

        formGrid->addWidget(label, 0, 0, 1, 1);

        inputTypeDechet = new QComboBox(formFieldsContainer);
        inputTypeDechet->setObjectName("inputTypeDechet");
        inputTypeDechet->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputTypeDechet, 0, 1, 1, 1);

        label_2 = new QLabel(formFieldsContainer);
        label_2->setObjectName("label_2");

        formGrid->addWidget(label_2, 1, 0, 1, 1);

        inputEtat = new QComboBox(formFieldsContainer);
        inputEtat->setObjectName("inputEtat");
        inputEtat->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputEtat, 1, 1, 1, 1);

        label_3 = new QLabel(formFieldsContainer);
        label_3->setObjectName("label_3");

        formGrid->addWidget(label_3, 2, 0, 1, 1);

        inputTauxRemplissage = new QSpinBox(formFieldsContainer);
        inputTauxRemplissage->setObjectName("inputTauxRemplissage");
        inputTauxRemplissage->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputTauxRemplissage, 2, 1, 1, 1);

        label_4 = new QLabel(formFieldsContainer);
        label_4->setObjectName("label_4");

        formGrid->addWidget(label_4, 3, 0, 1, 1);

        inputLocalisation = new QLineEdit(formFieldsContainer);
        inputLocalisation->setObjectName("inputLocalisation");
        inputLocalisation->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputLocalisation, 3, 1, 1, 1);

        label_5 = new QLabel(formFieldsContainer);
        label_5->setObjectName("label_5");

        formGrid->addWidget(label_5, 4, 0, 1, 1);

        inputDateInstallation = new QDateEdit(formFieldsContainer);
        inputDateInstallation->setObjectName("inputDateInstallation");
        inputDateInstallation->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputDateInstallation, 4, 1, 1, 1);

        label_6 = new QLabel(formFieldsContainer);
        label_6->setObjectName("label_6");

        formGrid->addWidget(label_6, 5, 0, 1, 1);

        inputDateCollecte = new QDateEdit(formFieldsContainer);
        inputDateCollecte->setObjectName("inputDateCollecte");
        inputDateCollecte->setMinimumSize(QSize(0, 24));

        formGrid->addWidget(inputDateCollecte, 5, 1, 1, 1);

        checkEndommagee = new QCheckBox(formFieldsContainer);
        checkEndommagee->setObjectName("checkEndommagee");

        formGrid->addWidget(checkEndommagee, 6, 0, 1, 2);

        label_7 = new QLabel(formFieldsContainer);
        label_7->setObjectName("label_7");

        formGrid->addWidget(label_7, 7, 0, 1, 1);

        inputNotes = new QTextEdit(formFieldsContainer);
        inputNotes->setObjectName("inputNotes");
        inputNotes->setMinimumSize(QSize(0, 50));
        inputNotes->setMaximumSize(QSize(16777215, 50));

        formGrid->addWidget(inputNotes, 7, 1, 1, 1);


        verticalLayout_3->addLayout(formGrid);


        formScrollLayout->addWidget(formFieldsContainer);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(15);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);

        btnConfirmAdd = new QPushButton(formScrollContents);
        btnConfirmAdd->setObjectName("btnConfirmAdd");
        btnConfirmAdd->setMinimumSize(QSize(130, 28));
        btnConfirmAdd->setMaximumSize(QSize(130, 28));

        horizontalLayout_3->addWidget(btnConfirmAdd);

        btnConfirmUpdate = new QPushButton(formScrollContents);
        btnConfirmUpdate->setObjectName("btnConfirmUpdate");
        btnConfirmUpdate->setMinimumSize(QSize(130, 28));
        btnConfirmUpdate->setMaximumSize(QSize(130, 28));

        horizontalLayout_3->addWidget(btnConfirmUpdate);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);


        formScrollLayout->addLayout(horizontalLayout_3);

        verticalSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        formScrollLayout->addItem(verticalSpacer);

        formScrollArea->setWidget(formScrollContents);

        formLayout->addWidget(formScrollArea);

        pagesStack->addWidget(pageForm);
        pageStats = new QWidget();
        pageStats->setObjectName("pageStats");
        pageStatsOuter = new QVBoxLayout(pageStats);
        pageStatsOuter->setSpacing(0);
        pageStatsOuter->setObjectName("pageStatsOuter");
        pageStatsOuter->setContentsMargins(0, 0, 0, 0);
        statsScrollArea = new QScrollArea(pageStats);
        statsScrollArea->setObjectName("statsScrollArea");
        statsScrollArea->setWidgetResizable(true);
        statsScrollArea->setFrameShape(QFrame::NoFrame);
        statsScrollContents = new QWidget();
        statsScrollContents->setObjectName("statsScrollContents");
        verticalLayout_4 = new QVBoxLayout(statsScrollContents);
        verticalLayout_4->setSpacing(8);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(12, 10, 12, 10);
        statsTitle = new QLabel(statsScrollContents);
        statsTitle->setObjectName("statsTitle");
        statsTitle->setAlignment(Qt::AlignCenter);
        statsTitle->setStyleSheet(QString::fromUtf8("font-size: 11pt; font-weight: bold; color: #8e944e;"));

        verticalLayout_4->addWidget(statsTitle);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(12);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        statsLeftContainer = new QWidget(statsScrollContents);
        statsLeftContainer->setObjectName("statsLeftContainer");

        horizontalLayout_4->addWidget(statsLeftContainer);

        statsRightContainer = new QWidget(statsScrollContents);
        statsRightContainer->setObjectName("statsRightContainer");

        horizontalLayout_4->addWidget(statsRightContainer);


        verticalLayout_4->addLayout(horizontalLayout_4);

        statsScrollArea->setWidget(statsScrollContents);

        pageStatsOuter->addWidget(statsScrollArea);

        pagesStack->addWidget(pageStats);
        pageHistorique = new QWidget();
        pageHistorique->setObjectName("pageHistorique");
        pageHistoriqueOuter = new QVBoxLayout(pageHistorique);
        pageHistoriqueOuter->setSpacing(0);
        pageHistoriqueOuter->setObjectName("pageHistoriqueOuter");
        pageHistoriqueOuter->setContentsMargins(0, 0, 0, 0);
        historiqueScrollArea = new QScrollArea(pageHistorique);
        historiqueScrollArea->setObjectName("historiqueScrollArea");
        historiqueScrollArea->setWidgetResizable(true);
        historiqueScrollArea->setFrameShape(QFrame::NoFrame);
        historiqueScrollContents = new QWidget();
        historiqueScrollContents->setObjectName("historiqueScrollContents");
        verticalLayout_5 = new QVBoxLayout(historiqueScrollContents);
        verticalLayout_5->setSpacing(8);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(12, 10, 12, 10);
        historiqueTitle = new QLabel(historiqueScrollContents);
        historiqueTitle->setObjectName("historiqueTitle");
        historiqueTitle->setAlignment(Qt::AlignCenter);
        historiqueTitle->setStyleSheet(QString::fromUtf8("font-size: 11pt; font-weight: bold; color: #8e944e;"));

        verticalLayout_5->addWidget(historiqueTitle);

        historiqueTable = new QTableWidget(historiqueScrollContents);
        historiqueTable->setObjectName("historiqueTable");
        historiqueTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

        verticalLayout_5->addWidget(historiqueTable);

        historiqueScrollArea->setWidget(historiqueScrollContents);

        pageHistoriqueOuter->addWidget(historiqueScrollArea);

        pagesStack->addWidget(pageHistorique);

        mainLayout->addWidget(pagesStack);


        retranslateUi(GestionPoubellePage);

        pagesStack->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(GestionPoubellePage);
    } // setupUi

    void retranslateUi(QWidget *GestionPoubellePage)
    {
        GestionPoubellePage->setWindowTitle(QCoreApplication::translate("GestionPoubellePage", "Gestion des Poubelles", nullptr));
        btnListPoubelles->setText(QCoreApplication::translate("GestionPoubellePage", "Liste des Poubelles", nullptr));
        btnAddPoubelle->setText(QCoreApplication::translate("GestionPoubellePage", "Ajouter Poubelle", nullptr));
        btnStatistics->setText(QCoreApplication::translate("GestionPoubellePage", "Statistiques", nullptr));
        btnHistorique->setText(QCoreApplication::translate("GestionPoubellePage", "Historique", nullptr));
        searchBox->setPlaceholderText(QCoreApplication::translate("GestionPoubellePage", "Rechercher...", nullptr));
        btnSearch->setText(QCoreApplication::translate("GestionPoubellePage", "Rechercher", nullptr));
        btnTri->setText(QCoreApplication::translate("GestionPoubellePage", "Trier", nullptr));
        btnExportPdf->setText(QCoreApplication::translate("GestionPoubellePage", "PDF", nullptr));
        formTitle->setText(QCoreApplication::translate("GestionPoubellePage", "Ajouter une Poubelle", nullptr));
        label->setText(QCoreApplication::translate("GestionPoubellePage", "Type de D\303\251chet :", nullptr));
        label_2->setText(QCoreApplication::translate("GestionPoubellePage", "\303\211tat :", nullptr));
        label_3->setText(QCoreApplication::translate("GestionPoubellePage", "Taux de Remplissage :", nullptr));
        label_4->setText(QCoreApplication::translate("GestionPoubellePage", "Localisation :", nullptr));
        label_5->setText(QCoreApplication::translate("GestionPoubellePage", "Date Installation :", nullptr));
        label_6->setText(QCoreApplication::translate("GestionPoubellePage", "Derni\303\250re Collecte :", nullptr));
        checkEndommagee->setText(QCoreApplication::translate("GestionPoubellePage", "Poubelle Endommag\303\251e", nullptr));
        label_7->setText(QCoreApplication::translate("GestionPoubellePage", "Notes :", nullptr));
        btnConfirmAdd->setText(QCoreApplication::translate("GestionPoubellePage", "Ajouter", nullptr));
        btnConfirmUpdate->setText(QCoreApplication::translate("GestionPoubellePage", "Modifier", nullptr));
        statsTitle->setText(QCoreApplication::translate("GestionPoubellePage", "Statistiques des Poubelles", nullptr));
        historiqueTitle->setText(QCoreApplication::translate("GestionPoubellePage", "Historique des Modifications", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GestionPoubellePage: public Ui_GestionPoubellePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GESTIONPOUBELLEPAGES_H
