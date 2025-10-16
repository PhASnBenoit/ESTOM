#ifndef CAPP_H
#define CAPP_H

#include <QObject>
#include <QDebug>
#include <QThread>

#include "CDatabase.h"
#include "CTcpServer.h"
#include "CTcpSender.h"
#include "CConnectChecker.h"

class CApp : public QObject
{
    Q_OBJECT

public:
    CApp(QObject *parent = nullptr);
    ~CApp();
private slots:
    void onConfigUpdated(QString etat, QString options, QString ptsRecolte, QString nbrTOM);
    void onInfoUpdated(QString type, QString ip, QString stockage, QString status, QString couleur, QString progression, QString nbrCollision, QString ipTOM);

private:
    void init();
    CDatabase *_dbReader;
    QThread *_connectThread;
    CConnectChecker *_connectChecker;
    QThread *_tcpThread;

    CTcpServer *_tcpServer;
    CTcpSender *_tcpSender;
    void sendMsgTCP(const QString &ip, int ordre, const QString &extraData ="");

    //Config variable
    QString _etat;
    QString _options;
    QString _ptsRecolte;
    QString _nbrBOM;
    QString _nbrTOM;

    //Info variable
    QString _type;
    QString _ip;
    QString _stockage;
    QString _status;
    QString _couleur;
    QString _progression;
    QString _nbrCollision;
    QString _ipTOM;

    QString _connected;

    bool _messageEnvoye = false;
signals:
    void sendTcpMessageRequested(const QString &ip, int ordre, const QString &extraData ="");
};


#endif // CAPP_H
