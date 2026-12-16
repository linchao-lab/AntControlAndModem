#include "libs/ui/Station.h"
#include "Loopback.h"
#include "libs/protocol/Protocol.h"
#include <QCoreApplication>
#include <QDebug>
#include <QTemporaryDir>
#include <QSettings>
#include <QThread>

static bool waitFor(const std::function<bool()> &ready)
{
    QElapsedTimer deadline;
    deadline.start();
    while (!ready() && deadline.elapsed()<3000) {
        QCoreApplication::processEvents();
        QThread::msleep(5);
    }
    return ready();
}
#define CHECK(expr) if (!(expr)) { qCritical()<<__LINE__<<#expr; return 1; }
int main(int argc,char **argv)
{
    QCoreApplication app(argc,argv);
    QTemporaryDir tmp;
    CHECK(tmp.isValid())
    QCoreApplication::setOrganizationName("GainStarTests");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    QByteArray b="junk#bad#gain,buc state,0,0,0,21,37,15*f";
    CHECK(Protocol::extract(b,true).isEmpty())
    b+="f\r\n#gain,filter,1,2,3,4*ff";
    auto frames=Protocol::extract(b,true);
    CHECK(frames.size()==2)
    CHECK(Protocol::antenna(frames.first())["temp"]==37)
    CHECK(Protocol::antenna(frames.last())["filter2"]==3)
    CHECK(Protocol::antenna("#gain,buc state,1,2*ff").isEmpty())
    CHECK(Protocol::antenna("#gain,filter,1,2,3,4*zz").isEmpty())
    CHECK(Protocol::antenna("#gain,calib ant,1,2,3,4,5,6*ff")["cal3"]==3)
    CHECK(Protocol::antenna("#gain,ref search,12745,110.5,0,3,1000,2,2*ff")["ref3"]=="1000")
    b="C 11.4 10.2\r\nV QL";
    CHECK(Protocol::extract(b,false).size()==1 && b=="V QL")
    CHECK(Protocol::modem("T 1200500000 2048000 1450000000 3400000")["rxB"]==1200.5)
    CHECK(Protocol::modem("V QLNB 1").isEmpty())
    QString error;
    CHECK(Protocol::command("mH",{"1200.5","2048"},"",error)=="h 1.2005e+09 2.048e+06\r\n")
    CHECK(Protocol::command("identity",{"X","Y"},"",error).isEmpty())
    CHECK(Protocol::command("gain",{"1\r\n"},"",error)=="#gain,set buc gain,1*ff\r\n")
    CHECK(Protocol::command("angle",{"nan","1","1","1"},"",error).isEmpty())
    CHECK(Protocol::command("mE",{"-12.5","-0.1"},"",error)=="e -125 -1\r\n")
    CHECK(Protocol::command("mE",{"-40","0"},"",error)=="e -400 0\r\n")
    CHECK(Protocol::command("mE",{"-41","0"},"",error).isEmpty())
    CHECK(Protocol::command("mE",{"-0.12","0"},"",error)=="e -1 0\r\n")
    CHECK(Protocol::command("mEB",{"-0.12","-41"},"",error)=="e -1.2 -410\r\n")
    CHECK(Protocol::command("mEB",{"bad","-10"},"",error).isEmpty())
    CHECK(Protocol::modem("E -125 -1")["levelM"]==-12.5)
    CHECK(Protocol::command("mT",{"1234.25","2048","1450.5","1024"},"",error)=="t 1.23425e+09 2.048e+06 1.4505e+09 1.024e+06\r\n")
    CHECK(Protocol::command("mTRx",{"1234.25","2048","1450.5","1024"},"",error)=="t 1234.25 2048 1450.5 1024\r\n")
    CHECK(Protocol::command("mLNB",{"1","0"},"",error)=="v LNB 1 0\r\n")
    CHECK(Protocol::command("mBUC",{"0","1"},"",error)=="v BUC 0 1\r\n")
    CHECK(Protocol::command("mCSW",{"1","1"},"",error)=="v CSW 1 1\r\n")
    CHECK(Protocol::modem("V I S1 1.1.1.1 255.0.0.0 2.1.1.1 255.0.0.0")["ipB"]=="2.1.1.1")
    CHECK(Protocol::modem("V DR 21")["loss"]==21)
    CHECK(Protocol::modem("Y 1 0 1 1 0")["carrierM"]==0)
    CHECK(Protocol::modem("V MOD QPSK 1/2 8PSK 2/3")["modB"]=="8PSK")
    CHECK(Protocol::modem("V DEMOD QPSK 1/2 8PSK 2/3")["decM"]=="1/2")
    CHECK(Protocol::modem("V QBUC 0 1")["buc10"]==1)
    CHECK(Protocol::encode("search",{"12745","-110.5","1","0","0"},error)=="#gain,auto search,12745,-110.5,1,3,0,1,2*ff")
    CHECK(Protocol::encode("search",{"18505.8","110.5","2","36000","1"},error)=="#gain,auto search,18505.8,110.5,0,2,36000,2,1*ff")
    CHECK(Protocol::encode("angle",{"100","40","2","3"},error)=="#gain,manual control ang,100,40,2,3*ff")
    for (int axis=1;axis<=8;++axis)
        CHECK(Protocol::encode("velocity",{QString::number(axis),"1"},error)==Protocol::gain("manual control vel,"+QString::number(axis)+",1"))
    CHECK(Protocol::encode("cal",{"1","2","3","4","5","6","7"},error)==Protocol::gain("set calib ant,1,2,3,4,5,6,7,1"))
    CHECK(Protocol::encode("cal",{"1","2","3","4","5","6"},error)==Protocol::gain("set calib ant,1,2,3,4,5,6,0"))
    CHECK(Protocol::command("cal",{"1","2","3","4","5","6"},"",error).isEmpty())
    CHECK(Protocol::antenna("#gain,calib ant,1,2,3,4,5,6,*ff")["calCount"]==6)
    CHECK(Protocol::antenna("#gain,calib ant,1,2,3,4,5,6,7*ff")["calCount"]==7)
    CHECK(Protocol::antenna("#gain,calib ant,1,2,3,4,5*ff").isEmpty())
    CHECK(Protocol::encode("imu",{"1","2","3"},error)==Protocol::gain("set calib adu,1,2,3"))
    CHECK(Protocol::encode("ref",{"12745","110.5","1","0","2"},error)=="#gain,set ref search,12745,110.5,1,0,2*ff")
    CHECK(Protocol::encode("threshold",{"4.5"},error)==Protocol::gain("set catch threshold,4.5"))
    CHECK(Protocol::encode("filter",{"1","2","",""},error)==Protocol::gain("set filter,1,2,0,0"))
    CHECK(Protocol::encode("identity",{"ABC01","VT65-Ku-A"},error)==Protocol::gain("set device info,ABC01,VT65-Ku-A"))
    CHECK(Protocol::encode("location",{"116.5","40"},error)==Protocol::gain("set location,116.5,40"))
    CHECK(Protocol::encode("output",{"1"},error)==Protocol::gain("set buc on"))
    CHECK(Protocol::encode("output",{"0"},error)==Protocol::gain("set buc off"))
    CHECK(Protocol::antenna("#gain,filter,1,2*ff")["filter3"]==0)
    CHECK(Protocol::antenna("#gain,calib ant,1,2,3,4,5,6,7*ff")["cal6"]==7)
    CHECK(Protocol::antenna("#gain,calib adu,0,0,-1.5*ff")["imu2"]==-1.5)
    CHECK(Protocol::antenna("#gain,device info,XX,Ku*ff")["identity1"]=="Ku")
    CHECK(Protocol::antenna("#gain,catch threshold,4.5*ff")["threshold0"]==4.5)
    Station s(tmp.path());
    CHECK(!s.running() && !s.writable() && s.data().isEmpty() && s.history().isEmpty())
    CHECK(s.received()==0 && s.sent()==0)
    CHECK(!s.apply("angle",{"120","45","1","2"},"") && s.data().isEmpty())
    s.stop();
    CHECK(s.data().isEmpty() && s.history().isEmpty() && !s.running())
    QUdpSocket antenna,modem;
    CHECK(antenna.bind(QHostAddress::LocalHost,0))
    CHECK(modem.bind(QHostAddress::LocalHost,0))
    const auto port=loopbackPort();
    CHECK(port)
    QVariantMap cfg{{"local","127.0.0.1"},{"port",port},{"antenna","127.0.0.1"},
                    {"remote",antenna.localPort()},{"modem","127.0.0.1"}};
    CHECK(s.saveConfig(cfg))
    Station saved(tmp.path());
    CHECK(saved.config()["port"].toUInt()==port && saved.config()["modemPort"].toUInt()==6004)
    s.start(false);
    if (!s.running()) qWarning()<<port<<s.logs().first();
    CHECK(s.running() && !s.writable())
    CHECK(!s.apply("angle",{"1","2","3","4"},""))
    QTcpSocket stream;
    stream.connectToHost(QHostAddress::LocalHost,port);
    CHECK(s.antPolling() && !s.modemPolling())
    CHECK(waitFor([&]{return s.tcp() && antenna.hasPendingDatagrams();}))
    CHECK(!stream.canReadLine())
    s.setModemPolling(true);
    CHECK(waitFor([&]{return s.tcp() && antenna.hasPendingDatagrams() && stream.canReadLine();}))
    CHECK(stream.readLine().startsWith("v "))
    QByteArray query(128,0);
    query.resize(antenna.readDatagram(query.data(),query.size()));
    CHECK(query=="#gain,get system state*ff\r\n")
    antenna.writeDatagram("#gain,system state,1,2,3,4,5,6,7,8,3,10,11,12,13,14,15,2,17,18,19,2,21,0,3,0*ff",QHostAddress::LocalHost,port);
    modem.writeDatagram("C 10.2 11.3\r\n",QHostAddress::LocalHost,port);
    stream.write("V QLNB 1 0\r\n");
    CHECK(waitFor([&]{return s.data()["az"]==5 && s.data()["snrM"]==10.2 && s.data()["lnbV"]==1;}))
    CHECK(s.config()["modemPort"]==modem.localPort())
    CHECK(s.received()>60 && s.sent()>=quint64(query.size()))
    s.setAntPolling(false);
    s.setModemPolling(false);
    QElapsedTimer pause;
    pause.start();
    while (pause.elapsed()<5100) { QCoreApplication::processEvents(); QThread::msleep(10); }
    CHECK(s.data()["az"]==5 && s.data()["lnbV"]==1 && !s.data().contains("snrM"))
    CHECK(!s.data()["antOnline"].toBool() && !s.data()["modemOnline"].toBool())
    s.setAntPolling(true);
    s.setModemPolling(true);
    CHECK(waitFor([&]{return !s.data().contains("az") && !s.data().contains("lnbV");}))
    while (antenna.hasPendingDatagrams()) antenna.readDatagram(nullptr,0);
    stream.disconnectFromHost();
    CHECK(waitFor([&]{return !s.tcp();}))
    s.stop();
    s.start(true);
    CHECK(s.received()==0 && s.sent()==0)
    CHECK(s.antPolling() && !s.modemPolling())
    s.setAntPolling(false);
    stream.connectToHost(QHostAddress::LocalHost,port);
    CHECK(waitFor([&]{return s.tcp();}))
    stream.readAll();
    CHECK(s.apply("mH",{"1200.500","2048"},""))
    CHECK(waitFor([&]{return stream.canReadLine();}))
    CHECK(stream.readLine()=="h 1.2005e+09 2.048e+06\r\n")
    CHECK(s.apply("mT",{"1234.25","2048","1450.5","1024"},""))
    CHECK(waitFor([&]{return stream.canReadLine();}))
    CHECK(stream.readLine()=="t 1.23425e+09 2.048e+06 1.4505e+09 1.024e+06\r\n")
    CHECK(s.apply("mTRx",{"1234.250","2048","1450.50","1024"},""))
    CHECK(waitFor([&]{return stream.canReadLine();}))
    CHECK(stream.readLine()=="t 1234.25 2048 1450.5 1024\r\n")
    CHECK(s.apply("mE",{"-12.5","-10"},""))
    CHECK(waitFor([&]{return stream.canReadLine();}))
    CHECK(stream.readLine()=="e -125 -100\r\n")
    CHECK(s.apply("mCSW",{"1","0"},""))
    CHECK(waitFor([&]{return stream.canReadLine();}))
    CHECK(stream.readLine()=="v CSW 1 0\r\n")
    CHECK(s.data()["carrierMSet"]==1 && !s.data().contains("carrierM"))
    modem.writeDatagram("Y 1 0 1 1 0\r\n",QHostAddress::LocalHost,port);
    CHECK(waitFor([&]{return s.data().contains("carrierB");}))
    CHECK(!s.data().contains("carrierMSet") && s.data()["carrierM"]==0 && s.data()["carrierB"]==1)
    CHECK(s.apply("search",{"12745.000","110.50","0","0","0"},""))
    CHECK(waitFor([&]{return antenna.hasPendingDatagrams();}))
    QByteArray searchPacket(128,0);
    searchPacket.resize(antenna.readDatagram(searchPacket.data(),searchPacket.size()));
    CHECK(searchPacket=="#gain,auto search,12745,110.5,0,3,0,1,2*ff")
    CHECK(s.apply("gain",{"56"},""))
    CHECK(waitFor([&]{return antenna.hasPendingDatagrams();}))
    for (int n=0;n<2;n++) {
        CHECK(waitFor([&]{return antenna.hasPendingDatagrams();}))
        QByteArray wire(128,0);
        wire.resize(antenna.readDatagram(wire.data(),wire.size()));
        CHECK(wire=="#gain,set buc gain,56*ff\r\n")
    }
    CHECK(s.writable() && s.apply("velocity",{"1","0.5"},""))
    CHECK(!s.antPolling() && !s.modemPolling())
    CHECK(!s.apply("velocity",{"1","55"},""))
    s.stop();
    CHECK(!s.writable() && s.data().isEmpty())
    return 0;
}
