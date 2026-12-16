#include "Station.h"
#include "libs/protocol/Protocol.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>
#include <QSaveFile>
#include <QNetworkInterface>

namespace {
const QMap<QString,QString> networkKeys{
    {"local","lastLocal_IP"},{"port","lastLocal_Port"},{"antenna","lastAnt_IP"},
    {"remote","lastAnt_Port"},{"modem","lastFD_IP"},{"modemPort","lastFD_Port"}
};

QString legacyUserConfigDir()
{
    const QString root=qEnvironmentVariable("LOCALAPPDATA");
    if (root.isEmpty())
        return {};
    return root+QStringLiteral("/GainStar/AntControlAndModemNext");
}

QString configDirectoryFor(const QString &requested)
{
    if (!requested.isEmpty())
        return requested;
    const QString beside=QCoreApplication::applicationDirPath();
    QFile probe(beside+"/.station-write-probe");
    if (probe.open(QIODevice::WriteOnly)) {
        probe.close();
        probe.remove();
        return beside;
    }
    const QString user=QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    if (user.isEmpty())
        return beside;
    QDir().mkpath(user);
    const QString legacy=legacyUserConfigDir();
    for (const QString &name:QStringList{"ThisConfig.ini","AntConfig.ini"}) {
        const QString dest=user+"/"+name;
        if (QFile::exists(dest))
            continue;
        if (QFile::exists(beside+"/"+name))
            QFile::copy(beside+"/"+name,dest);
        else if (!legacy.isEmpty() && QFile::exists(legacy+"/"+name))
            QFile::copy(legacy+"/"+name,dest);
    }
    return user;
}
}

Station::Station(const QString &configDirectory)
{
    uptime.start();
    const QString dir=configDirectoryFor(configDirectory)+"/";
    networkFile=dir+"ThisConfig.ini";
    QSettings ini(networkFile,QSettings::IniFormat);
    ini.beginGroup("ThisSet");
    preferences={{"local","192.168.1.1"},{"port",6003},{"antenna","192.168.1.3"},
                 {"remote",6003},{"modem","192.168.1.4"},{"modemPort",6004}};
    QSettings saved;
    QSettings legacySaved(QSettings::NativeFormat,QSettings::UserScope,
                          QStringLiteral("GainStar"),QStringLiteral("AntControlAndModemNext"));
    // Honour settings from the first Next build until this installation saves its INI.
    for (auto it=preferences.begin();it!=preferences.end();++it) {
        const auto key=networkKeys.value(it.key());
        it.value()=ini.value(key,it.value()).toString().trimmed();
        if (!ini.value("savedByNext",false).toBool()) {
            QVariant v=saved.value("network/"+it.key());
            if (!v.isValid())
                v=legacySaved.value("network/"+it.key());
            if (v.isValid())
                it.value()=v.toString().trimmed();
        }
    }
    if (!QFile::exists(networkFile)) saveConfig(preferences,false);
    if (!QFile::exists(dir+"AntConfig.ini"))
        QFile::copy(":/defaults/AntConfig.ini",dir+"AntConfig.ini");
    QSettings sat(dir+"AntConfig.ini",QSettings::IniFormat);
    sat.beginGroup("AntSet");
    for (int i=0;i<qMin(500,sat.value("SateNum").toInt());++i) {
        auto field=[&](QString k){return sat.value("Sate"+k+QString::number(i)).toString().trimmed();};
        int pol=QStringList{"水平","垂直","左旋","右旋"}.indexOf(field("Pol"));
        const QString mode=field("Mod");
        stars.append(QVariantMap{{"name",field("Name")},{"args",QStringList{field("Bea"),field("Lon"),
                     QString::number(pol),field("Sym"),mode=="0" || mode=="1"?mode:"2"}}});
    }
    if (stars.size()<7)
        stars.append(QVariantMap{{"name","亚洲九号"},{"args",QStringList{"12250.2","122","0","0","0"}}});
    connect(&timer,&QTimer::timeout,this,&Station::tick);
    modemTimer.setTimerType(Qt::PreciseTimer);
    modemTimer.setInterval(20);
    connect(&modemTimer,&QTimer::timeout,this,&Station::queryModem);
    connect(&links,&Links::frame,this,&Station::ingest);
    connect(&links,&Links::modemPortDetected,this,[this](quint16 port){
        if (preferences["modemPort"].toUInt()==port) return;
        preferences["modemPort"]=port;
        emit settingsChanged();
    });
    connect(&links,&Links::connectionChanged,this,[this]{
        if (!tcp()) {
            for (QString k:{"carrierM","carrierB","bucV","buc10","lnbV","lnb10"}) {
                values.remove(k+"Set");
                values.remove(k);
            }
        }
        log(tcp()?"Modem TCP 已连接":"Modem TCP 已断开");
        emit changed();
    });
    auto *elapsedTimer=new QTimer(this);
    connect(elapsedTimer,&QTimer::timeout,this,[this]{ if (!active) emit sampled(); });
    elapsedTimer->start(1000);
}
Station::~Station() { stop(); }

