#ifndef CDATABASE_H
#define CDATABASE_H

#include <QThread>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class CDatabase : public QThread
{
    Q_OBJECT

public:
    explicit CDatabase(QObject *parent = nullptr);
    ~CDatabase();

    bool insertDB(const QString &table, const QVariantList &values);
    bool checkTOM(const QString &ipTOM);

    QStringList getAllIPs();
protected:
    void run() override;  // Méthode exécutée en boucle dans le thread

private:
    QSqlDatabase threadDb;
    void resetTables(QSqlDatabase &db);
signals:
    void configUpdated(QString status, QString options, QString ptsRecolte, QString nbrTOM);
    void ipListUpdated(QStringList ipList);
};

#endif // CDBREADER_H
