#ifndef EMAILDIALOG_H
#define EMAILDIALOG_H

#include <QDialog>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QProgressBar>
#include <QFrame>
#include <QList>
#include <QString>

// ============================================================
// Structure Chauffeur — represente un conducteur avec son email
// ============================================================
struct Chauffeur {
    QString nom;
    QString email;
};

// ============================================================
// EmailDialog — Fenetre d'envoi d'email pour un vehicule
//
// Affiche les coordonnees du vehicule, la liste des chauffeurs
// avec des checkboxes, et un bouton d'envoi avec feedback visuel.
// ============================================================
class EmailDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EmailDialog(int vehiculeId, const QString &type,
                         float capacite, const QString &etat,
                         const QString &carburant,
                         QWidget *parent = nullptr);
    ~EmailDialog();

private slots:
    void onEnvoyerClicked();

private:
    void setupUI();
    void applyStyles();
    QString buildHtmlBody();

    // Donnees du vehicule
    int     m_vehiculeId;
    QString m_type;
    float   m_capacite;
    QString m_etat;
    QString m_carburant;

    // Widgets
    QLabel       *lblTitle;
    QLabel       *lblVehiculeInfo;
    QGroupBox    *groupDestinataires;
    QList<QCheckBox *> checkBoxes;
    QPushButton  *btnEnvoyer;
    QPushButton  *btnAnnuler;
    QLabel       *lblStatus;
    QProgressBar *progressBar;

    // Liste des chauffeurs
    QList<Chauffeur> chauffeurs;
};

#endif // EMAILDIALOG_H
