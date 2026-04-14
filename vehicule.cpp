#include "vehicule.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <algorithm>

// ============================================================
// Constructeur
// ============================================================
Vehicule::Vehicule(int id,
                   const QString& type,
                   float  capaciteMax,
                   const QString& etat,
                   const QString& carburant)
    : m_id(id), m_type(type), m_capaciteMax(capaciteMax),
    m_etat(etat), m_carburant(carburant)
{}
// ============================================================
// CREATE — Insérer un nouveau véhicule
// ============================================================
bool Vehicule::ajouter()
{

    QSqlQuery query;

    // Let the VEHICULE_TRG trigger assign ID_VEHICULE automatically
    // (same pattern as EMPLOYE — do NOT pass ID_VEHICULE)
    query.prepare("INSERT INTO VEHICULE (TYPE, CAPACITE, ETAT, CARBURANT) "
                  "VALUES (:type, :capacite, :etat, :carburant)");
    query.bindValue(":type",      m_type);
    query.bindValue(":capacite",  m_capaciteMax);
    query.bindValue(":etat",      m_etat);
    query.bindValue(":carburant", m_carburant);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (ajouter)",
                              "L'insertion a echoue :\n" + query.lastError().text());
        return false;
    }

    // Retrieve the generated ID
    QSqlQuery idQuery;
    if (idQuery.exec("SELECT VEHICLE_SEQ.CURRVAL FROM DUAL") && idQuery.next())
        m_id = idQuery.value(0).toInt();

    return true;
}
// ============================================================
// READ — Recuperer tous les vehicules depuis la BD
// ============================================================
QList<Vehicule> Vehicule::afficher()
{

    QSqlQuery query;
    QList<Vehicule> liste;

    query.prepare("SELECT ID_VEHICULE, TYPE, CAPACITE, ETAT, CARBURANT "
                  "FROM VEHICULE ORDER BY ID_VEHICULE ASC");

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (afficher)",
                              "Chargement des vehicules echoue :\n" + query.lastError().text());
        return liste;
    }

    while (query.next()) {
        liste.append(Vehicule(
            query.value("ID_VEHICULE").toInt(),
            query.value("TYPE").toString(),
            query.value("CAPACITE").toFloat(),
            query.value("ETAT").toString(),
            query.value("CARBURANT").toString()
            ));
    }
    qDebug() << "[Vehicule::afficher]" << liste.size() << "vehicule(s) charge(s)";
    return liste;
}
// ============================================================
// UPDATE — Modifier un vehicule existant
// ============================================================
bool Vehicule::modifier()
{

    QSqlQuery query;

    query.prepare("UPDATE VEHICULE "
                  "SET TYPE=:type, CAPACITE=:capacite, ETAT=:etat, CARBURANT=:carburant "
                  "WHERE ID_VEHICULE=:ID_VEHICULE");
    query.bindValue(":type",        m_type);
    query.bindValue(":capacite",    m_capaciteMax);
    query.bindValue(":etat",        m_etat);
    query.bindValue(":carburant",   m_carburant);
    query.bindValue(":ID_VEHICULE", m_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (modifier)",
                              "La modification a echoue :\n" + query.lastError().text());
        return false;
    }
    return true;
}
// ============================================================
// DELETE — Supprimer un vehicule par son id
// ============================================================
bool Vehicule::supprimer()
{

    QSqlQuery query;

    // Etape 1 : dissocier les employes des missions liees
    query.prepare("UPDATE EMPLOYE SET ID_MISSION = NULL "
                  "WHERE ID_MISSION IN "
                  "(SELECT ID_MISSION FROM MISSION WHERE ID_VEHICULE = :id_v1)");
    query.bindValue(":id_v1", m_id);
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (supprimer)",
                              "Impossible de dissocier les employes :\n" + query.lastError().text());
        return false;
    }

    // Etape 2 : supprimer les missions liees
    query.prepare("DELETE FROM MISSION WHERE ID_VEHICULE = :id_v2");
    query.bindValue(":id_v2", m_id);
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (supprimer)",
                              "Impossible de supprimer les missions liees :\n" + query.lastError().text());
        return false;
    }

    // Etape 3 : supprimer le vehicule
    query.prepare("DELETE FROM VEHICULE WHERE ID_VEHICULE = :ID_VEHICULE");
    query.bindValue(":ID_VEHICULE", m_id);
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (supprimer)",
                              "La suppression a echoue :\n" + query.lastError().text());
        return false;
    }
    return true;
}
// ============================================================
// METIER 1 — Recherche multi-criteres
// ============================================================
QList<Vehicule> Vehicule::rechercher(const QString& motCle)
{

    QSqlQuery query;
    QList<Vehicule> liste;

    query.prepare("SELECT ID_VEHICULE, TYPE, CAPACITE, ETAT, CARBURANT "
                  "FROM VEHICULE "
                  "WHERE UPPER(TYPE)           LIKE UPPER(:m1) "
                  "   OR UPPER(ETAT)           LIKE UPPER(:m2) "
                  "   OR UPPER(CARBURANT)      LIKE UPPER(:m3) "
                  "   OR TO_CHAR(ID_VEHICULE)  LIKE :m4 "
                  "ORDER BY ID_VEHICULE ASC");

    QString p = "%" + motCle + "%";
    query.bindValue(":m1", p);
    query.bindValue(":m2", p);
    query.bindValue(":m3", p);
    query.bindValue(":m4", p);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (rechercher)",
                              "La recherche a echoue :\n" + query.lastError().text());
        return liste;
    }

    while (query.next()) {
        liste.append(Vehicule(
            query.value("ID_VEHICULE").toInt(),
            query.value("TYPE").toString(),
            query.value("CAPACITE").toFloat(),
            query.value("ETAT").toString(),
            query.value("CARBURANT").toString()
            ));
    }
    return liste;
}
// ============================================================
// METIER 2 — Tri cote BD
// ============================================================
QList<Vehicule> Vehicule::trier(const QString& critere)
{

    QSqlQuery query;
    QList<Vehicule> liste;

    // Liste blanche
    QString colonne = "ID_VEHICULE";
    if      (critere == "Type")      colonne = "TYPE";
    else if (critere == "Carburant") colonne = "CARBURANT";

    QString sql = QString("SELECT ID_VEHICULE, TYPE, CAPACITE, ETAT, CARBURANT "
                          "FROM VEHICULE ORDER BY %1 ASC").arg(colonne);
    query.prepare(sql);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (trier)",
                              "Le tri a echoue :\n" + query.lastError().text());
        return liste;
    }

    while (query.next()) {
        liste.append(Vehicule(
            query.value("ID_VEHICULE").toInt(),
            query.value("TYPE").toString(),
            query.value("CAPACITE").toFloat(),
            query.value("ETAT").toString(),
            query.value("CARBURANT").toString()
            ));
    }
    return liste;
}
// ============================================================
// METIER 3 — Statistiques par critere ("etat" ou "carburant")
//
//  Appel depuis la Vue :
//    QMap<QString,int> s = Vehicule::statistiques("etat");
//    QMap<QString,int> s = Vehicule::statistiques("carburant");
//
//  Retourne QMap<valeur, nb>  +  cle speciale "total"
// ============================================================
QMap<QString, int> Vehicule::statistiques(const QString& critere)
{

    QSqlQuery query;
    QMap<QString, int> stats;
    stats["total"] = 0;

    // ── Protection injection SQL : liste blanche sur le nom de colonne ──
    QString colonne = (critere == "carburant") ? "CARBURANT" : "ETAT";

    // Pre-remplir les valeurs standards connues pour l'etat
    if (colonne == "ETAT") {
        stats["disponible"]     = 0;
        stats["en panne"]       = 0;
        stats["en maintenance"] = 0;
    }

    QString sql = QString("SELECT %1, COUNT(*) AS nb FROM VEHICULE GROUP BY %1").arg(colonne);
    query.prepare(sql);

    if (!query.exec()) {
        QString err = query.lastError().text();
        qDebug() << "[Vehicule::statistiques] Erreur :" << err;
        QMessageBox::critical(nullptr, "Erreur SQL (statistiques)",
                              "Calcul des stats echoue :\n" + err);
        return stats;
    }

    int total = 0;
    while (query.next()) {
        QString valeur = query.value(0).toString().trimmed();
        int     nb     = query.value("nb").toInt();
        if (!valeur.isEmpty())
            stats[valeur] = nb;
        total += nb;
    }
    stats["total"] = total;

    qDebug() << "[Vehicule::statistiques] critere=" << critere << " | stats=" << stats;
    return stats;
}
// ============================================================
// METIER 4 — Export HTML imprimable
// ============================================================
bool Vehicule::exporterPDF(const QString& cheminFichier)
{
    QList<Vehicule> liste = Vehicule::afficher();

    QFile fichier(cheminFichier);
    if (!fichier.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "[Vehicule::exporterPDF] Impossible d'ouvrir :" << cheminFichier;
        return false;
    }

    QTextStream out(&fichier);
    QString dateExport = QDateTime::currentDateTime().toString("dd/MM/yyyy HH:mm");

    out << "<!DOCTYPE html>\n"
           "<html lang='fr'><head><meta charset='UTF-8'>"
           "<title>Liste des Vehicules</title><style>\n"
           "body{font-family:Arial,sans-serif;margin:40px;color:#333;}\n"
           "h1{color:#8e944e;text-align:center;font-size:26px;}\n"
           ".date{text-align:center;color:#777;margin-bottom:30px;}\n"
           "table{width:100%;border-collapse:collapse;margin-top:20px;}\n"
           "th{background-color:#8e944e;color:white;padding:12px;text-align:left;}\n"
           "td{border:1px solid #ddd;padding:10px;}\n"
           "tr:nth-child(even){background:#f5f5f0;}\n"
           ".dispo{background:#28a745;color:white;padding:3px 8px;border-radius:4px;}\n"
           ".panne{background:#dc3545;color:white;padding:3px 8px;border-radius:4px;}\n"
           ".maint{background:#fd7e14;color:white;padding:3px 8px;border-radius:4px;}\n"
           ".footer{text-align:center;margin-top:30px;font-size:11px;color:#aaa;}\n"
           "</style></head><body>\n"
        << "<h1>Vehicules</h1>\n"
        << "<p class='date'>Exporte le " << dateExport << "</p>\n"
                                                          "<table><tr><th>ID</th><th>Type</th><th>Capacite (m3)</th>"
                                                          "<th>Etat</th><th>Carburant</th></tr>\n";

    for (const Vehicule& v : liste) {
        QString cls = "dispo";
        if      (v.etat() == "en panne")       cls = "panne";
        else if (v.etat() == "en maintenance") cls = "maint";

        out << "<tr>"
            << "<td>" << v.id() << "</td>"
            << "<td>" << v.type() << "</td>"
            << "<td>" << QString::number(v.capaciteMax(), 'f', 1) << "</td>"
            << "<td><span class='" << cls << "'>" << v.etat() << "</span></td>"
            << "<td>" << v.carburant() << "</td>"
            << "</tr>\n";
    }

    out << "</table>\n"
        << "<p class='footer'>Total : " << liste.size()
        << " vehicule(s)</p>\n"
        << "</body></html>\n";

    fichier.close();
    return true;
}
