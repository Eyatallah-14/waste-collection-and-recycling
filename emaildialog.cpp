#include "emaildialog.h"
#include "smtp.h"

#include <QMessageBox>
#include <QApplication>
#include <QDebug>
#include <QTimer>
#include <QFont>
#include <QPixmap>

// ============================================================
// Constructeur
// ============================================================
EmailDialog::EmailDialog(int vehiculeId, const QString &type,
                         float capacite, const QString &etat,
                         const QString &carburant, QWidget *parent)
    : QDialog(parent)
    , m_vehiculeId(vehiculeId)
    , m_type(type)
    , m_capacite(capacite)
    , m_etat(etat)
    , m_carburant(carburant)
{
    // ── Liste des chauffeurs avec leurs emails ──
    Chauffeur c1;
    c1.nom = "Rayen Zinoubi";
    c1.email = "rayenzinoubi10@gmail.com";
    chauffeurs.append(c1);

    Chauffeur c2;
    c2.nom = "Raif Guizani";
    c2.email = "raifguizani10@gmail.com";
    chauffeurs.append(c2);

    Chauffeur c3;
    c3.nom = "Amine Ben Salah";
    c3.email = "amine.bensalah@gmail.com";
    chauffeurs.append(c3);

    Chauffeur c4;
    c4.nom = "Youssef Trabelsi";
    c4.email = "youssef.trabelsi@gmail.com";
    chauffeurs.append(c4);

    Chauffeur c5;
    c5.nom = "Mohamed Karray";
    c5.email = "mohamed.karray@gmail.com";
    chauffeurs.append(c5);

    Chauffeur c6;
    c6.nom = "Sami Bouazizi";
    c6.email = "sami.bouazizi@gmail.com";
    chauffeurs.append(c6);

    setupUI();
    applyStyles();
}

EmailDialog::~EmailDialog() {}

// ============================================================
// Setup de l'interface
// ============================================================
void EmailDialog::setupUI()
{
    setWindowTitle("Envoyer les coordonnees du vehicule par email");
    setFixedSize(550, 720);
    setModal(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(25, 20, 25, 20);

    // ── Titre ──
    lblTitle = new QLabel("📧  Envoi d'Email — Vehicule");
    QFont titleFont = lblTitle->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    lblTitle->setFont(titleFont);
    lblTitle->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(lblTitle);

    // ── Separateur ──
    QFrame *line1 = new QFrame();
    line1->setFrameShape(QFrame::HLine);
    line1->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(line1);

    // ── Informations du vehicule ──
    QGroupBox *groupVehicule = new QGroupBox("Coordonnees du vehicule");
    QFont groupFont = groupVehicule->font();
    groupFont.setPointSize(11);
    groupFont.setBold(true);
    groupVehicule->setFont(groupFont);
    QVBoxLayout *vehiculeLayout = new QVBoxLayout(groupVehicule);

    QString vehiculeHtml = QString(
        "<table style='font-size:11pt; color:#333;'>"
        "<tr><td><b>ID :</b></td><td style='padding-left:15px;'>%1</td></tr>"
        "<tr><td><b>Type :</b></td><td style='padding-left:15px;'>%2</td></tr>"
        "<tr><td><b>Capacite :</b></td><td style='padding-left:15px;'>%3 m³</td></tr>"
        "<tr><td><b>Etat :</b></td><td style='padding-left:15px;'>%4</td></tr>"
        "<tr><td><b>Carburant :</b></td><td style='padding-left:15px;'>%5</td></tr>"
        "</table>"
    ).arg(m_vehiculeId).arg(m_type)
     .arg(QString::number(m_capacite, 'f', 1))
     .arg(m_etat).arg(m_carburant);

    lblVehiculeInfo = new QLabel(vehiculeHtml);
    lblVehiculeInfo->setTextFormat(Qt::RichText);
    QFont infoFont = lblVehiculeInfo->font();
    infoFont.setBold(false);
    lblVehiculeInfo->setFont(infoFont);
    vehiculeLayout->addWidget(lblVehiculeInfo);
    mainLayout->addWidget(groupVehicule);

    // ── Liste des destinataires ──
    groupDestinataires = new QGroupBox("Selectionner le(s) destinataire(s)");
    groupDestinataires->setFont(groupFont);
    QVBoxLayout *destLayout = new QVBoxLayout(groupDestinataires);

    for (const Chauffeur &c : chauffeurs) {
        QCheckBox *cb = new QCheckBox(QString("%1  —  %2").arg(c.nom, c.email));
        QFont cbFont = cb->font();
        cbFont.setPointSize(10);
        cbFont.setBold(false);
        cb->setFont(cbFont);
        cb->setStyleSheet(
            "QCheckBox { spacing: 10px; padding: 8px; }"
            "QCheckBox::indicator { width: 20px; height: 20px; }"
            "QCheckBox::indicator:unchecked { background: white; border: 2px solid #8e944e; border-radius: 4px; }"
            "QCheckBox::indicator:checked { background: #8e944e; border: 2px solid #6d7339; border-radius: 4px; }"
        );
        checkBoxes.append(cb);
        destLayout->addWidget(cb);
    }
    mainLayout->addWidget(groupDestinataires);

    // ── Barre de progression (cachee par defaut) ──
    progressBar = new QProgressBar();
    progressBar->setRange(0, 0);  // Mode indetermine
    progressBar->setVisible(false);
    progressBar->setFixedHeight(6);
    progressBar->setTextVisible(false);
    mainLayout->addWidget(progressBar);

    // ── Label de statut ──
    lblStatus = new QLabel("");
    lblStatus->setAlignment(Qt::AlignCenter);
    QFont statusFont = lblStatus->font();
    statusFont.setPointSize(10);
    lblStatus->setFont(statusFont);
    mainLayout->addWidget(lblStatus);

    // ── Boutons ──
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(15);

    btnAnnuler = new QPushButton("Annuler");
    btnAnnuler->setFixedSize(150, 45);
    connect(btnAnnuler, &QPushButton::clicked, this, &QDialog::reject);

    btnEnvoyer = new QPushButton("📧  Envoyer");
    btnEnvoyer->setFixedSize(200, 45);
    connect(btnEnvoyer, &QPushButton::clicked, this, &EmailDialog::onEnvoyerClicked);

    buttonLayout->addStretch();
    buttonLayout->addWidget(btnAnnuler);
    buttonLayout->addWidget(btnEnvoyer);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);
}

