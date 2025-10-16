#include "CDatabase.h"

CDatabase::CDatabase(QObject *parent) : QThread(parent)
{
    // Connexion temporaire pour reset
    QSqlDatabase resetDb = QSqlDatabase::addDatabase("QMYSQL", "ResetConnection");
    resetDb.setHostName("localhost");
    resetDb.setPort(3306);
    resetDb.setDatabaseName("ESTOM");
    resetDb.setUserName("SuperViseur");
    resetDb.setPassword("SuperViseur-estom_2025");

    if (!resetDb.open()) {
        qDebug() << "Erreur : Impossible d'ouvrir la BDD pour le reset.";
        qDebug() << resetDb.lastError().text();
    } else {
        qDebug() << "Connexion temporaire pour reset réussie.";
        resetTables(resetDb);
    }

    // Supprimer la connexion temporaire pour éviter les conflits
    resetDb.close();
    QSqlDatabase::removeDatabase("ResetConnection");

    // La vraie connexion du thread sera ouverte dans run()
}

CDatabase::~CDatabase()
{
    requestInterruption();
    wait();
}

void CDatabase::resetTables(QSqlDatabase &db)
{
    QSqlQuery query(db);
    
    QStringList tables = {"BOM", "TOM"};
    for (const QString &table : tables) {
        //qDebug() << "Réinitialisation de la table :" << table;
        
        if (!query.exec("DELETE FROM " + table)) {
            qDebug() << "Erreur lors de la suppression des données de" << table << ":" << query.lastError().text();
        }
        
        if (!query.exec("ALTER TABLE " + table + " AUTO_INCREMENT = 1")) {
            qDebug() << "Erreur lors de la réinitialisation de l'ID de" << table << ":" << query.lastError().text();
        }
    } // for
    
    qDebug() << "Tables BOM et TOM réinitialisées avec succès.";
} // method

