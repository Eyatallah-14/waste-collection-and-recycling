#include "connection.h"
#include <QMessageBox>

// Constructeur privé : configure les paramètres de connexion
Connection::Connection()
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Source_Projet2A");
    db.setUserName("Rayen");
    db.setPassword("esprit10");
}

// Méthode statique Singleton : retourne toujours la même instance
Connection& Connection::createInstance()
{
    static Connection instance;
    return instance;
}

// Ouvre la connexion et affiche le résultat
bool Connection::createconnect()
{
    if (db.open()) {
        QMessageBox::information(nullptr, "DONE", "Connection successful");
        return true;
    } else {
        QMessageBox::critical(nullptr, "ERROR", db.lastError().text());
        return false;
    }
}

// Retourne l'objet QSqlDatabase pour l'utiliser dans le projet
QSqlDatabase Connection::getDatabase()
{
    return db;
}