// ============================================================
// Styles
// ============================================================
void EmailDialog::applyStyles()
{
    setStyleSheet(
        "QDialog {"
        "  background-color: #f5f5f0;"
        "}"
        "QGroupBox {"
        "  background-color: white;"
        "  border: 2px solid #8e944e;"
        "  border-radius: 8px;"
        "  margin-top: 15px;"
        "  padding-top: 20px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  left: 15px;"
        "  padding: 0 8px;"
        "  color: #8e944e;"
        "}"
    );

    btnEnvoyer->setStyleSheet(
        "QPushButton {"
        "  background-color: #8e944e;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 13pt;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #6d7339;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #565c2d;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #aaa;"
        "}"
    );

    btnAnnuler->setStyleSheet(
        "QPushButton {"
        "  background-color: #ccc;"
        "  color: #333;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 12pt;"
        "}"
        "QPushButton:hover {"
        "  background-color: #bbb;"
        "}"
    );

    progressBar->setStyleSheet(
        "QProgressBar {"
        "  border: none;"
        "  background-color: #ddd;"
        "  border-radius: 3px;"
        "}"
        "QProgressBar::chunk {"
        "  background-color: #8e944e;"
        "  border-radius: 3px;"
        "}"
    );

    lblTitle->setStyleSheet("color: #8e944e;");
}

