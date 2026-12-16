#pragma once
#include "libs/transport/Links.h"
#include <QElapsedTimer>
#include <QTimer>

class Station : public QObject {
    Q_OBJECT

    Q_PROPERTY(bool running READ running NOTIFY changed)
    Q_PROPERTY(bool tcp READ tcp NOTIFY changed)
    Q_PROPERTY(bool writable READ writable NOTIFY changed)
    Q_PROPERTY(bool antPolling READ antPolling WRITE setAntPolling NOTIFY pollingChanged)
    Q_PROPERTY(bool modemPolling READ modemPolling WRITE setModemPolling NOTIFY pollingChanged)
    Q_PROPERTY(QVariantMap data READ data NOTIFY changed)
    Q_PROPERTY(QVariantMap config READ config NOTIFY settingsChanged)
    Q_PROPERTY(QVariantList satellites READ satellites CONSTANT)
    Q_PROPERTY(QVariantList history READ history NOTIFY sampled)
    Q_PROPERTY(QStringList logs READ logs NOTIFY logged)
    Q_PROPERTY(QString elapsedText READ elapsedText NOTIFY sampled)
    Q_PROPERTY(quint64 received READ received NOTIFY sampled)
    Q_PROPERTY(quint64 sent READ sent NOTIFY sampled)
public:
    explicit Station(const QString &configDirectory = {});
    ~Station() override;

    QString elapsedText() const;
    quint64 received() const { return links.received(); }
    quint64 sent() const { return links.sent(); }
    bool running() const { return active; }
    bool tcp() const { return active && links.tcpReady(); }
    bool writable() const { return active && controlAllowed; }
    bool antPolling() const { return queryA; }
    bool modemPolling() const { return queryM; }
    void setAntPolling(bool enabled);
    void setModemPolling(bool enabled);
    Q_INVOKABLE QStringList localAddresses() const;
    QVariantMap data() const { return values; }
    QVariantMap config() const { return preferences; }
    QVariantList satellites() const { return stars; }
    QVariantList history() const { return samples; }
    QStringList logs() const { return events; }
    Q_INVOKABLE bool saveConfig(QVariantMap cfg,bool showNotice=true);
    Q_INVOKABLE void start(bool allowControl=false);
    Q_INVOKABLE void stop();
    Q_INVOKABLE void readGroup(QString group);
    Q_INVOKABLE bool apply(QString action,QStringList params,QString password);
    Q_INVOKABLE void clearLog();
    Q_INVOKABLE void exportLog();
signals:
    void changed();
    void settingsChanged();
    void pollingChanged();
    void groupReceived(QString group);
    void modemSettingsSent(QString group);
    void sessionReset();
    void sampled();
    void logged();
    void message(QString text,bool error);
private:
    void log(QString event);
    void tick();
    void queryModem();
    void sample();
    void ingest(bool ant,const QByteArray &bytes);
    bool transmit(bool ant,const QByteArray &bytes);
    Links links;
    QTimer timer,modemTimer;
    QString networkFile;
    bool queryA=false,queryM=false;
    quint64 modemCycle=0;
    int antCycle=0;
    QElapsedTimer clock;
    QElapsedTimer uptime;
    QVariantMap values, preferences;
    QVariantList samples,stars;
    QStringList events;
    int step=0;
    qint64 lastA=-10000,lastM=-10000;
    struct Expiry { qint64 deadline; bool antenna; bool polled; };
    QMap<QString,Expiry> expires;
    bool active=false,controlAllowed=false,moving=false;
};
