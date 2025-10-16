// CTcpSender.cpp
#include "CTcpSender.h"

CTcpSender::CTcpSender(CTcpServer *tcpServer, QObject *parent) : QObject(parent), _tcpServer(tcpServer) {}

void CTcpSender::sendMessage(const QString &ip, int ordre, const QString &nbrTOM)
{
    qDebug() << "<=====|TCP-SENDER-" << ip <<"|=====>";
    QTcpSocket *socket = _tcpServer->getSocketForIP(ip);

    if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
        qWarning() << "Socket non disponible ou déconnecté pour l'IP:" << ip;
        return;
    }

    QJsonObject jsonObj;
    jsonObj["Ordre"] = ordre;
    if (ordre == 2) {
        qDebug() << "Ordre = 2 donc envoie nbrTOM :" << nbrTOM;
        jsonObj["nbrTOM"] = nbrTOM;
    }

    QJsonDocument doc(jsonObj);
    QByteArray message = doc.toJson(QJsonDocument::Compact) + '\n';

    socket->write(message);
    socket->flush();
    qDebug() << "Message TCP envoyé à" << ip;
    qDebug() << "Données:" << message;
}