// ============================================================
// Construction du corps HTML de l'email
// ============================================================
QString EmailDialog::buildHtmlBody()
{
    QString etatColor = "#28a745";  // vert par defaut
    if (m_etat == "en panne")       etatColor = "#dc3545";
    if (m_etat == "en maintenance") etatColor = "#fd7e14";

    QString html = QString(
        "<!DOCTYPE html>"
        "<html><head><meta charset='UTF-8'></head>"
        "<body style='font-family: Arial, sans-serif; background-color: #f5f5f0; padding: 20px;'>"
        "<div style='max-width: 600px; margin: auto; background: white; border-radius: 12px; "
        "            box-shadow: 0 2px 10px rgba(0,0,0,0.1); overflow: hidden;'>"
        ""
        "  <div style='background-color: #8e944e; padding: 25px; text-align: center;'>"
        "    <h1 style='color: white; margin: 0; font-size: 22px;'>"
        "      🚛 Fiche Vehicule #%1"
        "    </h1>"
        "  </div>"
        ""
        "  <div style='padding: 30px;'>"
        "    <table style='width: 100%%; border-collapse: collapse;'>"
        "      <tr style='border-bottom: 1px solid #eee;'>"
        "        <td style='padding: 12px 10px; font-weight: bold; color: #555; width: 40%%;'>ID Vehicule</td>"
        "        <td style='padding: 12px 10px; color: #333;'>%1</td>"
        "      </tr>"
        "      <tr style='border-bottom: 1px solid #eee; background-color: #fafaf5;'>"
        "        <td style='padding: 12px 10px; font-weight: bold; color: #555;'>Type</td>"
        "        <td style='padding: 12px 10px; color: #333;'>%2</td>"
        "      </tr>"
        "      <tr style='border-bottom: 1px solid #eee;'>"
        "        <td style='padding: 12px 10px; font-weight: bold; color: #555;'>Capacite</td>"
        "        <td style='padding: 12px 10px; color: #333;'>%3 m&sup3;</td>"
        "      </tr>"
        "      <tr style='border-bottom: 1px solid #eee; background-color: #fafaf5;'>"
        "        <td style='padding: 12px 10px; font-weight: bold; color: #555;'>Etat</td>"
        "        <td style='padding: 12px 10px;'>"
        "          <span style='background-color: %5; color: white; padding: 4px 12px; "
        "                       border-radius: 4px; font-size: 13px;'>%4</span>"
        "        </td>"
        "      </tr>"
        "      <tr>"
        "        <td style='padding: 12px 10px; font-weight: bold; color: #555;'>Carburant</td>"
        "        <td style='padding: 12px 10px; color: #333;'>%6</td>"
        "      </tr>"
        "    </table>"
        "  </div>"
        ""
        "  <div style='background-color: #f5f5f0; padding: 15px; text-align: center; "
        "              font-size: 11px; color: #999;'>"
        "    Email envoye automatiquement depuis le systeme de gestion de flotte."
        "  </div>"
        "</div>"
        "</body></html>"
    ).arg(m_vehiculeId)
     .arg(m_type)
     .arg(QString::number(m_capacite, 'f', 1))
     .arg(m_etat)
     .arg(etatColor)
     .arg(m_carburant);

    return html;
}

// ============================================================
// Slot — Envoi de l'email
// ============================================================
void EmailDialog::onEnvoyerClicked()
{
    // Collecter les destinataires coches
    QStringList destinataires;
    QStringList nomsDestinataires;
    for (int i = 0; i < checkBoxes.size(); ++i) {
        if (checkBoxes[i]->isChecked()) {
            destinataires.append(chauffeurs[i].email);
            nomsDestinataires.append(chauffeurs[i].nom);
        }
    }

    if (destinataires.isEmpty()) {
        QMessageBox::warning(this, "Attention",
                             "Veuillez selectionner au moins un destinataire.");
        return;
    }

    // Desactiver l'interface pendant l'envoi
    btnEnvoyer->setEnabled(false);
    btnAnnuler->setEnabled(false);
    for (QCheckBox *cb : checkBoxes) cb->setEnabled(false);

    progressBar->setVisible(true);
    lblStatus->setText("Connexion au serveur SMTP...");
    lblStatus->setStyleSheet("color: #8e944e; font-weight: bold;");
    QApplication::processEvents();

    // ── Configuration du client SMTP ──
    SmtpClient smtp;
    smtp.setHost("smtp.gmail.com", 587);
    smtp.setCredentials("rayenzinoubi10@gmail.com", "kekjyjvweppycvep");
    smtp.setFrom("rayenzinoubi10@gmail.com", "Systeme Gestion Flotte");
    smtp.setTo(destinataires);
    smtp.setSubject(QString("Fiche Vehicule #%1 — %2").arg(m_vehiculeId).arg(m_type));
    smtp.setBody(buildHtmlBody());

    // ── Envoi ──
    lblStatus->setText("Envoi en cours...");
    QApplication::processEvents();

    bool success = smtp.send();

    progressBar->setVisible(false);

    if (success) {
        lblStatus->setText("✅  Email envoye avec succes !");
        lblStatus->setStyleSheet("color: #28a745; font-weight: bold; font-size: 12pt;");

        QString recap = "Email envoye a :\n";
        for (int i = 0; i < nomsDestinataires.size(); ++i) {
            recap += QString("  • %1 (%2)\n").arg(nomsDestinataires[i], destinataires[i]);
        }

        QMessageBox::information(this, "Succes", recap);

        // Fermer le dialog apres un court delai
        QTimer::singleShot(800, this, &QDialog::accept);
    } else {
        lblStatus->setText("❌  Echec de l'envoi.");
        lblStatus->setStyleSheet("color: #dc3545; font-weight: bold; font-size: 11pt;");

        QMessageBox::critical(this, "Erreur d'envoi",
                              "L'email n'a pas pu etre envoye.\n\n"
                              "Erreur : " + smtp.lastError());

        // Reactiver l'interface pour retenter
        btnEnvoyer->setEnabled(true);
        btnAnnuler->setEnabled(true);
        for (QCheckBox *cb : checkBoxes) cb->setEnabled(true);
    }
}
