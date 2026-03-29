#include "vehicule.h"
#include "connection.h"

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
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);

    query.prepare("SELECT NVL(MAX(id_vehicule), 0) + 1 FROM vehicule");
    if (!query.exec() || !query.next()) {
        QMessageBox::critical(nullptr, "Erreur SQL (ajouter - ID)",
                              "Impossible de calculer l'ID :\n" + query.lastError().text()
                              + "\n\nVerifiez que la table 'vehicule' existe.");
        return false;
    }
    int nextId = query.value(0).toInt();

    query.prepare("INSERT INTO vehicule (id_vehicule, type, capacite, etat, carburant) "
                  "VALUES (:id_vehicule, :type, :capacite, :etat, :carburant)");
    query.bindValue(":id_vehicule", nextId);
    query.bindValue(":type",        m_type);
    query.bindValue(":capacite",    m_capaciteMax);
    query.bindValue(":etat",        m_etat);
    query.bindValue(":carburant",   m_carburant);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (ajouter)",
                              "L'insertion a echoue :\n" + query.lastError().text());
        return false;
    }

    m_id = nextId;
    return true;
}


// ============================================================
// READ — Recuperer tous les vehicules depuis la BD
// ============================================================
QList<Vehicule> Vehicule::afficher()
{
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);
    QList<Vehicule> liste;

    query.prepare("SELECT id_vehicule, type, capacite, etat, carburant "
                  "FROM vehicule ORDER BY id_vehicule ASC");

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (afficher)",
                              "Chargement des vehicules echoue :\n" + query.lastError().text());
        return liste;
    }

    while (query.next()) {
        liste.append(Vehicule(
            query.value("id_vehicule").toInt(),
            query.value("type").toString(),
            query.value("capacite").toFloat(),
            query.value("etat").toString(),
            query.value("carburant").toString()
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
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);

    query.prepare("UPDATE vehicule "
                  "SET type=:type, capacite=:capacite, etat=:etat, carburant=:carburant "
                  "WHERE id_vehicule=:id_vehicule");
    query.bindValue(":type",        m_type);
    query.bindValue(":capacite",    m_capaciteMax);
    query.bindValue(":etat",        m_etat);
    query.bindValue(":carburant",   m_carburant);
    query.bindValue(":id_vehicule", m_id);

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
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);

    // Etape 1 : dissocier les employes des missions liees
    query.prepare("UPDATE employe SET id_mission = NULL "
                  "WHERE id_mission IN "
                  "(SELECT id_mission FROM mission WHERE id_vehicule = :id_v1)");
    query.bindValue(":id_v1", m_id);
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (supprimer)",
                              "Impossible de dissocier les employes :\n" + query.lastError().text());
        return false;
    }

    // Etape 2 : supprimer les missions liees
    query.prepare("DELETE FROM mission WHERE id_vehicule = :id_v2");
    query.bindValue(":id_v2", m_id);
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (supprimer)",
                              "Impossible de supprimer les missions liees :\n" + query.lastError().text());
        return false;
    }

    // Etape 3 : supprimer le vehicule
    query.prepare("DELETE FROM vehicule WHERE id_vehicule = :id_vehicule");
    query.bindValue(":id_vehicule", m_id);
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
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);
    QList<Vehicule> liste;

    query.prepare("SELECT id_vehicule, type, capacite, etat, carburant "
                  "FROM vehicule "
                  "WHERE UPPER(type)           LIKE UPPER(:m1) "
                  "   OR UPPER(etat)           LIKE UPPER(:m2) "
                  "   OR UPPER(carburant)      LIKE UPPER(:m3) "
                  "   OR TO_CHAR(id_vehicule)  LIKE :m4 "
                  "ORDER BY id_vehicule ASC");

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
            query.value("id_vehicule").toInt(),
            query.value("type").toString(),
            query.value("capacite").toFloat(),
            query.value("etat").toString(),
            query.value("carburant").toString()
        ));
    }
    return liste;
}


// ============================================================
// METIER 2 — Tri cote BD
// ============================================================
QList<Vehicule> Vehicule::trier(const QString& critere)
{
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);
    QList<Vehicule> liste;

    // Liste blanche
    QString colonne = "id_vehicule";
    if      (critere == "Type")      colonne = "type";
    else if (critere == "Carburant") colonne = "carburant";

    QString sql = QString("SELECT id_vehicule, type, capacite, etat, carburant "
                          "FROM vehicule ORDER BY %1 ASC").arg(colonne);
    query.prepare(sql);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "Erreur SQL (trier)",
                              "Le tri a echoue :\n" + query.lastError().text());
        return liste;
    }

    while (query.next()) {
        liste.append(Vehicule(
            query.value("id_vehicule").toInt(),
            query.value("type").toString(),
            query.value("capacite").toFloat(),
            query.value("etat").toString(),
            query.value("carburant").toString()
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
    QSqlDatabase db = Connection::createInstance().getDatabase();
    QSqlQuery query(db);
    QMap<QString, int> stats;
    stats["total"] = 0;

    // ── Protection injection SQL : liste blanche sur le nom de colonne ──
    QString colonne = (critere == "carburant") ? "carburant" : "etat";

    // Pre-remplir les valeurs standards connues pour l'etat
    if (colonne == "etat") {
        stats["disponible"]     = 0;
        stats["en panne"]       = 0;
        stats["en maintenance"] = 0;
    }

    QString sql = QString("SELECT %1, COUNT(*) AS nb FROM vehicule GROUP BY %1").arg(colonne);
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