void CDatabase::run()
{
    threadDb = QSqlDatabase::addDatabase("QMYSQL", "CDatabaseConnection");
    threadDb.setHostName("localhost");
    threadDb.setPort(3306);
    threadDb.setDatabaseName("ESTOM");
    threadDb.setUserName("SuperViseur");
    threadDb.setPassword("SuperViseur-estom_2025");

    if (!threadDb.open()) {
        qDebug() << "Erreur : Impossible d'ouvrir la base de données depuis le thread.";
        qDebug() << threadDb.lastError().text();
        return;
    }
    while (!isInterruptionRequested()) {
        QSqlQuery query(threadDb);
        if (!query.exec("SELECT * FROM Config")) {
            qDebug() << "Erreur SELECT Config :" << query.lastError().text();
            QThread::sleep(1);
            continue;
        }

        if (!query.next()) {
            qDebug() << "La table Config est vide ou aucune ligne trouvée.";
            QThread::sleep(1);
            continue;
        }
        //qDebug() << "===== BDD =====";
        QString Status = query.value("Status").toString();
        //qDebug() << "Status trouvé :" << Status;
        QString Options = query.value("Options").toString();
        //qDebug() << "Options trouvé :" << Options;
        QString PtsRecolte = query.value("PtsRecolte").toString();
        //qDebug() << "Pts par Récolte :" << PtsRecolte;
        QString NbrBOM_V = query.value("NbrBOM_V").toString();
        QString NbrBOM_J = query.value("NbrBOM_J").toString();
        QString NbrBOM_N = query.value("NbrBOM_N").toString();
        QString NbrBOM_B = query.value("NbrBOM_B").toString();
        //qDebug() << "Nombre de BOM :" << NbrBOM;
        QString NbrTOM = query.value("NbrTOM").toString();
        //qDebug() << "Nombre de TOM :" << NbrTOM;
        //qDebug() << "Lecture BDD";
        emit configUpdated(Status, Options, PtsRecolte, NbrTOM);
        
        QThread::sleep(1);  // Pause de 5 secondes entre chaque lecture
    } // wh
    threadDb.close();
    QSqlDatabase::removeDatabase("CDatabaseConnection");
}
bool CDatabase::insertDB(const QString &table, const QVariantList &values)
{
    if (values.isEmpty()) {
        qDebug() << "Erreur : aucune valeur fournie pour l'insertion.";
        return false;
    }

    // Construire la liste des placeholders "?" pour la requête préparée
    QStringList placeholders;
    for (int i = 0; i < values.size(); ++i) {
        placeholders.append("?");
    }

    QStringList columns;
    columns.clear();
    if (table == "BOM") {
       QStringList arg = {"Progression", "Couleur", "Status", "Connected", "NbrCollision", "IPAddr"};
       columns.append(arg);
       qDebug() << "Table BOM";
    }else if (table == "TOM") {
       QStringList arg = {"Stockage", "Couleur", "Connected", "IPAddr"};
       columns.append(arg);
       qDebug() << "Table TOM";
    } else {
        qDebug() << "Table non reconue";
        return false;
    }
    if (columns.size() != values.size()) {
        qDebug() << "Erreur : Le nombre de valeurs ne correspond pas aux colonnes. Colum :" << columns.size() << "valeur:" << values.size();
        return false;
    }

    // Construire la requête "ON DUPLICATE KEY UPDATE" 
    //permet de mettre à jour une ligne existante lorsqu'une contrainte d'unicité est violée lors d'un INSERT
    QStringList updateClauses;
    for (const QString &col : columns) {
        if (col != "IPAddr") { // Ne pas mettre à jour l'IPAddr car c'est la clé
            updateClauses.append(QString("%1 = VALUES(%1)").arg(col));
        }
    }

    QString queryString = QString(
        "INSERT INTO %1 (%2) VALUES (%3) "
        "ON DUPLICATE KEY UPDATE %4"
    ).arg(table)
     .arg(columns.join(", "))
     .arg(placeholders.join(", "))
     .arg(updateClauses.join(", "));
    
    QString ip;

    if (table == "TOM" && values.size() > 3) {
        ip = values[3].toString();
    } else if (table == "BOM" && values.size() > 5) {
        ip = values[5].toString();
    } else {
        ip = "Unknown";
    }

    qDebug() << "Commande suite ip :" << ip << " " << queryString;


    QSqlQuery query(threadDb);
    query.prepare(queryString);

    for (const QVariant &value : values) {
        query.addBindValue(value);
    }

    if (!query.exec()) {
        qDebug() << "Erreur lors de l'insertion :" << query.lastError().text();
        return false;
    }

    return true;
}
bool CDatabase::checkTOM(const QString &ipTOM)
{
    QSqlQuery query(threadDb);
    query.prepare("SELECT Stockage FROM TOM WHERE IPAddr = :ipTOM LIMIT 1");
    query.bindValue(":ipTOM", ipTOM);

    if (!query.exec()) {
        qDebug() << "Erreur lors de la vérification du stockage de la TOM pour l'IP" << ipTOM << ":" << query.lastError().text();
        return false; // En cas d'erreur, on considère que c'est vide pour éviter des blocages
    }

    if (query.next()) {
        int stockage = query.value("Stockage").toInt();
        if (stockage == 1) {
            qDebug() << "TOM avec IP" << ipTOM << "est pleine.";
            return true;
        } else {
            qDebug() << "TOM avec IP" << ipTOM << "est vide.";
            return false;
        }
    }

    qDebug() << "Aucune TOM trouvée avec l'IP" << ipTOM << ".";
    return false; // Si aucune donnée trouvée, on considère comme vide
}


QStringList CDatabase::getAllIPs()
{
    QStringList ipList;
    QSqlQuery query(threadDb);

    if (!query.exec("SELECT IPAddr FROM BOM UNION SELECT IPAddr FROM TOM")) {
        qDebug() << "Erreur lors de la récupération des IPs:" << query.lastError().text();
        return ipList;
    }

    while (query.next()) {
        ipList.append(query.value(0).toString());
    }

    //qDebug() << "Liste des IPs : " << ipList;
    return ipList;
}

