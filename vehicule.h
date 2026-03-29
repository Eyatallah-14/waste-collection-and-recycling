#ifndef VEHICULE_H
#define VEHICULE_H

#include <QString>
#include <QList>
#include <QMap>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ============================================================
// VEHICULE — Classe purement C++ (couche Modele)
// Toutes les requetes SQL sont implementees ici.
// Aucune requete ne doit etre placee derriere un bouton.
// ============================================================
class Vehicule
{
public:
    // ── Constructeur ──────────────────────────────────────────
    Vehicule(int id = 0,
             const QString& type       = "",
             float  capaciteMax        = 0.0f,
             const QString& etat       = "disponible",
             const QString& carburant  = "");

    // ── Getters ──────────────────────────────────────────────
    int     id()          const { return m_id;          }
    QString type()        const { return m_type;        }
    float   capaciteMax() const { return m_capaciteMax; }
    QString etat()        const { return m_etat;        }
    QString carburant()   const { return m_carburant;   }

    // ── Setters ──────────────────────────────────────────────
    void setId         (int id)               { m_id          = id;        }
    void setType       (const QString& t)     { m_type        = t;         }
    void setCapaciteMax(float c)              { m_capaciteMax = c;         }
    void setEtat       (const QString& e)     { m_etat        = e;         }
    void setCarburant  (const QString& cb)    { m_carburant   = cb;        }

    // ────────────────────────────────────────────────────────
    // CRUD  (Architecture Modele-Vue : requetes ici, pas dans la Vue)
    // ────────────────────────────────────────────────────────

    // CREATE — Ajouter un vehicule (requetes preparees, anti-injection SQL)
    bool ajouter();

    // READ   — Retourner la liste complete des vehicules
    static QList<Vehicule> afficher();

    // UPDATE — Modifier un vehicule existant (base sur m_id)
    bool modifier();

    // DELETE — Supprimer un vehicule par son identifiant (base sur m_id)
    bool supprimer();

    // ────────────────────────────────────────────────────────
    // METIERS (fonctionnalites avancees)
    // ────────────────────────────────────────────────────────

    // Recherche multi-criteres (type, etat, carburant)
    static QList<Vehicule> rechercher(const QString& motCle);

    // Tri selon un critere : "ID", "Type" , "Carburant"
    static QList<Vehicule> trier(const QString& critere);

    // Statistiques par critere selectionnable :
    //   critere = "etat"      -> {"total", "disponible", "en panne", "en maintenance"}
    //   critere = "carburant" -> {"total", "diesel", "essence", "hybride", ...}
    // Valeur par defaut : "etat" (retro-compatible avec l'ancienne signature)
    static QMap<QString, int> statistiques(const QString& critere = "etat");

    // Export HTML/PDF de tous les vehicules vers un fichier
    static bool exporterPDF(const QString& cheminFichier);

private:
    int     m_id;
    QString m_type;
    float   m_capaciteMax;
    QString m_etat;
    QString m_carburant;
};

#endif // VEHICULE_H
