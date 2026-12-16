#pragma once
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QVariantMap>

class Links : public QObject {
    Q_OBJECT
public:
    QString open(const QVariantMap &settings);
    void close();
    bool tcpReady() const { return client && client->state()==QAbstractSocket::ConnectedState; }
    bool send(bool antenna,const QByteArray &bytes);
    quint64 received() const { return rxBytes; }
    quint64 sent() const { return txBytes; }
    static bool valid(const QVariantMap &settings);
signals:
    void frame(bool antenna,QByteArray bytes);
    void connectionChanged();
    void modemPortDetected(quint16 port);
private:
    void receive(QByteArray &buffer,const QByteArray &chunk,bool antenna);
    QUdpSocket udp;
    QTcpServer server;
    QTcpSocket *client=nullptr;
    QHostAddress ant,modem;
    quint16 port=0,modemPort=0;
    quint64 rxBytes=0,txBytes=0;
    QByteArray antBuf,modemBuf,stream;
};
