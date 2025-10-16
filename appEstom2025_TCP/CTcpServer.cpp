// CTcpServer.cpp
#include "CTcpServer.h"

CTcpServer::CTcpServer(QObject *parent) : QTcpServer(parent) {}

void CTcpServer::startServer(quint16 port) {
    if (!this->listen(QHostAddress::Any, port)) {
        qDebug() << "Server TCP n'a pas démarré!";
    } else {
        qDebug() << "Server TCP démarré sur le port" << port;
    }
}

QTcpSocket *CTcpServer::getSocketForIP(const QString &ip) const
{
    //qDebug() << "Recherche de socket pour l'ip: " << ip;
    //qDebug() << "Ips disponibles dans socketMap: " << socketMap.keys();
    return socketMap.value(ip, nullptr);
}

void CTcpServer::incomingConnection(qintptr socketDescriptor) {
    QMetaObject::invokeMethod(this, [=]() {
        QTcpSocket *clientSocket = new QTcpSocket(); // Pas de parent ici !

        if (!clientSocket->setSocketDescriptor(socketDescriptor)) {
            qDebug() << "Erreur de socket TCP !";
            clientSocket->deleteLater();
            return;
        }

        // Adresse IP du client connecté
        QString senderIP = clientSocket->peerAddress().toString();
        if (senderIP.startsWith("::ffff:")) {
            senderIP = senderIP.right(senderIP.length() - 7);
        }
        qDebug() << "Nouvelle connexion TCP de:" << senderIP;

        // Stockage temporaire uniquement si socket est en ConnectedState
        if (clientSocket->state() == QAbstractSocket::ConnectedState) {
            socketMap[senderIP] = clientSocket;
        } else {
            connect(clientSocket, &QTcpSocket::connected, this, [=]() {
                qDebug() << "Connexion confirmée pour:" << senderIP;
                socketMap[senderIP] = clientSocket;
            });
        }

        QByteArray *buffer = new QByteArray;

        connect(clientSocket, &QTcpSocket::readyRead, this, [=]() {
            buffer->append(clientSocket->readAll());

            if (!buffer->contains('\n')) return;

            QList<QByteArray> messages = buffer->split('\n');
            for (int i = 0; i < messages.size() - 1; ++i) {
                QByteArray message = messages[i].trimmed();
                if (message.isEmpty()) continue;

                qDebug() << "<=====|TCP-REQUEST-" << senderIP <<"|=====>";
                qDebug() << "Message TCP reçu:" << message;

                QJsonParseError parseError;
                QJsonDocument doc = QJsonDocument::fromJson(message, &parseError);

                if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
                    qWarning() << "Erreur JSON TCP:" << parseError.errorString();
                    continue;
                }

                QJsonObject jsonObj = doc.object();

                QString stockage = jsonObj.value("Stockage").toString();
                QString couleur = jsonObj.value("Couleur").toString();
                QString progression = jsonObj.value("Progression").toString();
                QString nbrCollision = jsonObj.value("NbrCollision").toString();
                QString status = jsonObj.value("Status").toString();
                QString ipTOM = jsonObj.value("ipTOM").toString();
                QString type = jsonObj.value("Type").toString();

                QString senderIP = clientSocket->peerAddress().toString();
                if (senderIP.startsWith("::ffff:")) {
                    senderIP = senderIP.right(senderIP.length() - 7);
                }

                qDebug() << "Stockage" << stockage;
                qDebug() << "Couleur" << couleur;
                qDebug() << "Progression" << progression;
                qDebug() << "NbrCollision" << nbrCollision;
                qDebug() << "Status" << status;
                qDebug() << "ipTOM" << ipTOM;
                qDebug() << "Type" << type;

                emit infoUpdated(type, senderIP, stockage, status, couleur, progression, nbrCollision, ipTOM);
            }

            *buffer = messages.last();
        });

        connect(clientSocket, &QTcpSocket::disconnected, clientSocket, &QTcpSocket::deleteLater);
    }, Qt::QueuedConnection);
}
