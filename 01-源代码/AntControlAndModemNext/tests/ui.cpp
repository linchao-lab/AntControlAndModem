#include "libs/ui/Station.h"
#include "Loopback.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QScreen>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QWheelEvent>

#define CHECK(expr) if (!(expr)) { qCritical()<<__LINE__<<#expr; return 1; }

static QQuickItem *itemNamed(QQuickItem *root,const QString &name)
{
    if (root->objectName()==name) return root;
    for (auto child:root->childItems())
        if (auto found=itemNamed(child,name)) return found;
    return nullptr;
}

static int visiblePanels(QQuickItem *root)
{
    if (!root || !root->isVisible()) return 0;
    const auto embedded=root->property("embedded");
    int count=embedded.isValid() && !embedded.toBool() ? 1 : 0;
    for (auto child:root->childItems()) count+=visiblePanels(child);
    return count;
}

static QQuickItem *button(QQuickItem *root,const QString &text)
{
    if (!root->isVisible()) return nullptr;
    if (root->property("text").toString()==text && root->metaObject()->indexOfSignal("clicked()")>=0)
        return root;
    for (auto child:root->childItems())
        if (auto item=button(child,text)) return item;
    return nullptr;
}
int main(int argc,char **argv)
{
    QGuiApplication app(argc,argv);
    QTemporaryDir tmp;
    CHECK(tmp.isValid())
    app.setOrganizationName("GainStarTests");
    app.setApplicationVersion(STATION_VERSION);
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    QQuickStyle::setStyle("Basic");
    CHECK(QFile::copy(app.applicationDirPath()+"/AntConfig.ini",tmp.filePath("AntConfig.ini")))
    Station station(tmp.path());
    CHECK(!station.running() && !station.tcp() && !station.writable())
    CHECK(station.data().isEmpty() && station.history().isEmpty())
    QUdpSocket antenna;
    CHECK(antenna.bind(QHostAddress::LocalHost,0))
    const auto port=loopbackPort();
    CHECK(port)
    CHECK(station.saveConfig({{"local","127.0.0.1"},{"port",port},{"antenna","127.0.0.1"},
                              {"remote",antenna.localPort()},{"modem","127.0.0.1"}}))
    CHECK(QFile::exists(tmp.filePath("ThisConfig.ini")))
    QQmlApplicationEngine engine;
    bool clean=true;
    QObject::connect(&engine,&QQmlEngine::warnings,&app,[&]{clean=false;});
    engine.rootContext()->setContextProperty("station",&station);
    engine.load(QUrl("qrc:/qml/Main.qml"));
    CHECK(!engine.rootObjects().isEmpty())
    auto window=qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    CHECK(window)
    CHECK(window->width()<=1312 && window->height()<=820)
    CHECK(qAbs(window->width()-1.6*window->height())<=33)
    auto loader=window->findChild<QObject*>("pageLoader");
    auto scroll=window->findChild<QQuickItem*>("pageScroll");
    CHECK(loader && scroll)
    window->setProperty("page",1);
    QTest::qWait(300);
    qInfo()<<"Startup antenna"<<window->screen()->availableGeometry()<<window->devicePixelRatio()
           <<window->size()<<scroll->height()<<scroll->property("contentHeight");
    if (qEnvironmentVariableIsSet("STATION_TEST_SHOTS"))
        CHECK(window->grabWindow().save(qEnvironmentVariable("STATION_TEST_SHOTS")+"/startup-antenna.png"))
    auto wheelDown=[&] {
        const QPoint pos=scroll->mapToScene(scroll->boundingRect().center()).toPoint();
        QWheelEvent wheel(pos,window->mapToGlobal(pos),{},{0,-120},Qt::NoButton,Qt::NoModifier,Qt::NoScrollPhase,false);
        wheel.setTimestamp(QDateTime::currentMSecsSinceEpoch());
        QGuiApplication::sendEvent(window,&wheel);
        QTest::qWait(300);
        qInfo()<<"Wheel"<<window->size()<<scroll->height()<<scroll->property("contentHeight")
               <<scroll->property("contentY")<<wheel.isAccepted();
    };
    auto fitsAntenna=[&] {
        auto gain=button(window->contentItem(),"设置增益");
        auto start=button(window->contentItem(),"开始寻星");
        return gain && start && scroll->property("contentHeight").toDouble()<=scroll->height()
               && !scroll->property("interactive").toBool()
               && scroll->property("contentY").toDouble()==0
               && start->mapToItem(scroll,{0,0}).y()>=0
               && gain->mapToItem(scroll,{0,gain->height()}).y()<=scroll->height();
    };
    const QSize defaultSize(1312,820);
    if (window->size()==defaultSize) {
        wheelDown();
        CHECK(fitsAntenna())
    }
    for (auto size:{QSize(960,620),QSize(1011,632),QSize(1100,688),QSize(960,740),QSize(1184,740)}) {
        window->resize(size);
        QTest::qWait(100);
        CHECK(scroll->property("contentHeight").toDouble()>scroll->height())
        CHECK(scroll->property("interactive").toBool())
        if (size==QSize(960,620) && qEnvironmentVariableIsSet("STATION_TEST_SHOTS"))
            CHECK(window->grabWindow().save(qEnvironmentVariable("STATION_TEST_SHOTS")+"/small-antenna.png"))
        wheelDown();
        CHECK(scroll->property("contentY").toDouble()>0)
        if (size==QSize(960,620)) {
            scroll->setProperty("contentY",scroll->property("contentHeight").toDouble()-scroll->height());
            QTest::qWait(80);
            auto gain=button(window->contentItem(),"设置增益");
            CHECK(gain && gain->mapToItem(scroll,{0,gain->height()}).y()<=scroll->height())
            if (qEnvironmentVariableIsSet("STATION_TEST_SHOTS"))
                CHECK(window->grabWindow().save(qEnvironmentVariable("STATION_TEST_SHOTS")+"/small-bottom.png"))
            window->resize(defaultSize);
            QTest::qWait(350);
            CHECK(fitsAntenna())
        } else {
            scroll->setProperty("contentY",0.0);
        }
    }
    window->resize(defaultSize);
    QTest::qWait(100);
    wheelDown();
    CHECK(fitsAntenna())
    window->setProperty("page",0);
    window->resize(1250,680);
    auto click=[&](const QString &label){
        auto target=button(window->contentItem(),label);
        if (!target || !target->isEnabled()) return false;
        auto pt=target->mapToScene(target->boundingRect().center()).toPoint();
        QTest::mouseClick(window,Qt::LeftButton,Qt::NoModifier,pt);
        QTest::qWait(60);
        return true;
    };
    QTest::qWait(100);
    CHECK(window->flags().testFlag(Qt::FramelessWindowHint))
    auto caption=window->findChild<QQuickItem*>("appCaption");
    auto toolbar=window->findChild<QQuickItem*>("workspaceBar");
    auto navTitle=itemNamed(window->contentItem(),"navigationTitle");
    auto pageTitle=itemNamed(window->contentItem(),"workspaceTitle");
    auto systemName=itemNamed(window->contentItem(),"systemName");
    CHECK(window->title()=="站控网管" && systemName && systemName->property("text")==window->title())
    CHECK(systemName->mapToScene({0,0}).x()<100)
    auto company=itemNamed(window->contentItem(),"companyName");
    auto version=itemNamed(window->contentItem(),"stationVersion");
    auto site=itemNamed(window->contentItem(),"companySite");
    CHECK(company && version && site && company->property("text")=="北京增益星通科技有限公司")
    CHECK(version->property("text").toString().contains(app.applicationVersion()))
    CHECK(site->mapToScene({site->width(),0}).x()<=window->width())
    auto clockTime=itemNamed(window->contentItem(),"headerClockTime");
    auto clockDate=itemNamed(window->contentItem(),"headerClockDate");
    CHECK(clockTime && clockDate && systemName->property("size")==16)
    const auto firstTime=clockTime->property("text").toString();
    CHECK(QTime::fromString(firstTime,"HH:mm:ss").isValid())
    CHECK(clockDate->property("text").toString().contains("周"))
    CHECK(caption && toolbar && toolbar->y()==caption->height() && toolbar->height()==44)
    CHECK(navTitle && navTitle->property("text")=="菜单栏" && pageTitle)
    CHECK(pageTitle->property("text")=="综合监控")
    CHECK(qAbs(pageTitle->mapToScene({0,0}).y()-navTitle->mapToScene({0,0}).y())<=1)
    for (int i=0;i<8;i++)
        CHECK(itemNamed(window->contentItem(),"resize-"+QString::number(i)))
    auto clickedItem=[&](QQuickItem *target) {
        if (!target || !target->isVisible()) return false;
        auto pt=target->mapToScene(target->boundingRect().center()).toPoint();
        QTest::mouseClick(window,Qt::LeftButton,Qt::NoModifier,pt);
        QTest::qWait(80);
        return true;
    };
    auto toggle=window->findChild<QQuickItem*>("toggleNavigation");
    CHECK(toggle && toggle->parentItem()==toolbar && toggle->height()==toolbar->height())
    CHECK(clickedItem(toggle) && window->property("narrow").toBool())
    CHECK(!navTitle->isVisible() && toggle->width()==72)
    CHECK(clickedItem(toggle) && !window->property("narrow").toBool())
    CHECK(navTitle->isVisible() && toggle->width()==176)
    auto accent=itemNamed(window->contentItem(),"navigationAccent");
    CHECK(accent && accent->y()==toolbar->y() && accent->height()==window->height()-caption->height()-30)
    auto palette=window->findChild<QQuickItem*>("paletteButton");
    const auto captures=qEnvironmentVariable("STATION_TEST_SHOTS");
    int themeIndex=0;
    for (QString theme:{"云雾白","石墨橙","青瓷绿","深海蓝"}) {
        CHECK(clickedItem(palette))
        CHECK(click(theme) && palette->property("text")==theme)
        if (!captures.isEmpty()) {
            QTest::qWait(350);
            CHECK(window->grabWindow().save(captures+"/theme-"+QString::number(themeIndex++)+".png"))
        }
    }
    CHECK(click("最大化") && window->visibility()==QWindow::Maximized)
    CHECK(click("还原") && window->visibility()==QWindow::Windowed)
    QTest::mouseDClick(window,Qt::LeftButton,Qt::NoModifier,QPoint(560,24));
    QTest::qWait(100);
    CHECK(window->visibility()==QWindow::Maximized)
    window->showNormal();
    window->resize(960,620);
    QTest::qWait(80);
    CHECK(clockDate->isVisible() && clockDate->mapToScene({clockDate->width(),0}).x()<palette->mapToScene({0,0}).x())
    CHECK(!clockDate->property("truncated").toBool() && !clockTime->property("truncated").toBool())
    CHECK(scroll->property("contentHeight").toDouble()<=scroll->property("height").toDouble()+1)
    CHECK(!navTitle->isVisible() && clickedItem(toggle) && navTitle->isVisible())
    QTest::keyClick(window,Qt::Key_Escape);
    QTest::qWait(60);
    CHECK(!navTitle->isVisible())
    CHECK(clickedItem(toggle) && navTitle->isVisible())
    QTest::mouseClick(window,Qt::LeftButton,Qt::NoModifier,QPoint(80,126));
    QTest::qWait(80);
    CHECK(!navTitle->isVisible() && window->property("page")==0)
    for (int h:{659,660,843,844,900}) {
        window->resize(1250,h);
        QTest::qWait(60);
        CHECK(scroll->property("contentHeight").toDouble()<=scroll->property("height").toDouble()+1)
    }
    window->resize(1250,680);
    QTest::qWait(80);
    CHECK(scroll->property("contentHeight").toDouble()<=scroll->property("height").toDouble()+1)
    CHECK(!station.running() && !station.sent() && !station.received())
    CHECK(click("连接设备") && window->property("page")==5)
    CHECK(!button(window->contentItem(),"模拟演示"))
    CHECK(click("保存配置"))
    auto stack=itemNamed(window->contentItem(),"noticeStack");
    CHECK(stack && stack->height()>0 && stack->y()>=caption->height() && stack->y()<caption->height()+10)
    if (!captures.isEmpty()) CHECK(window->grabWindow().save(captures+"/notice.png"))
    CHECK(clickedItem(itemNamed(stack,"closeNotice")))
    CHECK(click("连接设备") && station.running() && !station.writable())
    CHECK(click("断开连接") && !station.running())
    CHECK(!itemNamed(window->contentItem(),"deviceMode"))
    CHECK(click("允许控制"))
    CHECK(click("连接设备") && station.writable())
    window->setProperty("page",0);
    QTest::qWait(80);
    CHECK(click("天线控制") && window->property("page")==1)
    CHECK(clockTime->property("text").toString()!=firstTime)
    auto stop=button(window->contentItem(),"全部停止");
    auto connectButton=button(window->contentItem(),"断开连接");
    auto jog=button(window->contentItem(),"方位  +");
    CHECK(stop && connectButton && jog && stop->height()==32 && connectButton->height()==32)
    CHECK(jog->height()==32 && jog->width()==112)
    auto telemetry=itemNamed(window->contentItem(),"antennaTelemetry");
    auto preset=itemNamed(window->contentItem(),"satellitePreset");
    auto searchField=itemNamed(window->contentItem(),"searchInput0");
    CHECK(preset && searchField && preset->width()>=148 && qAbs(preset->width()-searchField->width())<1.1)
    CHECK(qAbs(preset->mapToScene({0,0}).x()-searchField->mapToScene({0,0}).x())<1.1)
    CHECK(searchField->property("unit")=="MHz" && searchField->property("text")=="12745")
    CHECK(clickedItem(preset))
    QTest::qWait(160);
    CHECK(preset->property("popupContentWidth").toInt()>=250)
    if (!captures.isEmpty()) CHECK(window->grabWindow().save(captures+"/presets.png"))
    QTest::keyClick(window,Qt::Key_Escape);
    QTest::qWait(150);
    CHECK(preset->mapToScene({0,preset->height()}).y()<=searchField->mapToScene({0,0}).y())
    CHECK(telemetry && telemetry->property("groups")==3)
    CHECK(telemetry->property("rows").value<QJSValue>().property("length").toInt()==15)
    window->resize(960,620);
    QTest::qWait(80);
    CHECK(telemetry->property("groups")==2 && telemetry->property("rows").value<QJSValue>().property("length").toInt()==16)
    auto selectedName=itemNamed(preset,"satellitePresetSelection");
    CHECK(selectedName && preset->property("count")==18)
    for (int i=0;i<18;++i) {
        CHECK(preset->setProperty("currentIndex",i))
        QTest::qWait(20);
        if (selectedName->property("truncated").toBool())
            qWarning()<<"Preset too wide"<<selectedName->property("text")<<preset->width();
        CHECK(!selectedName->property("truncated").toBool())
    }
    CHECK(preset->setProperty("currentIndex",0))
    CHECK(jog->height()==32 && jog->width()==112)
    window->resize(1250,680);
    QTest::qWait(80);
    CHECK(telemetry->property("groups")==3)
    auto search=button(window->contentItem(),"开始寻星");
    CHECK(search && search->height()==30)
    CHECK(pageTitle->property("text")=="天线控制" && systemName->property("text")=="站控网管")
    auto fixedPosition=pageTitle->mapToScene({0,0});
    wheelDown();
    CHECK(scroll->property("contentY").toDouble()>0 && pageTitle->mapToScene({0,0})==fixedPosition)
    scroll->setProperty("contentY",0.0);
    CHECK(station.satellites().size()==18)
    CHECK(click("查询") && !station.antPolling())
    CHECK(click("查询") && station.antPolling())
    auto confirmSend=[&]() {
        QTest::qWait(50);
        return click("确认发送");
    };
    auto sent=[&](QString part){return station.logs().join("\n").contains(part);};
    CHECK(click("开始寻星") && confirmSend() && sent("auto search,12745"))
    auto hemisphere=itemNamed(window->contentItem(),"searchChoice5");
    CHECK(hemisphere && hemisphere->property("currentIndex")==0)
    hemisphere->setProperty("currentIndex",1);
    CHECK(click("开始寻星") && confirmSend() && sent("12745,-110.5,"))
    window->setProperty("page",3);
    QTest::qWait(80);
    window->setProperty("page",1);
    QTest::qWait(80);
    CHECK(itemNamed(window->contentItem(),"searchChoice5")->property("currentIndex")==1)
    CHECK(!jog->isEnabled())
    antenna.writeDatagram("#gain,system state,1,2,3,4,5,6,7,8,3,10,11,12,13,14,15,2,17,18,19,2,21,0,3,0*ff",QHostAddress::LocalHost,port);
    QTest::qWait(100);
    CHECK(click("方位  +") && sent("manual control vel,1,0") && sent("manual control vel,0,0"))
    CHECK(click("全部停止") && station.data()["state"]==3)
    CHECK(click("断开连接") && !station.running() && station.data().isEmpty())
    CHECK(click("连接设备") && window->property("page")==5)
    auto local=itemNamed(window->contentItem(),"localAdapter");
    CHECK(local && local->property("editText")==station.config()["local"])
    auto portEdit=itemNamed(window->contentItem(),"network-port");
    auto permission=itemNamed(window->contentItem(),"allowControl");
    auto aligned=[](QQuickItem *a,QQuickItem *b) {
        return a && b && qAbs(a->mapToScene({0,0}).x()-b->mapToScene({0,0}).x())<1.1
               && qAbs(a->width()-b->width())<1.1;
    };
    CHECK(aligned(local,portEdit))
    CHECK(permission && !permission->property("checked").toBool())
    CHECK(!button(window->contentItem(),"减少界面动画") && !button(window->contentItem(),"恢复界面动画"))
    CHECK(!station.running())
    station.start(true);
    QTcpSocket peer;
    peer.connectToHost(QHostAddress::LocalHost,port);
    QTest::qWait(100);
    CHECK(station.tcp())
    window->setProperty("page",1);
    QTest::qWait(80);
    CHECK(itemNamed(window->contentItem(),"searchChoice5")->property("currentIndex")==0)
    window->setProperty("page",5);
    QTest::qWait(80);
    QTest::qWait(80);
    for (int i=0;i<6;i++) {
        window->setProperty("page",i);
        QTest::qWait(80);
        CHECK(loader->property("status").toInt()==1)
        CHECK(scroll->property("contentY").toDouble()==0)
        const int expectedPanels[]={5,4,4,3,1,2};
        CHECK(visiblePanels(qobject_cast<QQuickItem*>(loader))==expectedPanels[i])
        if (i==2 || i==3) {
            CHECK(scroll->property("contentHeight").toDouble()>scroll->height())
            CHECK(scroll->property("interactive").toBool())
            CHECK(scroll->setProperty("contentY",100.0))
            QTest::qWait(60);
            CHECK(scroll->property("contentY").toDouble()>0 && pageTitle->mapToScene({0,0})==fixedPosition)
            scroll->setProperty("contentY",0.0);
        }
        if (i>=1 && i<=3) {
            if (i==2) {
                peer.write("H 1200500000 2048000 1450000000 3400000\r\nT 1200500000 2048000 1450000000 3400000\r\n"
                           "V MOD QPSK 1/2 8PSK 2/3\r\nV DEMOD QPSK 1/2 8PSK 2/3\r\nV I S1 127.0.0.1 255.255.255.0 127.0.0.2 255.255.255.0\r\n");
            }
            window->resize(1280,800);
            QTest::qWait(200);
            if (!captures.isEmpty()) CHECK(window->grabWindow().save(captures+"/default-"+QString::number(i)+".png"))
            if (scroll->property("contentHeight").toDouble()>scroll->property("height").toDouble()+1) {
                qCritical()<<"Page overflow"<<i<<window->size()<<scroll->property("contentHeight")<<scroll->property("height");
                return 1;
            }
            if (i==2) {
                for (QString prefix:{"mH","mT"}) {
                    for(int n=0;n<(prefix=="mT" ? 4 : 2);++n) {
                        auto field=itemNamed(window->contentItem(),prefix+"Input"+QString::number(n));
                        CHECK(field)
                        auto suffix=itemNamed(field,field->objectName()+"Unit");
                        CHECK(field && suffix && field->width()>=166 && suffix->property("text")==((n%2)?"kHz":"MHz"))
                        CHECK(suffix->x()>field->width()-45 && suffix->x()+suffix->width()<field->width())
                        CHECK(!field->property("text").toString().contains("Hz"))
                    }
                }
                CHECK(station.data()["rxM"]==1200.5 && station.data()["txB"]==1450)
                window->resize(960,620);
                QTest::qWait(80);
                for (QString name:{"channelReadingsM","channelReadingsB"}) {
                    auto readings=itemNamed(window->contentItem(),name);
                    CHECK(readings && readings->property("groups")==2)
                    CHECK(readings->property("rows").value<QJSValue>().property("length").toInt()==10)
                }
            }
            window->resize(1250,680);
            QTest::qWait(80);
        }
        if (i==3) {
            auto sameRow=[&](QString l,QString r){
                auto a=itemNamed(window->contentItem(),l+"Panel");
                auto b=itemNamed(window->contentItem(),r+"Panel");
                return a && b && a->height()==b->height() && a->mapToScene({0,0}).y()==b->mapToScene({0,0}).y();
            };
            CHECK(sameRow("cal","ref") && sameRow("imu","filter"))
            CHECK(sameRow("identity","threshold") && sameRow("threshold","location"))
            CHECK(aligned(itemNamed(window->contentItem(),"refInput0"),itemNamed(window->contentItem(),"refChoice2")))
            auto filterLabel=itemNamed(window->contentItem(),"filterLabel0");
            CHECK(filterLabel && filterLabel->width()<=40 && !filterLabel->property("truncated").toBool())
            auto beaconLabel=itemNamed(window->contentItem(),"refLabel0");
            CHECK(beaconLabel && !beaconLabel->property("truncated").toBool())
            CHECK(itemNamed(window->contentItem(),"refChoice2")->property("currentIndex")==-1)
            CHECK(itemNamed(window->contentItem(),"refChoice4")->property("currentIndex")==-1)
            auto field=[&](int n){return itemNamed(window->contentItem(),"calInput"+QString::number(n));};
            for (int n=0;n<7;++n) {
                auto label=itemNamed(window->contentItem(),"calLabel"+QString::number(n));
                CHECK(label && field(n) && aligned(field(n),field(n%2)))
                auto right=label->mapToScene({label->width(),label->height()/2});
                auto left=field(n)->mapToScene({0,field(n)->height()/2});
                CHECK(right.x()<left.x() && qAbs(right.y()-left.y())<1.1)
                CHECK(!label->property("truncated").toBool())
            }
        }
        if (!captures.isEmpty()) {
            QTest::qWait(200);
            CHECK(window->grabWindow().save(captures+"/layout-"+QString::number(i)+".png"))
        }
        if (i==2) {
            for (QString name:{"channelReadingsM","channelReadingsB"}) {
                auto readings=itemNamed(window->contentItem(),name);
                CHECK(readings && readings->property("groups")==3)
                CHECK(readings->property("rows").value<QJSValue>().property("length").toInt()==9)
            }
            for (QString key:{"lnbV","lnb10","bucV","buc10","carrierM","carrierB"}) {
                auto label=itemNamed(window->contentItem(),"outputLabel-"+key);
                auto state=itemNamed(window->contentItem(),"outputState-"+key);
                auto action=itemNamed(window->contentItem(),"toggle-"+key);
                CHECK(label && state && action && state->x()-label->x()<=100)
                CHECK(action->x()-state->x()-state->width()>60)
            }
            CHECK(button(window->contentItem(),"设置接收") && button(window->contentItem(),"设置发射"))
            CHECK(click("查询") && station.modemPolling())
            CHECK(click("查询") && !station.modemPolling())
            peer.write("Y 1 1 1 1 1\r\nV QLNB 1 1\r\nV QBUC 1 1\r\nE -125 -100\r\n");
            QTest::qWait(100);
            peer.readAll();
            auto toggleOutput=[&](const QString &key,const QString &wire) {
                auto target=itemNamed(window->contentItem(),"toggle-"+key);
                if (!target || !target->isEnabled() || !QMetaObject::invokeMethod(target,"clicked")) return false;
                if (!confirmSend()) return false;
                QTest::qWait(80);
                return peer.readAll().contains(wire.toLatin1()+"\r\n");
            };
            CHECK(toggleOutput("carrierM","v CSW 0 1") && station.data()["carrierMSet"]==0)
            CHECK(toggleOutput("carrierB","v CSW 0 0"))
            CHECK(toggleOutput("carrierM","v CSW 1 0"))
            CHECK(toggleOutput("lnbV","v LNB 0 1"))
            CHECK(toggleOutput("lnb10","v LNB 0 0"))
            CHECK(toggleOutput("buc10","v BUC 1 0"))
            CHECK(toggleOutput("bucV","v BUC 0 0"))
            auto level=itemNamed(window->contentItem(),"mEInput0");
            CHECK(level && level->setProperty("text","-12.35"))
            CHECK(QMetaObject::invokeMethod(level,"textEdited"))
            CHECK(QMetaObject::invokeMethod(button(window->contentItem(),"网管设置"),"clicked"))
            CHECK(confirmSend() && sent("e -123 -100"))
            peer.write("E -123 -100\r\n");
            QTest::qWait(100);
            CHECK(level->property("text")=="-12.3" && level->setProperty("text","-12.35"))
            CHECK(QMetaObject::invokeMethod(level,"textEdited"))
            CHECK(QMetaObject::invokeMethod(button(window->contentItem(),"业务设置"),"clicked"))
            CHECK(confirmSend() && sent("e -123.5 -100"))
        }
        if (i==4) {
            auto line=itemNamed(window->contentItem(),"logLine-0");
            CHECK(line && QMetaObject::invokeMethod(line,"selectAll"))
            CHECK(!line->property("selectedText").toString().isEmpty())
            CHECK(click("继续"))
        }
    }
    station.start(true);
    if (!station.running()) qWarning()<<port<<station.logs().first();
    CHECK(station.running() && station.writable())
    station.setAntPolling(false);
    window->setProperty("page",3);
    QTest::qWait(80);
    auto input=[&](int i){return itemNamed(window->contentItem(),"calInput"+QString::number(i));};
    CHECK(input(6) && input(0)->setProperty("text","41"))
    CHECK(QMetaObject::invokeMethod(input(0),"textEdited"))
    auto read=button(window->contentItem(),"读取");
    CHECK(read && QMetaObject::invokeMethod(read,"clicked"))
    CHECK(input(0)->property("text")=="41")
    auto reply=[&](QByteArray body) {
        antenna.writeDatagram("#gain,calib ant,"+body+"*ff",QHostAddress::LocalHost,port);
        QTest::qWait(120);
    };
    reply("1,2,3,4,5,6");
    CHECK(!input(6) && input(2)->property("text")=="3" && input(5)->property("text")=="6")
    CHECK(!station.apply("cal",{"1","2","3","4","5","6","7"},""))
    reply("1,2,9,3,4,5,6");
    CHECK(input(6) && input(2)->property("text")=="9" && input(6)->property("text")=="6")
    CHECK(input(0)->setProperty("text","45") && QMetaObject::invokeMethod(input(0),"textEdited"))
    CHECK(QMetaObject::invokeMethod(read,"clicked"))
    reply("1,2,9,3,4,5,6");
    CHECK(input(0)->property("text")=="1")
    QTcpSocket stream;
    stream.connectToHost(QHostAddress::LocalHost,port);
    window->setProperty("page",2);
    QTest::qWait(100);
    CHECK(station.tcp())
    stream.write("V QLNB 0 1\r\n");
    QTest::qWait(80);
    auto supply=itemNamed(window->contentItem(),"toggle-lnbV");
    CHECK(supply && supply->property("text")=="开启" && QMetaObject::invokeMethod(supply,"clicked"))
    QTest::qWait(100);
    auto send=button(window->contentItem(),"确认发送");
    CHECK(send && send->isEnabled())
    stream.write("V QLNB 0 0\r\n");
    QTest::qWait(80);
    CHECK(!send->isEnabled() && !stream.canReadLine())
    CHECK(click("取消") && QMetaObject::invokeMethod(supply,"clicked"))
    QTest::qWait(80);
    CHECK(click("确认发送"))
    QTest::qWait(80);
    CHECK(stream.readLine()=="v LNB 1 0\r\n")
    stream.write("V QLNB 1 0\r\n");
    QTest::qWait(80);
    CHECK(supply->property("text")=="关闭" && !station.data().contains("lnbVSet"))
    station.stop();
    CHECK(click("最小化") && window->visibility()==QWindow::Minimized)
    window->showNormal();
    QTest::qWait(80);
    CHECK(click("关闭") && !window->isVisible())
    CHECK(clean)
    return 0;
}
