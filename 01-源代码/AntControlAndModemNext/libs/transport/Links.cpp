#include "Links.h"
#include "libs/protocol/Protocol.h"
#include <QNetworkDatagram>

bool Links::valid(const QVariantMap &s)
{
    for (auto key:{"local","antenna","modem"}) {
        QHostAddress ip(s[key].toString());
        if (ip.protocol()!=QAbstractSocket::IPv4Protocol || ip.isMulticast() ||
            ip==QHostAddress::Broadcast || (ip==QHostAddress::AnyIPv4 && QByteArray(key)!="local")) return false;
    }
    for (auto key:{"port","remote","modemPort"}) if (!s[key].toString().toUShort()) return false;
    return true;
}

QString Links::open(const QVariantMap &s)
{
    close();
    rxBytes=txBytes=0;
    if (!valid(s)) return "请检查 IPv4 地址与端口";
    const QHostAddress local(s["local"].toString());
    quint16 p=s["port"].toUInt();
    ant.setAddress(s["antenna"].toString());
    modem.setAddress(s["modem"].toString());
    port=s["remote"].toUInt();
    modemPort=s["modemPort"].toUInt();
    if (!udp.bind(local,p)) return "UDP · "+udp.errorString();
    if (!server.listen(local,p)) { udp.close(); return "TCP · "+server.errorString(); }
    connect(&udp,&QUdpSocket::readyRead,this,[this]{
        while (udp.hasPendingDatagrams()) {
            const auto d=udp.receiveDatagram();
            if (d.senderAddress()==ant && d.senderPort()==port) receive(antBuf,d.data(),true);
            else if (d.senderAddress()==modem) {
                if (d.senderPort()>0 && modemPort!=d.senderPort()) {
                    modemPort=d.senderPort();
                    modemBuf.clear();
                    emit modemPortDetected(modemPort);
                }
                receive(modemBuf,d.data(),false);
            }
        }
    });
    connect(&server,&QTcpServer::newConnection,this,[this]{
        while (server.hasPendingConnections()) {
            auto *peer=server.nextPendingConnection();
            if (peer->peerAddress()!=modem || client) { peer->abort(); peer->deleteLater(); continue; }
            client=peer;
            connect(peer,&QTcpSocket::disconnected,this,[this,peer]{
                client=nullptr;
                stream.clear();
                peer->deleteLater();
                emit connectionChanged();
            });
            connect(peer,&QTcpSocket::readyRead,this,[this,peer]{ receive(stream,peer->readAll(),false); });
            emit connectionChanged();
        }
    });
    return {};
}

void Links::receive(QByteArray &buffer,const QByteArray &chunk,bool antenna)
{
    rxBytes+=chunk.size();
    buffer+=chunk;
    for (const auto &f:Protocol::extract(buffer,antenna)) emit frame(antenna,f);
}

void Links::close()
{
    if (client) {
        client->disconnect(this);
        client->abort();
        client->deleteLater();
        client=nullptr;
    }
    server.disconnect(this);
    udp.disconnect(this);
    server.close();
    udp.close();
    antBuf.clear();
    modemBuf.clear();
    stream.clear();
}

bool Links::send(bool antenna,const QByteArray &bytes)
{
    qint64 accepted=-1;
    if (antenna && udp.state()==QAbstractSocket::BoundState)
        accepted=udp.writeDatagram(bytes,ant,port);
    else if (!antenna && tcpReady() && client->bytesToWrite()<65536)
        accepted=client->write(bytes);
    if (accepted>0) txBytes+=accepted;
    return accepted==bytes.size();
}
