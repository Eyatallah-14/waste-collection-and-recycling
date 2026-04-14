#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

class Connection
{
public:
    // Méthode statique pour accéder à l'unique instance (Meyers Singleton)
    static Connection& createInstance();

    // Méthode pour ouvrir la connexion
    bool createconnect();

    // Getter pour accéder à la base de données
    QSqlDatabase getDatabase();

    // Interdire la copie et l'affectation
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;

private:
    // Constructeur privé : empêche l'instanciation externe
    Connection();

    QSqlDatabase db;
};

#endif // CONNECTION_H