QString Station::elapsedText() const
{
    const qint64 seconds=uptime.elapsed()/1000;
    return QString("%1:%2:%3").arg(seconds/3600,2,10,QChar('0'))
        .arg(seconds/60%60,2,10,QChar('0')).arg(seconds%60,2,10,QChar('0'));
}

QStringList Station::localAddresses() const
{
    QStringList result;
    for (const auto &ip:QNetworkInterface::allAddresses())
        if (ip.protocol()==QAbstractSocket::IPv4Protocol && !ip.isLoopback())
            result.append(ip.toString());
    result.removeDuplicates();
    return result;
}

bool Station::saveConfig(QVariantMap cfg,bool showNotice)
{
    if (active) { emit message("请先断开设备",true); return false; }
    if (!cfg.contains("modemPort")) cfg["modemPort"]=preferences["modemPort"];
    if (!Links::valid(cfg)) { emit message("请输入有效 IPv4 地址和 1–65535 端口",true); return false; }
    QSettings store(networkFile,QSettings::IniFormat);
    store.beginGroup("ThisSet");
    for (auto it=networkKeys.cbegin();it!=networkKeys.cend();++it)
        store.setValue(it.value(),cfg[it.key()]);
    store.setValue("savedByNext",true);
    store.sync();
    if (store.status()!=QSettings::NoError) { emit message("保存配置失败",true); return false; }
    preferences=cfg;
    emit settingsChanged();
    if (showNotice) emit message("网络配置已保存",false);
    return true;
}
void Station::start(bool allowControl)
{
    stop();
    const auto error=links.open(preferences);
    if (!error.isEmpty()) {
        log(error);
        emit changed();
        emit message(error,true);
        return;
    }
    controlAllowed=allowControl;
    active=true;
    clock.start();
    step=0;
    antCycle=0;
    modemCycle=0;
    setAntPolling(true);
    timer.start(250);
    log("已打开 UDP 和 TCP 监听 · 等待设备数据");
    log(controlAllowed?"已允许设备控制和参数写入":"监控模式 · 仅发送查询");
    emit changed();
    emit sampled();
}
void Station::stop()
{
    if (moving && active) transmit(true,Protocol::gain("manual control vel,0,0"));
    moving=false;
    controlAllowed=false;
    if (active) log("已断开设备");
    timer.stop();
    setAntPolling(false);
    setModemPolling(false);
    active=false;
    links.close();
    values.clear();
    samples.clear();
    expires.clear();
    lastA=lastM=-10000;
    emit sessionReset();
    emit changed();
    emit sampled();
}
void Station::setAntPolling(bool enabled)
{
    if (enabled==queryA || (!active && enabled)) return;
    queryA=enabled;
    emit pollingChanged();
}
void Station::setModemPolling(bool enabled)
{
    if (enabled==queryM || (!active && enabled)) return;
    queryM=enabled;
    if (queryM) modemTimer.start();
    else modemTimer.stop();
    emit pollingChanged();
}
void Station::queryModem()
{
    if (!tcp() || !queryM) return;
    // The legacy 20 ms schedule gives the first matching query priority.
    static constexpr struct { int period; const char *verb; } schedule[]={
        {2,"E"},{3,"H"},{5,"T"},{7,"DR"},{101,"I"},{11,"MOD"},{13,"DEMOD"},{17,"QBUC"},{19,"QLNB"}
    };
    const auto cycle=modemCycle++;
    for (auto query:schedule) {
        if (cycle%query.period) continue;
        transmit(false,QByteArray("v ")+query.verb+"\r\n");
        break;
    }
}
void Station::tick()
{
    ++step;
    if (queryA && step%2==0) {
        antCycle=(antCycle+1)%20;
        transmit(true,Protocol::gain(antCycle?"get system state":"get buc state"));
    }
    values["antOnline"]=clock.elapsed()-lastA<3500;
    values["modemOnline"]=clock.elapsed()-lastM<4500;
    for (auto it=expires.begin();it!=expires.end();) {
        const bool paused=it->polled && !(it->antenna?queryA:queryM);
        if (paused || clock.elapsed()<it->deadline) { ++it; continue; }
        values.remove(it.key());
        it=expires.erase(it);
    }
    if (step%4==0) { sample(); emit sampled(); }
    emit changed();
}
void Station::sample()
{
    samples.append(QVariant(QVariantList{values.value("snrM"),values.value("snrB")}));
    if (samples.size()>300) samples.removeFirst();
}
void Station::ingest(bool ant,const QByteArray &bytes)
{
    if (!active) return;
    const auto result=ant?Protocol::antenna(bytes):Protocol::modem(bytes);
    QString payload=QString::fromLatin1(bytes.left(512));
    if (bytes=="\x06") payload="ACK";
    if (bytes=="\x15") payload="NAK";
    log((ant?"天线  RX   ":"Modem RX   ")+payload);
    if (result.isEmpty()) return;
    values.insert(result);
    if (result.contains("state")) { lastA=clock.elapsed(); values["antOnline"]=true; }
    if (!ant) { lastM=clock.elapsed(); values["modemOnline"]=true; }
    // Keep calibration readbacks until disconnect, expire live telemetry per frame group.
    const int lifetime=!ant?(result.contains("sn")?15000:4500):result.contains("state")?3500:result.contains("pll")?12000:0;
    if (lifetime) {
        // C and Y arrive unsolicited. Pausing queries only freezes polled groups.
        const bool polled=!result.contains("snrM") && !result.contains("syncM");
        for (auto key:result.keys()) {
            expires[key]={clock.elapsed()+lifetime,ant,polled};
            if (!ant) values.remove(key+"Set");
        }
    }
    emit changed();
    if (ant && !lifetime) {
        for (const QString &group:{"cal","imu","ref","identity","filter","threshold"})
            if (result.contains(group+"0")) emit groupReceived(group);
    }
}
bool Station::transmit(bool ant,const QByteArray &bytes)
{
    bool ok=active && links.send(ant,bytes);
    log(QString(ok?"TX    ":"失败  ")+(ant?"天线   ":"Modem ")+QString::fromLatin1(bytes.trimmed()));
    return ok;
}
void Station::readGroup(QString group)
{
    if (!active || !Protocol::queries().contains(group)) return;
    bool ok=transmit(true,Protocol::gain("get "+Protocol::queries()[group]));
    emit message(!ok?"查询发送失败":"已发送查询，等待设备回传",!ok);
}
bool Station::apply(QString action,QStringList params,QString password)
{
    if (!writable()) { emit message("当前连接仅监控，未发送控制指令",true); return false; }
    if (action=="cal" && params.size()!=values.value("calCount",7).toInt()) {
        emit message("标定项数已变化，请重新读取天线标定",true);
        return false;
    }
    QString error;
    auto packet=Protocol::command(action,params,password,error);
    if (packet.isEmpty()) { emit message(error,true); return false; }
    if (!transmit(!action.startsWith('m'),packet)) {
        emit message("发送失败，请检查设备连接",true);
        return false;
    }
    if (action=="velocity") moving=params[0].toDouble()!=0;
    if ((action=="gain" || action=="output") && !transmit(true,packet)) {
        emit message("功放指令已发一次，第二次发送失败，请核对回传",true);
        return false;
    }
    // Use the requested pair for subsequent toggles until Y / QLNB / QBUC arrives.
    // Keep it separate from the last actual feedback displayed to the operator.
    static const QMap<QString,QStringList> outputs{
        {"mCSW",{"carrierM","carrierB"}},{"mLNB",{"lnbV","lnb10"}},{"mBUC",{"bucV","buc10"}}};
    if (outputs.contains(action)) {
        for (int i=0;i<2;++i) values[outputs[action][i]+"Set"]=params[i].toInt();
    }
    emit changed();
    if (action=="mH" || action=="mE" || action=="mEB" || action=="mT" || action=="mTRx")
        emit modemSettingsSent(action=="mEB"?"mE":action=="mTRx"?"mT":action);
    emit message("指令已发送，请核对设备回传",false);
    return true;
}
void Station::log(QString event)
{
    events.prepend(QTime::currentTime().toString("HH:mm:ss.zzz")+"   "+event);
    if (events.size()>500) events.removeLast();
    emit logged();
}
void Station::clearLog() { events.clear(); emit logged(); }
void Station::exportLog()
{
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    auto path=dir.filePath("AntModem-"+QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss-zzz")+".log");
    QSaveFile file(path);
    auto content=events.join("\n").toUtf8();
    bool ok=file.open(QIODevice::WriteOnly) && file.write(content)==content.size() && file.commit();
    emit message(ok?"已导出至 "+path:"无法写入文档目录",!ok);
}
