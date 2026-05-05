#ifndef GESTIONPOUBELLEPAGES_H
#define GESTIONPOUBELLEPAGES_H

#include <QWidget>
#include <QSqlQueryModel>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include "poubelle.h"
#include "arduinoserialreader.h"

QT_BEGIN_NAMESPACE
namespace Ui { class GestionPoubellePage; }
QT_END_NAMESPACE

class GestionPoubellePage : public QWidget
{
    Q_OBJECT

public:
    explicit GestionPoubellePage(QWidget *parent = nullptr);
    ~GestionPoubellePage();

    void showListPage();
    void showFormPage();
    void showStatsPage();
    void showHistoriquePage();

private slots:
    // --- CRUD existant ---
    void ajouterPoubelle();
    void modifierPoubelle();
    void supprimerPoubelle();
    void rechercherPoubelle();
    void trierPoubelles();
    void exporterPDF();
    void afficherNotification();
    void chargerHistorique();

    // --- Nouveaux slots Arduino ---
    void onDonneesArduino(const DonneesArduino &donnees);
    void onAlertePoubelleRemplie(int taux);
    void onConnecterArduino();
    void onDeconnecterArduino();
    void onErreurArduino(const QString &message);

private:
    Ui::GestionPoubellePage *ui;
    Poubelle                 Ptmp;
    int                      currentEditId = -1;

    // --- Arduino ---
    ArduinoSerialReader     *m_arduino;
    void                     setupArduinoUI();
    void                     mettreAJourBDDepuisArduino(const DonneesArduino &d);

    // --- UI helpers ---
    void setupPoubelleTable();
    void setupCharts();
    void rafraichirTable();
    void remplirTableDepuisModel(QSqlQueryModel *model);
    void viderFormulaire();
    void sauvegarderHistorique(const QString &action, int id,
                                const QString &type, const QString &zone);
};

#endif // GESTIONPOUBELLEPAGES_H
