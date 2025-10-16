#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include "capp.h"

CApp::CApp(QObject *parent)
    : QObject(parent)
{
    init();
}

CApp::~CApp()
{
    if (_dbReader) {
        _dbReader->requestInterruption();
        _dbReader->wait();
        delete _dbReader;
    }
    if (_tcpThread) {
        _tcpThread->quit();
        _tcpThread->wait();
        delete _tcpThread;
    }
    delete _tcpSender;
    if (_connectThread) {
        _connectThread->quit();
        _connectThread->wait();
        delete _connectThread;
    }
    delete _connectChecker;
}

void CApp::onConfigUpdated(QString etat, QString options, QString ptsRecolte, QString nbrTOM)
{
    static int _etatPrecedent = -1; // Stocke l'état précédent (-1 pour garantir un premier envoi)
    this->_etat = etat;  //0=stopped ; 1=running ; 2=paused ; 3=loading (countdown)
    this->_options = options;
    this->_ptsRecolte = ptsRecolte;
    this->_nbrTOM = nbrTOM;

    //Ordre à envoyé selon Etat?
    //1=Envoie demande info,
    //2=Initialiser, (loading = 3)
    //6=Pause, (stopped & paused = 0 & 2)
    //7=Continue (running = 1)
    int currentEtat = _etat.toInt();
    QStringList ipList = _dbReader->getAllIPs(); // Récupère toutes les IPs

    if (currentEtat != _etatPrecedent) {
        for (const QString &ip : ipList) {
            switch (currentEtat) {
                case 0: //Envoie ordre 6 pour mise en pause
                case 2:
                    sendMsgTCP(ip, 6); // Envoie l'ordre 6 à chaque IP
                    qDebug() << "Ordre 6 envoyé à l'IP :" << ip;
                    break;
                case 1:  //Envoie ordre 7 pour continuer/commencer le jeu
                    sendMsgTCP(ip, 7); // Envoie l'ordre 7 à chaque IP
                    qDebug() << "Ordre 7 envoyé à l'IP :" << ip;  
                    break;
                case 3: //Envoie Ordre 2 pour initialisation
                    sendMsgTCP(ip, 2, _nbrTOM); // Envoie l'ordre 2 à chaque IP
                    qDebug() << "Ordre 2 envoyé à l'IP :" << ip;
                    break;
            } //sw
        } // for
        _etatPrecedent = currentEtat;
    } // if
} // method

void CApp::onInfoUpdated(QString type, QString ip, QString stockage, QString status, QString couleur, QString progression, QString nbrCollision, QString ipTOM)
{
    this->_type = type;
    this->_ip = ip;
    this->_stockage = stockage;
    this->_status = status; //Reception par SuperViseur : 1 = Information, 2= Remplissage, 3= récupéré, 4=StopRemplissage,5= Collision/Choc
    this->_couleur = couleur; //1=vert, 2=jaune, 3=noir, 4=bleu
    this->_progression = progression;
    this->_nbrCollision = nbrCollision;
    this->_ipTOM = ipTOM;

    qDebug() << "<=====|MAJ-INFO-" << _ip <<"|=====>";


    if (_type == "BOM") {
        _connected = "1";
        //qDebug() << "IP envoyé à bdd:" << _ip;
        switch (_status.toInt()) {
            case 1: //Information
                _dbReader->insertDB("BOM", QVariantList{_progression, _couleur, _status, _connected, _nbrCollision, _ip});
                break;
            case 2: //Remplissage (vérification TOM stockage)
                if (_dbReader->checkTOM(_ipTOM)) {
                    qDebug() << "Remplissage en cours de BOM (" << _ip << ") qui vide TOM (" << _ipTOM << ")";
                    sendMsgTCP(_ipTOM, 3);
                } else {
                    qDebug() << "Remplissage en cours intérronpu : TOM (" << _ipTOM << ") déjà vide.";
                    sendMsgTCP(_ip, 5);
                }
                break;
            case 3: //Récupéré
                _stockage = "0";
                _dbReader->insertDB("BOM", QVariantList{_progression, _couleur, _status, _connected, _nbrCollision, _ip});
                _dbReader->insertDB("TOM", QVariantList{_stockage, _couleur, _connected, _ipTOM});
                sendMsgTCP(_ipTOM, 4);
                break;
            case 4: //Stop Remplissage
                sendMsgTCP(_ipTOM, 2);
                break;
            case 5:  //Collision/choc
                _dbReader->insertDB("BOM", QVariantList{_progression, _couleur, _status, _connected, _nbrCollision, _ip});
                break;
            default:
                qDebug() << "Status BOM inconnu :" << _status;
                break;
        } // sw
    } // if BOM

    if (_type == "TOM") {
        int _connected = 1;
        _dbReader->insertDB("TOM", QVariantList{_stockage, _couleur, QString::number(_connected), _ip});
    }
    
}

void CApp::init() {
    // Initialisation de la base de données
    _dbReader = new CDatabase(this);
    //udpReader = new CUDPReader;

    // Démarrer le thread UDP
    //udpThread = new QThread(this);
    //CUDPReader *udpReader = new CUDPReader();
    //udpReader->moveToThread(udpThread);

    // Démarrage du serveur TCP dans un thread
    _tcpServer = new CTcpServer;
    _tcpThread = new QThread(this);
    _tcpServer->moveToThread(_tcpThread);

    // Connexion du signal de démarrage
    connect(_tcpThread, &QThread::started, [=]() {
        _tcpServer->startServer(5005);
    });

    connect(_tcpServer, &CTcpServer::infoUpdated, this, &CApp::onInfoUpdated);
    // Nettoyage du thread quand il se termine
    connect(_tcpThread, &QThread::finished, _tcpServer, &QObject::deleteLater);
    _tcpThread->start();
    // Création du sender TCP
    _tcpSender = new CTcpSender(_tcpServer, this);
    _tcpSender->moveToThread(_tcpThread);
    // connecte
    connect(this, &CApp::sendTcpMessageRequested, _tcpSender, &CTcpSender::sendMessage);


    // Connexion pour les mises à jour de configuration
    connect(_dbReader, &CDatabase::configUpdated, this, &CApp::onConfigUpdated);
    _dbReader->start();

    _connectChecker = new CConnectChecker(_dbReader);
    _connectChecker->start();

}

void CApp::sendMsgTCP(const QString &ip, int ordre, const QString &extraData)
{
    //Ordre info :
    //1=Envoie demande info,
    //2=Initialiser,
    //3=Remplissage en cours (TOM),
    //4=Vide-toi (TOM),
    //5=TOM déjà vidé (BOM),
    //6=Pause,
    //7=Continue
    emit sendTcpMessageRequested(ip, ordre, extraData);
}
