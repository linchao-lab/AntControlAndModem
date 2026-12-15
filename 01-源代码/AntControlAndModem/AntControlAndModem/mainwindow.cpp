#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMenuBar>
#include <QScreen>
#include <QDebug>
#include <QCoreApplication>
#include "GlobalVariable.h"
#include <cmath>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , localConnect(nullptr)  // 初始化指针
    , antConnect(nullptr)  // 初始化指针
    , ant_netManager(new antNetManager(this))
      , rw(new ReadAndWrite())
    ,commonOrder(new CommonOrder())
    , sendTimer(nullptr)
    ,getAntTimer(nullptr)
{
    ui->setupUi(this);
    // 获取屏幕信息
    QScreen *screen = QGuiApplication::primaryScreen();

    dpiRatio = screen->logicalDotsPerInch() / 96.0; // 计算DPI缩放比例



    // 设置字体大小根据DPI调整
    QFont font = this->font();
    font.setPointSizeF(font.pointSizeF() * dpiRatio*0.8);
    this->setFont(font);
    //状态栏

    this->setStyleSheet(R"(
            QMainWindow{
                background-color: #E8EDF4; /* 柔和冷调背景，不刺眼 */
            }
        )");
        // 加载全局控件样式
      this->setStyleSheet("QMainWindow{background-color:#f0f2f5;}");
     setGlobalWidgetStyle(this);
    //菜单栏
    QMenuBar * bar= menuBar();
    //将菜单栏放入窗口
    bar->setStyleSheet(
        "QMenuBar { font-size: 12pt; background-color:#ffffff; border-bottom:1px solid #e5e6eb; padding:2px 0; }"
        "QMenuBar::item{padding:4px 12px; border-radius:4px;}"
        "QMenuBar::item:hover{background:#e6f7ff;color:#165DFF;}"
        "QMenuBar::item:selected{background:#d1eaff;}"
        "QMenu { font-size: 12pt; background:#fff; border:1px solid #dcdfe6; border-radius:6px; padding:4px; }"
        "QMenu::item{padding:6px 20px; border-radius:4px;}"
        "QMenu::item:hover{background:#e6f7ff;color:#165DFF;}"
        "QMenu::separator{height:1px;background:#e5e6eb;margin:4px 0;}"
        "QAction { font-size: 12pt; }"
    );
    //菜单的返回值
    QMenu *fileMenu=bar->addMenu("设备端口");
    //创建菜单项
    QAction * localnetwindow= fileMenu->addAction("本地网口");
    fileMenu->addSeparator();
    QAction * antnetwindow =fileMenu->addAction("设备网口");
    fileMenu->addSeparator();

    QAction * closewindow =fileMenu->addAction("关闭软件");
    fileMenu->addSeparator();
    connectAction = new QAction("打开连接", this);
    bar->addAction(connectAction);


     connect(localnetwindow, &QAction::triggered, this, &MainWindow::onOpenLocalNetWindow);
      connect(antnetwindow, &QAction::triggered, this, &MainWindow::onOpenAntNetWindow);
        connect(closewindow, &QAction::triggered, this, &MainWindow::close);
        connect(connectAction, &QAction::triggered, this, [=]() {

            if (!antConnectState) {

                  onOpenAllConnect();
                      ui->checkBox_2->setChecked(true);
               //   connectAction->setText("断开连接"); // 切换文字
              } else {

                  onOpenAllConnect();
                      ui->checkBox_2->setChecked(false);
               //   connectAction->setText("打开连接"); // 切回去
              }

            // 你的功能函数
        });
        getAntTimer=new QTimer(this);
        getAntTimer->setInterval(500);
        connect(getAntTimer, &QTimer::timeout, this, &MainWindow::sendGetAntString);
        sendTimer=new QTimer(this);
        sendTimer->setInterval(20);
        connect(sendTimer, &QTimer::timeout, this, &MainWindow::sendTimeString);
        ///////////网口接收
        connect(ant_netManager, &antNetManager::newDataReceived, this, [=](int devId){
               QByteArray data = ant_netManager->readDeviceData(devId);
             // qDebug() << "=== 收到设备数据 devId:" << devId << " 数据:" << data;
               onNetNewDataReceived(devId, data);
           }, Qt::QueuedConnection); // 跨线程必须加 QueuedConnection


        connect(ant_netManager, &antNetManager::tcpClientConnected, this, [=](){
            qDebug() << "✅ 设备2 TCP 已连接";
        });

        connect(ant_netManager, &antNetManager::tcpClientDisconnected, this, [=](){
            qDebug() << "❌ 设备2 TCP 断开";
        });

        // TCP 数据接收
//        connect(ant_netManager, &antNetManager::tcpDataReceived, this, [=](){
//            QByteArray data = ant_netManager->tcpReadDevice2();
//            if(!data.isEmpty()){
//                // 处理 TCP 收到的设备2 数据
//                qDebug() << "TCP 收到设备2：" << data;
//                // 你原来的 ModemDecode 可以直接用
//                ModemDecode(data);
//            }
//        });


        ////////////
        onSetFormFirst();
        ui->tabWidget->setStyleSheet(R"(
            QTabWidget::pane {
                border: 1px solid #dcdfe6;
                border-radius: 8px;
                background-color: #ffffff;
                top:-1px;
            }
            QTabBar::tab {
                background: #f0f2f5;
                border:1px solid #dcdfe6;
                border-bottom:none;
                padding:6px 16px;
                border-top-left-radius:6px;
                border-top-right-radius:6px;
                margin-right:4px;
                font-size:10pt;
                color:#606266;
            }
            QTabBar::tab:selected {
                background:#ffffff;
                color:#165DFF;
                font-weight:bold;
            }
            QTabBar::tab:hover {
                background:#e6f7ff;
            }
        )");

        this->showMaximized();

}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::onSetFormFirst()
{
ui->label_63->setHidden(true);
ui->lineEdit_7->setHidden(true);
    ui->modeCbB->addItems(mode);
    ui->tabWidget->setCurrentIndex(0);

    QPushButton  *setSateBtn =ui->setSateBtn;
    setSateBtn->setText("设\r\n\r\n置"); // 用\r\n强制换行
    setSateBtn->setStyleSheet("text-align: center;"); // 确保文字水平居中

    QString filePath = QDir::currentPath()+"//ThisConfig.ini";
     rw->checkAndCreateThisConfigFile(filePath);

     QString StarPath = QDir::currentPath()+"//AntConfig.ini";
     StarList=  rw->checkAndCreateConfigFile(StarPath);
     if(StarList.isEmpty()||StarList.length()<7){
         QVector<QString> satellite;
             satellite.append("亚洲九号");   // 对应 StarList[0][0]
            satellite.append("122.0");      // 对应 StarList[0][1]
            satellite.append("12250.2");    // 对应 StarList[0][2]
            satellite.append("水平");        // 对应 StarList[0][3]
            satellite.append("0");          // 对应 StarList[0][4]
            satellite.append("0");          // 对应 StarList[0][5]
            // 步骤3：将内层向量添加到外层向量（StarList 现在有 1 个元素：StarList[0]）
            StarList.append(satellite);
     }

     QStringList name; //

     // 遍历二维向量中的每个子向量
     for (const auto &row : StarList) {
         // 确保子向量不为空，避免访问越界
         if (!row.isEmpty()) {
             name.append(row[0]); // 将每个子向量的第一列数据添加到QStringList
         }
     }

       if(!name.isEmpty())
       {
           ui->sateName ->clear();
           ui->sateName->addItems(name);
         ui->sateName->setCurrentIndex(0);
         if(StarList[0][1].toDouble()>0)
         {ui->sateLon->setText(StarList[0][1]);
          ui->longitude->setCurrentIndex(0);}
         else
         {
             ui->sateLon->setText(StarList[0][1]);
                      ui->longitude->setCurrentIndex(1);}
         }
          ui->sateFreq->setText(StarList[0][2]);
          ui->radioH->setChecked(false);
          ui->radioV->setChecked(false);
          ui->radioL->setChecked(false);
          ui->radioR->setChecked(false);
          if (StarList[0][3]=="水平") {
              ui->radioH->setChecked(true);}
          if (StarList[0][3]=="垂直") {
              ui->radioV->setChecked(true);}
          if (StarList[0][3]=="左旋") {
              ui->radioL->setChecked(true);}
          if (StarList[0][3]=="右旋") {
              ui->radioR->setChecked(true);}
          if(StarList[0][5]=="0")
          {
           ui->sateMod ->setCurrentIndex(0);}
           else if(StarList[0][5]=="1")
          {
           ui->sateMod ->setCurrentIndex(1);
          }
          else{ui->sateMod ->setCurrentIndex(2);}



          refp << "水平" << "垂直" << "左旋"<< "右旋";
      ui->refpol->addItems(refp);
      refm<< "信标" << "检波"<< "DVB";
        ui->refmode->addItems(refm);
///////////





//     ui->pushButton_MS->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #FA8C16;"   // 背景色  警告橙
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//              "    border-radius: 15px;"          // 圆角
//              "padding:5px 10px;"
//         "}"
//     );
     ui->pushButton_MS-> setStyleSheet(localConnect->getBtnStyleWarn());
//     ui->pushButton_MC->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #FA8C16;"   // 背景色  警告橙
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 10px;"
//         "}"
//     );
     ui->pushButton_MC-> setStyleSheet(localConnect->getBtnStyleWarn());
//     ui->pushButton_BS->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #FA8C16;"   // 背景色  警告橙
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 10px;"
//         "}"
//     );
     ui->pushButton_BS-> setStyleSheet(localConnect->getBtnStyleWarn());
//     ui->pushButton_BC->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #FA8C16;"   // 背景色  警告橙
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 10px;"
//         "}"
//     );
     ui->pushButton_BC-> setStyleSheet(localConnect->getBtnStyleWarn());
//     ui->pushButton_IS->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #FA8C16;"   // 背景色  警告橙
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 10px;"
//         "}"
//     );
     ui->pushButton_IS-> setStyleSheet(localConnect->getBtnStyleWarn());
//     ui->PLState->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #F5222D;"   // 背景色  警告红
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 8px;"
//         "}"
//     );
     ui->PLState->setStyleSheet(localConnect->getBtnStyleError());
//     ui->TemState->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #F5222D;"   // 背景色  警告红
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 8px;"
//         "}"
//     );
          ui->TemState->setStyleSheet(localConnect->getBtnStyleError());
//     ui->SendState->setStyleSheet(
//         "QPushButton{"
//         "    background-color: #F5222D;"   // 背景色  警告红
//         "    color: black;"                // 文字颜色
//              "    border: none;"                // 无边框
//                 "    border-radius: 15px;"          // 圆角
//                 "padding:5px 8px;"
//         "}"
//     );
          ui->SendState->setStyleSheet(localConnect->getBtnStyleError());


          // 原有代码全部保留，在函数最后添加：
              // 固定三个状态指示灯按钮尺寸，单位像素，可自行修改宽高
              ui->PLState->setFixedSize(20,20);
              ui->TemState->setFixedSize(20,20);
              ui->SendState->setFixedSize(20,20);
              // 尺寸策略设为Fixed，布局不会拉伸它
              ui->PLState->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
              ui->TemState->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
              ui->SendState->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

              // 按钮内文字强制固定像素大小，不随DPI放大
              QFont fixedFont;
              fixedFont.setPixelSize(9); // 固定9像素，不受pointSize缩放影响
              ui->PLState->setFont(fixedFont);
              ui->TemState->setFont(fixedFont);
              ui->SendState->setFont(fixedFont);
}

void MainWindow::scaleFontsForAllWidgets(QWidget* widget,  qreal scaleFactor)
{
    // ========== 新增过滤：三个指示灯直接跳过，不缩放字体 ==========
        QStringList skipBtn = {"PLState","TemState","SendState"};
        if (skipBtn.contains(widget->objectName()))
        {
            // 跳过缩放，直接递归子控件（按钮内部文字不用放大）
            foreach (QObject* child, widget->children())
            {
                QWidget* childWidget = qobject_cast<QWidget*>(child);
                if (childWidget)
                    scaleFontsForAllWidgets(childWidget, scaleFactor);
            }
            return;
        }

        // 下面原有全部代码不动，只加上面过滤
        if (!widget) return;
        QFont widgetFont = widget->font();
        if (!widget->property("originalFontPointSize").isValid()) {
            widget->setProperty("originalFontPointSize", widgetFont.pointSizeF());
        }
        qreal originalSize = widget->property("originalFontPointSize").toReal();
        qreal scaledSize = originalSize * scaleFactor;
        widgetFont.setPointSizeF(scaledSize);
        widget->setFont(widgetFont);

        if (widget->inherits("QLabel")) {
            QLabel* label = qobject_cast<QLabel*>(widget);
            QString originalText = label->text();
            if (originalText.startsWith("<")) {
                QRegExp rx("font-size\\s*:\\s*(\\d+)\\s*pt", Qt::CaseInsensitive);
                int pos = 0;
                QString processedText = originalText;
                while ((pos = rx.indexIn(processedText, pos)) != -1) {
                    int htmlOriginalPt = rx.cap(1).toInt();
                    int htmlScaledPt = qRound(htmlOriginalPt * scaleFactor);
                    processedText.replace(rx.pos(1), rx.cap(1).length(), QString::number(htmlScaledPt));
                    pos += rx.matchedLength();
                }
                if (processedText != originalText)
                    label->setText(processedText);
            }
        }

        foreach (QObject* child, widget->children())
        {
            QWidget* childWidget = qobject_cast<QWidget*>(child);
            if (childWidget)
                scaleFontsForAllWidgets(childWidget, scaleFactor);
        }
    }
QStringList   MainWindow::getnet(){
    QStringList DATA;
    QStringList addressDate;
    // 获取所有可用的网口信息
    //  ui->localIpComboBox->clear();  // 清空下拉框，避免重复添加
    QString localHostName = QHostInfo::localHostName();
    QHostInfo hostInfo = QHostInfo::fromName(localHostName);  // 获取主机所有网络地址

    // 遍历所有地址，筛选出「IPv4协议」且「非本地回环地址（127.0.0.1）」的地址
    foreach (const QHostAddress &address, hostInfo.addresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol &&  // 只保留IPv4地址
                address != QHostAddress::LocalHost) {  // 排除本地回环地址（可选，若需要127.0.0.1可删除此条件）
            addressDate.append(address.toString());
            //     ui->localIpComboBox->addItem(address.toString());      // 添加到下拉框
        }
    }

    // 遍历并显示每个串口的信息
    //       foreach (const QSerialPortInfo &portInfo, serialPorts) {
    //        //   qDebug() << "端口名称: " << portInfo.portName();
    DATA.append(addressDate);
    //      }
    return DATA;
}

void MainWindow::onOpenLocalNetWindow()
{
    QRect parentRect = geometry();
    QPoint parentTopLeft = this->geometry().topLeft();
    // 动态计算子窗口尺寸
    int childWidth = qRound(250 * dpiRatio);  // 基准宽度550px
    int childHeight = qRound(220 * dpiRatio); // 基准高度560px

    // 确保子窗口不会超出父窗口
    childWidth = qMin(childWidth, parentRect.width() - qRound(20 * dpiRatio));
    childHeight = qMin(childHeight, parentRect.height() - qRound(20 * dpiRatio));


    int childX = parentTopLeft.x() + qRound(parentRect.width() * 0.1);
    int childY = parentTopLeft.y() + qRound(parentRect.height() * 0.1);
    QRect childRect(childX, childY, childWidth, childHeight);

    // 若旧窗口存在，更新位置并显示
    if (localConnect) {
        localConnect->setGeometry(childRect);
        localConnect->show();
        localConnect->raise();
        localConnect->activateWindow();
        return;
    }
    // 创建新窗口实例
    localConnect = new LocalConnect(this);
    localConnect->setAttribute(Qt::WA_DeleteOnClose);
    localConnect->setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    // comConnect->setWindowTitle("串口连接");
//    bool connectSuccess = connect(localConnect, &LocalConnect::sendDataToParent,this, &MainWindow::receiveDataFromLocalConnect );
    // 检查连接是否成功（调试用，发布时可删除）
//    if (!connectSuccess) {
//        //    qDebug() << "Error: 信号槽连接失败！";
//        QMessageBox::warning(this, "错误", "串口窗口信号连接失败，请重试！");
//        delete localConnect;
//        localConnect = nullptr;
//        return;
//    }
    // 设置字体大小根据DPI调整
    QFont font = localConnect->font();
    font.setPointSizeF(font.pointSizeF() * dpiRatio);
    //  _antState->setFont(font);
    scaleFontsForAllWidgets(localConnect, dpiRatio);
    // 4. 连接其他信号（父窗口发数据给子窗口、子窗口销毁时重置指针）
    connect(this, &MainWindow::sendDataToLocalConnect, localConnect, &LocalConnect::receiveDataFromParent);
    connect(localConnect, &LocalConnect::destroyed, this, &MainWindow::onLocalConnectDestroyed);

    // 5. 发送串口列表给子窗口
   emit sendDataToLocalConnect(getnet());

    // 6. 定位并显示子窗口
    //          QRect parentRect = this->geometry();
    //          QRect childRect(0, 0, 310, 270);
    childRect.moveCenter(parentRect.center());
    localConnect->setGeometry(childRect);
    localConnect->show();
    //          comConnect->raise();
    //          comConnect->activateWindow();

}
void MainWindow::onOpenAntNetWindow()
{
    QRect parentRect = geometry();
    QPoint parentTopLeft = this->geometry().topLeft();
    // 动态计算子窗口尺寸
    int childWidth = qRound(450 * dpiRatio);  //
    int childHeight = qRound(300 * dpiRatio); //

    // 确保子窗口不会超出父窗口
    childWidth = qMin(childWidth, parentRect.width() - qRound(20 * dpiRatio));
    childHeight = qMin(childHeight, parentRect.height() - qRound(20 * dpiRatio));


    int childX = parentTopLeft.x() + qRound(parentRect.width() * 0.1);
    int childY = parentTopLeft.y() + qRound(parentRect.height() * 0.1);
    QRect childRect(childX, childY, childWidth, childHeight);

    // 若旧窗口存在，更新位置并显示
    if (antConnect) {
        antConnect->setGeometry(childRect);
        antConnect->show();
        antConnect->raise();
        antConnect->activateWindow();
        return;
    }

    // 创建新窗口实例
    antConnect = new AntConnect(this);
    antConnect->setAttribute(Qt::WA_DeleteOnClose);
    antConnect->setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    // comConnect->setWindowTitle("串口连接");
//    bool connectSuccess = connect(antConnect, &AntConnect::sendDataToParent,this, &MainWindow::receiveDataFromAntNet );
   //  检查连接是否成功（调试用，发布时可删除）
//    if (!connectSuccess) {
//        //    qDebug() << "Error: 信号槽连接失败！";
//        QMessageBox::warning(this, "错误", "串口窗口信号连接失败，请重试！");
//        delete antConnect;
//        antConnect = nullptr;
//        return;
//    }
    // 设置字体大小根据DPI调整
    QFont font = antConnect->font();
    font.setPointSizeF(font.pointSizeF() * dpiRatio);
    //  _antState->setFont(font);
    scaleFontsForAllWidgets(antConnect, dpiRatio);
    // 4. 连接其他信号（父窗口发数据给子窗口、子窗口销毁时重置指针）
   // connect(this, &MainWindow::sendDataToAntConnect, antConnect, &AntConnect::receiveDataFromParent);
    connect(antConnect, &AntConnect::destroyed, this, &MainWindow::onAntConnectDestroyed);


    // 6. 定位并显示子窗口
    childRect.moveCenter(parentRect.center());
    antConnect->setGeometry(childRect);
    antConnect->show();

}
void MainWindow::sendTimeString(){
    QString str;
    if(time_num%2==0)
    {
        str="v E\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
    else if(time_num%3==0)
    {
        str="v H\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2   
    }
    else if(time_num%5==0)
    {
        str="v T\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
    else if(time_num%7==0)
    {
        str="v DR\r\n";
       ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }
    else if(time_num%101==0)
    {
        str="v I\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }
    else if(time_num%11==0)
    {
        str="v MOD\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }
    else if(time_num%13==0)
    {
        str="v DEMOD\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }
    else if(time_num%17==0)
    {
        str="v QBUC\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }
    else if(time_num%19==0)
    {
        str="v QLNB\r\n";
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2

    }

    time_num++;
}
void MainWindow::sendGetAntString(){

    if(tabnum==0){
        antsendnum++;
        if (antsendnum%20!=0){
            ant_netManager->sendQStringID(1,commonOrder->getSystemState); // 发给设备2
        }

        else {
                ant_netManager->sendQStringID(1,"#gain,get buc state*ff\r\n"); // 发给设备2
        }
    }

}
void MainWindow::receiveDataFromAntNet(const QStringList &data){
    if(!antConnectState){

        if ((localLastPort<0)||(localLastPort>65535)) {
            QMessageBox::warning(this, "错误", "本地端口格式错误");
            return;
        }

        QHostAddress localAddr,targetAddr;
        if (!localAddr.setAddress(localLastIP)) {
            QMessageBox::warning(this, "错误", "本地IP格式错误");
            return;
        }
        if (!targetAddr.setAddress(antLastIP)) {
            QMessageBox::warning(this, "错误", "目标IP格式错误");
            return;
        }


        if((antLastPort<0)||(antLastPort>65535)) {
            QMessageBox::warning(this, "错误", "目标端口格式错误");
            return;
        }





    }


}
void MainWindow::onOpenAllConnect(){
    if(!antConnectState){
        // 1. 创建UDP管理器


        // 2. 打开本地UDP端口（电脑只用这一个端口，所有设备共用）
        antConnectState=ant_netManager->openPort(localLastPort); // 本地端口8888
        if(antConnectState)
connectAction->setText("断开连接"); // 切换文字
        // 3. 添加交换机上的3台设备（自定义ID：1、2、3）
        ant_netManager->addDevice(1, antLastIP, antLastPort);  // 设备1
       // ant_netManager->addDevice(2, FDLastIP, FDLastPort);  // 设备2

    //    ant_netManager->addDevice(3, TDLastIP, TDLastPort);  // 设备3
         rw->WriteNet(FDLastIP,FDLastPort);//触发存储
    }
    else{
        antConnectState=ant_netManager->closePort();
        if(!antConnectState) connectAction->setText("打开连接"); // 切回去
    }


}
void MainWindow::onLocalConnectDestroyed(){
    localConnect = nullptr;
}
void MainWindow::onAntConnectDestroyed(){
    antConnect = nullptr;
}
void MainWindow::onModemConnectDestroyed(){
    modemConnect = nullptr;
}
void MainWindow::handleDataReceived()
{
    //    while (true) {
    //          QByteArray data = netManager->readReceivedData(4096);
    //          if (data.isEmpty()) {
    //              break; // 无数据则退出循环
    //          }
    //          // 追加时间戳和接收数据
    //          QString timeStr = QDateTime::currentDateTime().toString("[HH:mm:ss] ");
    //          ui->receiveTextEdit->append(timeStr + "[接收成功] " + QString::fromUtf8(data));
    //      }
}


void MainWindow::handleError(const QString &msg)
{
    QMessageBox::critical(this, "错误", msg);
}
void MainWindow::onNetNewDataReceived(int Id, const QByteArray &data)
{
    if(Id==1){
        QMutexLocker locker(&m_antCacheMutex);
               m_antReceiveCache += data; // 新数据追加到缓存尾部

               // 循环解析：可能一次收到多个完整包
               while (true) {
                   QByteArray fullPacket;
                   QByteArray remain;

                   // 从缓存里提取 1 个完整包
                   bool ok = GetDataFromFIFO(m_antReceiveCache, fullPacket, remain);

                   if (ok && !fullPacket.isEmpty()) {
                       // 提取成功 → 处理完整包
                       m_antReceiveCache = remain;
                       AntDataDecode(fullPacket); // 你的业务解析
                   } else {
                       // 不完整 → 保留缓存，等待下一次数据
                       break;
                   }
               }
    }
    else if(Id==2){



        QMutexLocker locker(&m_ModemMutex);
               m_ModemReceive += data; // 新数据追加到缓存尾部

               // 循环解析：可能一次收到多个完整包
               while (m_ModemReceive.contains('\n'))
                  {
                      // 1. 找到第一个换行符的位置
                      int splitIndex = m_ModemReceive.indexOf('\n');

                      QByteArray fullPackage = m_ModemReceive.left(splitIndex);
                      // 3. 移除缓冲区中已经解析的完整数据 + 换行符
                      m_ModemReceive = m_ModemReceive.mid(splitIndex + 1);
                      fullPackage = fullPackage.trimmed();
                      if(!fullPackage.isEmpty()&&fullPackage.length()>2)
                      {
                           ModemDecode(fullPackage);
                      }

                  }

    }
    else if(Id==3){
        
    }
}

bool MainWindow::GetDataFromFIFO(const QByteArray& inData,
                                 QByteArray& outFrame,
                                 QByteArray& outUnparsed)
{
    outFrame.clear();
    outUnparsed = inData; // 默认剩余数据为全部输入，后续按需调整
    int dataLen = inData.size();
    if (dataLen == 0)
        return false;

    // -------------------------- 1. 优先处理单字节应答（0x06=ACK，0x15=NAK） --------------------------
    unsigned char firstByte = static_cast<unsigned char>(inData[0]);
    if ((firstByte == 0x06 || firstByte == 0x15) && dataLen >= 1)
    {
        outFrame = inData.left(1);          // 提取单字节应答
        outUnparsed = inData.mid(1);        // 剩余数据从第2字节开始
        qDebug() << "[单字节应答]:" << outFrame.toHex();
        return true;
    }

    // -------------------------- 2. 帧同步与完整帧检测（#开头 → *结尾+2字节） --------------------------
    int startIdx = -1; // # 开头的索引
    int endIdx = -1;   // * 结尾的索引

    // 2.1 寻找帧头 #（0x23）：未同步则找#，已同步则从上次中断位置继续
    if (!m_isFrameSync)
    {
        // 遍历数据找第一个 #
        for (int i = 0; i < dataLen; i++)
        {
         //   if (static_cast<unsigned char>((inData[i]) == 0x23)||((inData[i]) == 0x24))
                if (static_cast<unsigned char>(inData[i]) == 0x23 || static_cast<unsigned char>(inData[i]) == 0x24)
            {
                startIdx = i;
                m_isFrameSync = true; // 标记为已同步（找到#开头）
                break;
            }
        }

        // 未找到#：丢弃所有数据，返回失败
        if (startIdx == -1)
        {
            outUnparsed.clear();
            m_isFrameSync = false;
            return false;
        }
    }
    else
    {
        // 已同步（之前找到过#）：从数据起始位置继续解析（因为剩余数据已从#开始）
        startIdx = 0;
    }

    // 2.2 从 # 之后寻找帧尾 *（0x2A），且确保*后至少有2字节
    for (int i = startIdx; i < dataLen - 2; i++) // 留2字节判断空间，避免越界
    {
        if (static_cast<unsigned char>(inData[i]) == 0x2A)
        {
            endIdx = i;
            // 验证：*后是否有2字节（满足“*结尾+2字节”要求）
            if ((endIdx + 2) <= dataLen)
            {
                // 2.3 提取完整帧：从#（startIdx）到*后2字节（endIdx+2）
                outFrame = inData.mid(startIdx, endIdx + 3 - startIdx); // +3：*占1字节+后2字节

                // 帧长度限制：防止异常超长数据（可选，根据协议调整）
                if (outFrame.size() > FifoLen)
                {
                    qWarning() << "[异常帧] 长度超限(" << outFrame.size()
                               << ")，丢弃该帧";
                    outFrame.clear();
                    m_isFrameSync = false;
                    outUnparsed = inData.mid(endIdx + 3); // 丢弃超限帧，从*后2字节继续
                    return false;
                }

                // 2.4 计算剩余不完整数据：从完整帧之后开始
                outUnparsed = inData.mid(endIdx + 3);
                m_isFrameSync = false; // 重置同步标志，准备解析下一个帧
                return true;
            }
            else
            {
                // *后不足2字节：数据不完整，剩余数据从#开始（startIdx）
                outUnparsed = inData.mid(startIdx);
                m_isFrameSync = true; // 保持同步（已找到#，等待补全*后2字节）
                return false;
            }
        }
    }

    // 2.5 未找到完整*结尾：数据不完整，剩余数据从#开始（startIdx）
    outUnparsed = inData.mid(startIdx);
    m_isFrameSync = true; // 保持同步，等待新数据补全
    return false;
}
void MainWindow::on_sateName_currentIndexChanged(int index)
{
    if (index >= 0 && index < StarList.size() && StarList[index].size() >= 6) {
            // 填充经度
            ui->sateLon->setText(StarList[index][1]);
            // 修复：用当前index而非固定0判断经度正负
            if(StarList[index][1].toDouble()>0)
            {
                ui->longitude->setCurrentIndex(0);
            }
            else
            {
                ui->longitude->setCurrentIndex(1);
            }
            // 填充频率、符号率等
            ui->sateFreq->setText(StarList[index][2]);
            ui->sateSym->setText(StarList[index][4]);

            // 重置极化单选框
            ui->radioH->setChecked(false);
            ui->radioV->setChecked(false);
            ui->radioL->setChecked(false);
            ui->radioR->setChecked(false);
            if (StarList[index][3]=="水平") { ui->radioH->setChecked(true);}
            if (StarList[index][3]=="垂直") { ui->radioV->setChecked(true);}
            if (StarList[index][3]=="左旋") { ui->radioL->setChecked(true);}
            if (StarList[index][3]=="右旋") { ui->radioR->setChecked(true);}

            // 填充调制方式
            if(StarList[index][5]=="0") {
                ui->sateMod ->setCurrentIndex(0);
            } else if(StarList[index][5]=="1") {
                ui->sateMod ->setCurrentIndex(1);
            } else {
                ui->sateMod ->setCurrentIndex(2);
            }
        } else {
            // 索引无效时清空输入框
            ui->sateLon->clear();
            ui->sateFreq->clear();
            ui->sateSym->clear();
        }
}


void MainWindow:: AntDataDecode(const QByteArray &data)
{
      QString str = QString(data);
      qDebug()<<str;
    if (data.contains("system state") || data.contains("sys state"))//startsWith
       {
          AntStateDisplay(data);
       }
    else if(data.contains("calib ant") )
    {
        AntCalibDisplay(data);
    }
    else if(data.contains("calib adu") )
    {
        AduCalibDisplay(data);
    }
    else if(data.contains("ref search") )
    {
        refSearchDisplay(data);
    }
    else if(data.contains("device info") )
    {
        deviceInfoplay(data);
    }
    else if(data.contains("catch threshold") )
    {
        thresholdDisplay(data);
    }
    else if(data.contains("filter") )
    {
        filterDisplay(data);
    }
    else if(data.contains("buc state") )
    {
        bucStateDisplay(data);
    }
    
}
void MainWindow::AntStateDisplay(const QByteArray &data)
{
    DataProcessor *processor = new DataProcessor(data, this);
    connect(processor, &DataProcessor::processFinished, this, [this](const QStringList &result)
    {
        // ======================
        // 【2】切回主线程更新 UI
        // ======================
        QMetaObject::invokeMethod(this, [this, result]()
        {
            QMap<QString, int> widgetDataMap = {
                {"PreAzi", 2},     {"PrePit", 3},     {"PreRol", 4},     {"PrePol", 5},
                {"CurAzi", 6},     {"CurPit", 7},     {"CurRol", 8},     {"CurPol", 9},
                {"AntState", 10},   {"INSHeading",11}, {"INSPit", 12},    {"INSRol", 13},
                {"INSLon", 14},    {"INSLat", 15},    {"INSAlt", 16},    {"GPSstate", 17},
                {"SateFreq", 18},  {"AntAGC", 19},    {"PitOffset",20},  {"antFrCh",21},
                {"SateLon", 22},   {"ku_polor", 23},  {"ka_polor", 24},  {"Fault", 25},
                {"antSym", 33},    {"antMode", 34},   {"timeYear", 35},  {"timeMonth", 36},
                {"timeDay", 37},   {"timeHour", 38},  {"timeMinute", 39},{"timeSen", 40}
            };

            for (auto it = widgetDataMap.begin(); it != widgetDataMap.end(); ++it) {
                QString name = it.key();
                int idx = it.value();
                QLineEdit *le = findChild<QLineEdit*>(name);
                if (!le) continue;

                if (idx < 0 || idx >= result.size()) { le->clear(); continue; }
                QString val = result[idx].trimmed();

                if (name == "AntState") {
                    le->setText(val == "0" ? "初始" : val == "1" ? "寻星" :
                                val == "2" ? "手动" : val == "3" ? "锁定" :
                                val == "4" ? "停止" : val == "5" ? "失锁" : "其他");
                }
                else if (name == "GPSstate") {
                    le->setText(val == "1" ? "定位" : val == "2" ? "定向" : "失锁");
                }
                else if (name == "antFrCh") {
                    le->setText(val == "1" ? "Ka" : val == "2" ? "Ku" : "");
                }
                else if (name == "ku_polor") {
                    le->setText(val == "0" ? "水平" : val == "1" ? "垂直" : "");
                }
                else if (name == "ka_polor") {
                    le->setText(val == "2" ? "左旋" : val == "3" ? "右旋" : "");
                }
                else if (name == "Fault") {
                    le->setText(val == "0" ? "正常" : "故障");
                }
                else if (name == "antMode") {
                    le->setText(val == "1" ? "信标" : val == "2" ? "检波" : val == "3" ? "DVB" : "");
                }
                else {
                    le->setText(val);
                }
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);

    connect(processor, &DataProcessor::finished, processor, &QObject::deleteLater);
    processor->start();
}
void MainWindow::AntCalibDisplay(const QByteArray &data)
{
    QString str = QString(data);
    QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 9)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {
      ui->antazi->setText(strList[2]);
       ui->antpit->setText(strList[3]);
        ui->antpit2->setText(strList[4]);
       ui->antrol->setText(strList[5]);
          ui->antpol->setText(strList[6]);
          ui->antrol2->setText(strList[7]);
             ui->antpol2->setText(strList[8]);
    }, Qt::QueuedConnection);
}
void MainWindow::AduCalibDisplay(const QByteArray &data)
{
    QString str = QString(data);
  QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 6)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {
            ui->aduhead->setText(strList[2]);
            ui->adupit->setText(strList[3]);
            ui->adurol->setText(strList[4]);
        }, Qt::QueuedConnection);

}
void MainWindow::refSearchDisplay(const QByteArray &data)
{
    QString str = QString(data);
   QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 8)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {

        ui->reffreq->setText(strList[2]);
        ui->reflon->setText(strList[3]);
        ui->refpol->setCurrentIndex(strList[4].toInt());
        if(strList.length()>7){
            ui->refsym->setText(strList[5]);
            ui->refmode->setCurrentIndex(strList[6].toInt());
        }
    }, Qt::QueuedConnection);
}
void MainWindow::deviceInfoplay(const QByteArray &data)
{
    QString str = QString(data);
  QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 5)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {

       ui->SN->setText(strList[2]);
       ui->model->setText(strList[3]);
    }, Qt::QueuedConnection);
}
void MainWindow::thresholdDisplay(const QByteArray &data)
{
    QString str = QString(data);
 QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 4)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {
        ui->limit->setText(strList[2]);
    }, Qt::QueuedConnection);
}
void MainWindow::filterDisplay(const QByteArray &data)
{
    QString str = QString(data);
   QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 4)         return;
    QMetaObject::invokeMethod(this, [this, strList]() {

        ui->filterAzi->setText(strList[2]);
        ui->filterPit->setText(strList[3]);

        if(strList.length()>6){

            ui->filterRol->setText(strList[4]);
            ui->filterPol->setText(strList[5]);
        }
    }, Qt::QueuedConnection);
}
void MainWindow::bucStateDisplay(const QByteArray &data)
{
    QString str = QString(data);
   QStringList strList = str.split(QRegularExpression("[,\\*]"), Qt::SkipEmptyParts); // 跳过空项
    if(strList.size() < 6)         return;

    QMetaObject::invokeMethod(this, [this, strList]() {
  if (!ui->bucgainvalue->hasFocus())    //   ui->SenSpan_B->setText(QString::number(num4, 'f', 3));
        ui->bucgainvalue->setText(QString::number(strList[7].toDouble(), 'f', 1));
ui->bucpowervalue->setText(QString::number(strList[5].toDouble(), 'f', 1));
ui->buctempvalue->setText(QString::number(strList[6].toDouble(), 'f', 1));

if(strList[2]=="1")
{
//    ui->PLState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #F5222D;"   // 背景色
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
         ui->PLState->setStyleSheet(localConnect->getBtnStyleError());
}
else{
//    ui->PLState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #52C41A;"   // 背景色
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
    ui->PLState->setStyleSheet(localConnect->getBtnStyleSuccess());
}
if(strList[3]=="1")
{
//    ui->TemState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #F5222D;"   // 背景色
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
         ui->TemState->setStyleSheet(localConnect->getBtnStyleError());
}
else{
//    ui->TemState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #52C41A;"   // 背景色  警告橙
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
    ui->TemState->setStyleSheet(localConnect->getBtnStyleSuccess());
}
if(strList[4]=="1")
{
//    ui->SendState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #F5222D;"   // 背景色
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
         ui->SendState->setStyleSheet(localConnect->getBtnStyleError());
    buc_send_state=false;
    ui->BUCSwitchButton->setText("打开");
}
else{
//    ui->SendState->setStyleSheet(
//                "QPushButton{"
//                "    background-color: #52C41A;"   // 背景色  警告橙
//                "    color: black;"                // 文字颜色
//                "    border: none;"                // 无边框
//                "    border-radius: 20px;"          // 圆角
//                "padding:5px 8px;"
//                "}"
//                );
    ui->SendState->setStyleSheet(localConnect->getBtnStyleSuccess());
    buc_send_state=true;
    ui->BUCSwitchButton->setText("关闭");
}


    }, Qt::QueuedConnection);
}
/////////////////////
void MainWindow::on_getAntCalibBtn_clicked()
{
    QString str=commonOrder->getCalibAnt;
    ant_netManager->sendQStringID(1,str); // 发给设备1
}

void MainWindow::on_getAduCalibBtn_clicked()
{
ant_netManager->sendQStringID(1,commonOrder->getCalibAdu);
}

void MainWindow::on_getRefBtn_clicked()
{
ant_netManager->sendQStringID(1,commonOrder->getRefSearch);
}

void MainWindow::on_getLimitBtn_clicked()
{
ant_netManager->sendQStringID(1,commonOrder->getThreshold);
}

void MainWindow::on_getFilterBtn_clicked()
{
ant_netManager->sendQStringID(1,commonOrder->getFilterInfo);
}

void MainWindow::on_getDeviceBtn_clicked()
{
ant_netManager->sendQStringID(1,commonOrder->getDeviceInfo);
}
void MainWindow::sendData(const QString &Sdata){
    QString data=Sdata;
    // qDebug() << "校验qian的数据：" << data;
    // ------------- 步骤1：定位#和*的位置 -------------
    int sharpIndex;

        sharpIndex  = data.indexOf('$'); // 找到#的位置


    int stopIndex = data.indexOf('*');  // 找到*的位置
    QByteArray validData;
    // 边界校验：#必须在*之前，且两个分隔符都存在
    if (sharpIndex != -1 && stopIndex != -1 && sharpIndex < stopIndex) {
        // ------------- 步骤2：提取#和*之间的子串 -------------
        QString validSubStr = data.mid(sharpIndex , stopIndex - sharpIndex);
        // 转换为QByteArray（按UTF-8编码，需根据实际传输协议调整，如GBK/ASCII）
        validData = validSubStr.toUtf8();
    } else {
        qWarning() << "数据格式错误：未找到#和*，或#在*之后";
        return;
    }

    if (2 == 2) {
        // ------------- 步骤3：计算和校验值 -------------
        qint8 checksum = calculateChecksum(validData);
        // ------------- 步骤4：拆分校验值为两个字符 -------------
        QPair<QChar, QChar> checkChars = splitChecksumToTwoChars(checksum);
        // ------------- 步骤5：替换*后的两个字符 -------------
        if (stopIndex + 2 < data.length()) {
            // *后有至少两个字符，直接替换
            data.replace(stopIndex + 1, 2, QString(checkChars.first) + checkChars.second);
        } else if (stopIndex + 1 < data.length()) {
            // *后只有1个字符，替换1个，追加1个
            data.replace(stopIndex + 1, 1, checkChars.first);
            data.insert(stopIndex + 2, checkChars.second);
        } else {
            // *后无字符，直接追加两个校验字符
            data.append(checkChars.first);
            data.append(checkChars.second);
        }
        //  qDebug() << "校验后的数据：" << data;
    }
//    else if(orderverify ==1) {
//        // ------------- 步骤3：计算异或校验值 -------------
//        qint8 checkor = calculateCheckor(validData);
//        // ------------- 步骤4：拆分校验值为两个字符 -------------
//        QPair<QChar, QChar> checkChars = splitChecksumToTwoChars(checkor);
//        // ------------- 步骤5：替换*后的两个字符 -------------
//        if (starIndex + 2 < data.length()) {
//            // *后有至少两个字符，直接替换
//            data.replace(starIndex + 1, 2, QString(checkChars.first) + checkChars.second);
//        } else if (starIndex + 1 < data.length()) {
//            // *后只有1个字符，替换1个，追加1个
//            data.replace(starIndex + 1, 1, checkChars.first);
//            data.insert(starIndex + 2, checkChars.second);
//        } else {
//            // *后无字符，直接追加两个校验字符
//            data.append(checkChars.first);
//            data.append(checkChars.second);
//        }
//        //   qDebug() << "校验后的数据：" << data;
//    }
//    else if(orderverify == 0){
//    }
      data=data.toLower();

    if(antConnectState){

        bool success =  ant_netManager->sendQString( data);

  }


}
qint8 MainWindow::calculateChecksum(const QByteArray &dataToCheck)
{
    // 通用和校验逻辑：所有字节累加后取低8位（可根据实际协议修改）
    qint8 sum = 0;
    for (char ch : dataToCheck) {
        qint8 byteVal = static_cast<qint8>(ch); // 转换为8位有符号字节
        sum += byteVal; // 逐个字节
    }
    // 取低8位作为校验和（Java的byte是8位有符号数，对应qint8）
    return (sum & 0xFF);
}
QPair<QChar, QChar> MainWindow::splitChecksumToTwoChars(qint8 checksum)
{
    // 将校验和转为无符号8位整数，避免符号位干扰
    quint8 uChecksum = static_cast<quint8>(checksum);
    // 拆分高4位和低4位，转为十六进制字符（0-9, A-F）
    int high4 = (uChecksum >> 4) & 0x0F;
    int low4 = uChecksum & 0x0F;

    // 转换为十六进制字符（大写），也可改为小写或其他编码
    QChar highChar = (high4 < 10) ? QChar('0' + high4) : QChar('A' + (high4 - 10));
    QChar lowChar = (low4 < 10) ? QChar('0' + low4) : QChar('A' + (low4 - 10));

    return qMakePair(highChar, lowChar);
}

void MainWindow::on_setAntCalibBtn_clicked()
{
    bool ok, Ok1,Ok2,Ok3,Ok4,Ok5,Ok6,Ok7;

        QString inputPwd = QInputDialog::getText(this, "权限验证", "请输入操作密码：", QLineEdit::Password, "", &ok);
        // 用户点击取消 或 输入密码不匹配
        if (!ok || inputPwd != "123456")
        {
            QMessageBox::warning(this, "提示", "密码错误，操作已取消！");
            return; // 直接跳出函数，不执行后续设置
        }
    double num1= (ui->antazi->text()).toDouble(&Ok1);
    double num2= (ui->antpit->text()).toDouble(&Ok2);
double num7= (ui->antpit2->text()).toDouble(&Ok7);
    double num4= (ui->antpol->text()).toDouble(&Ok4);
    double num3;
    if(ui->antrol->isHidden())
       {num3 =num4;Ok3=true;}
    else
       num3= (ui->antrol->text()).toDouble(&Ok3);

    double num5;
    if(ui->antrol2->isHidden())
     {  num5 = 0.0;Ok5=true;}
    else
     num5= (ui->antrol2->text()).toDouble(&Ok5);

    double num6;
    if(ui->antpol2->isHidden())
       {num6 = 0.0;Ok6=true;}
    else
     num6= (ui->antpol2->text()).toDouble(&Ok6);
    if (!Ok1||!Ok2||!Ok3||!Ok4||!Ok5||!Ok6||!Ok7) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString(commonOrder->setCalibAnt).arg(QString::number(num1)) . arg(QString::number(num2)) . arg(QString::number(num7))
                                      . arg(QString::number(num3)) . arg(QString::number(num4))
                                      . arg(QString::number(num5))   . arg(QString::number(num6))  . arg("1")  );
    }
}

void MainWindow::on_setAduCalibBtn_clicked()
{
    bool ok,Ok1,Ok2,Ok3;
    QString inputPwd = QInputDialog::getText(this, "权限验证", "请输入操作密码：", QLineEdit::Password, "", &ok);
    // 用户点击取消 或 输入密码不匹配
    if (!ok || inputPwd != "123456")
    {
        QMessageBox::warning(this, "提示", "密码错误，操作已取消！");
        return; // 直接跳出函数，不执行后续设置
    }
    double num1= (ui->aduhead->text()).toDouble(&Ok1);
    double num2= (ui->adupit->text()).toDouble(&Ok2);
    double num3= (ui->adurol->text()).toDouble(&Ok3);
    if (!Ok1||!Ok2||!Ok3) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString(commonOrder->setCalibAdu).arg(QString::number(num1)) . arg(QString::number(num2))
                                      . arg(QString::number(num3))  );
    }
}

void MainWindow::on_setRefBtn_clicked()
{

    bool ok ,Ok1,Ok2,Ok3;
    QString inputPwd = QInputDialog::getText(this, "权限验证", "请输入操作密码：", QLineEdit::Password, "", &ok);
    // 用户点击取消 或 输入密码不匹配
    if (!ok || inputPwd != "123456")
    {
        QMessageBox::warning(this, "提示", "密码错误，操作已取消！");
        return; // 直接跳出函数，不执行后续设置
    }
    double num1= (ui->reffreq->text()).toDouble(&Ok1);
    double num2= (ui->reflon->text()).toDouble(&Ok2);
    double num3= (ui->refsym->text()).toDouble(&Ok3);
    if (!Ok1||!Ok2||!Ok3) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString(commonOrder->setRefSearch).arg(QString::number(num1)) . arg(QString::number(num2))
                                      . arg(QString::number(ui->refpol->currentIndex())) . arg(QString::number(num3))
                                      . arg(QString::number(ui->refmode->currentIndex()))   );
    }
}

void MainWindow::on_setLimitBtn_clicked()
{
    bool Ok1;
    double num1= (ui->limit->text()).toDouble(&Ok1);

    if (!Ok1) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString(commonOrder->setThreshold).arg(QString::number(num1))  );
    }
}

void MainWindow::on_setFilterBtn_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double num1= (ui->filterAzi->text()).toDouble(&Ok1);
    double num2= (ui->filterPit->text()).toDouble(&Ok2);
    double num3= (ui->filterRol->text()).toDouble(&Ok3);
    double num4= (ui->filterPol->text()).toDouble(&Ok4);
    if(!Ok3||!Ok4){num3=num4=0;}
    if (!Ok1||!Ok2) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        ant_netManager->sendQStringID(1,  QString(commonOrder->setFilterInfo).arg(QString::number(num1)) . arg(QString::number(num2))
                                     . arg(QString::number(num3))   . arg(QString::number(num4)) );
          }
}

void MainWindow::on_setDeviceBtn_clicked()
{
    bool ok;
    QString inputPwd = QInputDialog::getText(this, "权限验证", "请输入操作密码：", QLineEdit::Password, "", &ok);
    // 用户点击取消 或 输入密码不匹配
    if (!ok || inputPwd != "qwerty")
    {
        QMessageBox::warning(this, "提示", "密码错误，操作已取消！");
        return; // 直接跳出函数，不执行后续设置
    }
        QString num1= (ui->SN->text());
        QString  num2= (ui->model->text());

        ant_netManager->sendQStringID(1,  QString(commonOrder->setDeviceInfo).arg(num1) . arg(num2)  );
}

void MainWindow::on_setPosition_clicked()
{
    bool Ok1,Ok2;
    double num1= (ui->setLon->text()).toDouble(&Ok1);
    double num2= (ui->setLat->text()).toDouble(&Ok2);

    if (!Ok1||!Ok2||num1>180||num1<-180||num2>90||num2<0) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString(commonOrder->setlocation).arg(QString::number(num1)) . arg(QString::number(num2))           );
    }
}
void MainWindow:: ModemDecode(const QByteArray &data)
{
     QString str = data.trimmed();
     QStringList parts = str.split(" ", Qt::SkipEmptyParts);
 qDebug() << "设备2 UDP 接收数据：" <<data;
        if(parts[0]=='C')//  C 自动发送   信噪比
        {
                if (parts.size() >= 3)
                {
                    bool ok1, ok2;
                    float num1 = parts[1].toFloat(&ok1);
                    float num2 = parts[2].toFloat(&ok2);

                    if (ok1 && ok2)
                    {
                          NoiseRatioDisplay(num1,num2);
                    }
                    else
                    {
                        qDebug() << "数字格式错误";
                    }
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='Y')//  E 查询返回   发射电平
               {
                    if (parts.size() >= 6)
                       {

                           {
                               StateDisplay(parts);
                           }

                       }
                       else
                       {
                           qDebug() << "数据格式不正确";
                       }
               }
        else if(parts[0]=='E')//  E 查询返回   发射电平
        {
             if (parts.size() >= 3)
                {
                    bool ok1, ok2;
                    int num1 = parts[1].toInt(&ok1);
                    int num2 = parts[2].toInt(&ok2);
                    double nu1=(double)num1/10;
                     double nu2=(double)num2/10;

                    if (ok1 && ok2)
                    {
                       TranLevelDisplay(nu1,nu2);
                    }
                    else
                    {
                        qDebug() << "数字格式错误";
                    }
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='H')//  H 查询返回   网管 频率 带宽
        {
              if (parts.size() >= 5)
                {
                    bool ok1, ok2,ok3,ok4;
                    uint32_t num1 = parts[1].toInt(&ok1);
                    uint32_t num2 = parts[2].toInt(&ok2);
                    uint32_t num3 = parts[3].toInt(&ok3);
                    uint32_t num4= parts[4].toInt(&ok4);
                    double nu1=num1/1000000;
                              double nu2=num2/1000;
                              double nu3=num3/1000000;
                              double nu4=num4/1000;


                    if (ok1 && ok2&&ok3 && ok4)
                    {
                       FreqSpan_MDisplay(nu1,nu2,nu3,nu4);
                    }
                    else
                    {
                        qDebug() << "数字格式错误";
                    }
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='T')//  H 查询返回   网管 频率 带宽
        {
              if (parts.size() >= 5)
                {
                    bool ok1, ok2,ok3,ok4;
                    uint32_t num1 = parts[1].toInt(&ok1);
                    uint32_t num2 = parts[2].toInt(&ok2);
                    uint32_t num3 = parts[3].toInt(&ok3);
                    uint32_t num4= parts[4].toInt(&ok4);
                    double nu1=num1/1000000;
                              double nu2=num2/1000;
                              double nu3=num3/1000000;
                              double nu4=num4/1000;


                    if (ok1 && ok2&&ok3 && ok4)
                    {
                       FreqSpan_BDisplay(nu1,nu2,nu3,nu4);
                    }
                    else
                    {
                        qDebug() << "数字格式错误";
                    }
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='V'&&parts[1]=='I')//  I 查询返回   网管 频率 带宽
        {
              if (parts.size() >=7)
                {
                    IP_Display(parts);
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='V'&&parts[1]=="DR")//  DR 查询返回
        {
             if (parts.size() >= 3)
                {
                    bool ok1, ok2;
                    int num1 = parts[2].toInt(&ok1);

                    if (ok1)
                    {
                       LossDisplay(num1);
                    }
                    else
                    {
                        qDebug() << "数字格式错误";
                    }
                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='V'&&parts[1]=="DEMOD")//  E 查询返回   发射电平
        {
             if (parts.size() >= 6)
                {

                       DEMOD_Display(parts);

                }
                else
                {

                    qDebug() << "数据格式不正确"<<parts;
                }
        }
        else if( parts[0]=='V'&&parts[1]=="MOD")//  E 查询返回   发射电平
        {
             if (parts.size() >= 6)
                {

                       MOD_Display(parts);

                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }

        else if( parts[0]=='V'&&parts[1]=="QBUC")//  E 查询返回   发射馈电查询
        {
             if (parts.size() >= 3)
                {

                    {
                        BUCPWRDisplay(parts);
                    }

                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
        else if( parts[0]=='V'&&parts[1]=="QLNB")//  E 查询返回   接收馈电查询
        {
            if (parts.size() >= 3)
               {

                   {
                       LNBPWRDisplay(parts);
                   }

                }
                else
                {
                    qDebug() << "数据格式不正确";
                }
        }
}
void  MainWindow:: NoiseRatioDisplay(const float &num1,const float &num2)
{
    QMetaObject::invokeMethod(this, [=]() {
           ui->noise_M->setText(QString::number(num1, 'f', 1));
           ui->noise_B->setText(QString::number(num2, 'f', 1));
       }, Qt::QueuedConnection);
}
void  MainWindow:: TranLevelDisplay(const double &num1,const double &num2)
{
    QMetaObject::invokeMethod(this, [=]() {
           if (!ui->TranLevel_M->hasFocus())
           ui->TranLevel_M->setText(QString::number(num1, 'f', 1));
           if (!ui->TranLevel_B->hasFocus())
           ui->TranLevel_B->setText(QString::number(num2, 'f', 1));
       }, Qt::QueuedConnection);
}
 void MainWindow::   FreqSpan_MDisplay(const double &num1,const double &num2,const double &num3,const double &num4)
 {
     QMetaObject::invokeMethod(this, [=]() {
         if (!ui->RecFreq_M->hasFocus())
             ui->RecFreq_M->setText(QString::number(num1, 'f', 3));
         if (!ui->RecSpan_M->hasFocus())
             ui->RecSpan_M->setText(QString::number(num2, 'f', 3));
         if (!ui->SenFreq_M->hasFocus())
             ui->SenFreq_M->setText(QString::number(num3, 'f', 3));
         if (!ui->SenSpan_M->hasFocus())
             ui->SenSpan_M->setText(QString::number(num4, 'f', 3));
     }, Qt::QueuedConnection);
 }
 void MainWindow::   FreqSpan_BDisplay(const double &num1,const double &num2,const double &num3,const double &num4)
 {
     QMetaObject::invokeMethod(this, [=]() {
           if (!ui->RecFreq_B->hasFocus())
            ui->RecFreq_B->setText(QString::number(num1, 'f', 3));
            if (!ui->RecSpan_B->hasFocus())
            ui->RecSpan_B->setText(QString::number(num2, 'f', 3));
             if (!ui->SenFreq_B->hasFocus())
            ui->SenFreq_B->setText(QString::number(num3, 'f', 3));
              if (!ui->SenSpan_B->hasFocus())
            ui->SenSpan_B->setText(QString::number(num4, 'f', 3));
        }, Qt::QueuedConnection);
 }
 void MainWindow::IP_Display(const QStringList &data)
 {
     QMetaObject::invokeMethod(this, [=]() {
            ui->modem_SN->setText(data[2]);
            ui->M_IP->setText(data[3]);
            ui->M_mask->setText(data[4]);
            ui->B_IP->setText(data[5]);
            ui->B_mask->setText(data[6]);
        }, Qt::QueuedConnection);
 }
  void MainWindow:: LossDisplay(const float &num1)
  {
      QMetaObject::invokeMethod(this, [=]() {
             ui->loss_B->setText(QString::number(num1));

         }, Qt::QueuedConnection);
  }
  void  MainWindow:: StateDisplay(const QStringList &data)
  {
      QMetaObject::invokeMethod(this, [=]() {

          if(data[1]=="1")
          {
//              ui->pushButton_MS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #52C41A;"   // 背景色
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
              ui->pushButton_MS->setStyleSheet(localConnect->getBtnStyleSuccess());
          }
          else{
//              ui->pushButton_MS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #FA8C16;"   // 背景色  警告橙
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
                  ui->pushButton_MS->setStyleSheet(localConnect->getBtnStyleWarn());
          }
          if(data[2]=="1")
          {
//              ui->pushButton_MC->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #52C41A;"   // 背景色
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
               ui->pushButton_MC->setStyleSheet(localConnect->getBtnStyleSuccess());
              modem_CW_M=true;
              ui->label_CW_M->setText("打开");
              ui->CW_M->setText("关闭");
          }
          else{
//              ui->pushButton_MC->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #FA8C16;"   // 背景色  警告橙
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
                  ui->pushButton_MC->setStyleSheet(localConnect->getBtnStyleWarn());
              modem_CW_M=false;
              ui->label_CW_M->setText("关闭");
              ui->CW_M->setText("打开");
          }
          if(data[3]=="1")
          {
//              ui->pushButton_BS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #52C41A;"   // 背景色
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
               ui->pushButton_BS->setStyleSheet(localConnect->getBtnStyleSuccess());
          }
          else{
//              ui->pushButton_BS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #FA8C16;"   // 背景色  警告橙
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
                  ui->pushButton_BS->setStyleSheet(localConnect->getBtnStyleWarn());
          }
          if(data[4]=="1")
          {
//              ui->pushButton_BC->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #52C41A;"   // 背景色
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
               ui->pushButton_BC->setStyleSheet(localConnect->getBtnStyleSuccess());
              modem_CW_B=true;
              ui->label_CW_B->setText("打开");
              ui->CW_B->setText("关闭");
          }
          else{
//              ui->pushButton_BC->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #FA8C16;"   // 背景色  警告橙
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
                 ui->pushButton_BC->setStyleSheet(localConnect->getBtnStyleWarn());
              modem_CW_B=false;
              ui->label_CW_B->setText("关闭");
              ui->CW_B->setText("打开");
          }
          if(data[5]=="1")
          {
//              ui->pushButton_IS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #52C41A;"   // 背景色
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
               ui->pushButton_IS->setStyleSheet(localConnect->getBtnStyleSuccess());
          }
          else{
//              ui->pushButton_IS->setStyleSheet(
//                          "QPushButton{"
//                          "    background-color: #FA8C16;"   // 背景色  警告橙
//                          "    color: black;"                // 文字颜色
//                          "    border: none;"                // 无边框
//                          "    border-radius: 20px;"          // 圆角
//                          "padding:5px 10px;"
//                          "}"
//                          );
              ui->pushButton_IS->setStyleSheet(localConnect->getBtnStyleWarn());
          }


      }, Qt::QueuedConnection);

  }
  void  MainWindow:: BUCPWRDisplay(const QStringList &data)
  {
      QMetaObject::invokeMethod(this, [=]() {


          if(data[3]=="1")         {

              modem_BUC_10=true;
              ui->BUC_10MHz->setText("关闭");
              ui->BUC_10MHz_display->setText("打开");
          }
          else{

              modem_BUC_10=false;
              ui->BUC_10MHz->setText("打开");
              ui->BUC_10MHz_display->setText("关闭");
          }
          if(data[2]=="1")         {

              modem_BUC_Vo=true;
              ui->BUC_Voltage->setText("关闭");
               ui->BUC_Voltage_display->setText("打开");
          }
          else{

              modem_BUC_Vo=false;
              ui->BUC_Voltage->setText("打开");
              ui->BUC_Voltage_display->setText("关闭");
          }


      }, Qt::QueuedConnection);

  }
  void  MainWindow:: LNBPWRDisplay(const QStringList &data)
  {
      QMetaObject::invokeMethod(this, [=]() {


          if(data[3]=="1")         {

              modem_LNB_10=true;
              ui->LNB_10MHz->setText("关闭");
                ui->LNB_10MHz_display->setText("打开");
          }
          else{

              modem_LNB_10=false;
              ui->LNB_10MHz->setText("打开");
              ui->LNB_10MHz_display->setText("关闭");
          }
          if(data[2]=="1")         {

              modem_LNB_Vo=true;
              ui->LNB_Voltage->setText("关闭");
                 ui->LNB_Voltage_display->setText("打开");
          }
          else{

              modem_LNB_Vo=false;
              ui->LNB_Voltage->setText("打开");
               ui->LNB_Voltage_display->setText("关闭");
          }


      }, Qt::QueuedConnection);

  }

  void   MainWindow::  MOD_Display(const QStringList &data)
  {
      QMetaObject::invokeMethod(this, [=]() {
            if (!ui->mode_M_t->hasFocus())
             ui->mode_M_t->setText(data[2]);
              if (!ui->code_M_t->hasFocus())
             ui->code_M_t->setText(data[3]);
                if (!ui->mode_B_t->hasFocus())
             ui->mode_B_t->setText(data[4]);
                  if (!ui->code_B_t->hasFocus())
             ui->code_B_t->setText(data[5]);
         }, Qt::QueuedConnection);
  }
  void   MainWindow::  DEMOD_Display(const QStringList &data)
  {
      QMetaObject::invokeMethod(this, [=]() {
            if (!ui->mode_M_r->hasFocus())
             ui->mode_M_r->setText(data[2]);
              if (!ui->code_M_r->hasFocus())
             ui->code_M_r->setText(data[3]);
                if (!ui->mode_B_r->hasFocus())
             ui->mode_B_r->setText(data[4]);
                  if (!ui->code_B_r->hasFocus())
             ui->code_B_r->setText(data[5]);
         }, Qt::QueuedConnection);
  }
  void MainWindow::on_checkBox_toggled(bool checked)
  {
      if(checked)
          sendTimer->start();
      else
          sendTimer->stop();

  }
void DataProcessor::run()
{
    QString str = QString::fromUtf8(m_data);
    QStringList result = str.split(',', Qt::SkipEmptyParts);
    emit processFinished(result);
}

//=============================
// { 猫设置 发送命
//=============================

void MainWindow::on_setFreq_M_clicked()
{
    bool Ok1,Ok2;
    double num1= (ui->RecFreq_M->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_M->text()).toDouble(&Ok2);
    if (!Ok1||!Ok2) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("h %1 %2\r\n").arg(QString::number(num1*1000000)) . arg(QString::number(num2*1000));
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}

void MainWindow::on_setSpan_M_clicked()
{
    bool Ok1,Ok2;
    double num1= (ui->RecFreq_M->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_M->text()).toDouble(&Ok2);
    if (!Ok1||!Ok2) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("h %1 %2\r\n").arg(QString::number(num1*1000000)) . arg(QString::number(num2*1000));
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}


void MainWindow::on_setSpan_B_t_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double num1= (ui->RecFreq_B->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_B->text()).toDouble(&Ok2);
    double num3= (ui->SenFreq_B->text()).toDouble(&Ok3);
    double num4= (ui->SenSpan_B->text()).toDouble(&Ok4);
    if (!Ok1||!Ok2||!Ok3||!Ok4) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("t %1 %2 %3 %4\r\n").arg(QString::number(num1*1000000))
                . arg(QString::number(num2*1000)).arg(QString::number(num3*1000000))
                . arg(QString::number(num4*1000));
        ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
    }
}

void MainWindow::on_setFreq_B_t_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double num1= (ui->RecFreq_B->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_B->text()).toDouble(&Ok2);
    double num3= (ui->SenFreq_B->text()).toDouble(&Ok3);
    double num4= (ui->SenSpan_B->text()).toDouble(&Ok4);
    if (!Ok1||!Ok2||!Ok3||!Ok4) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("t %1 %2 %3 %4\r\n").arg(QString::number(num1*1000000))
                . arg(QString::number(num2*1000)).arg(QString::number(num3*1000000))
                . arg(QString::number(num4*1000));
        ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
    }
}

void MainWindow::on_setSpan_B_r_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double num1= (ui->RecFreq_B->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_B->text()).toDouble(&Ok2);
    double num3= (ui->SenFreq_B->text()).toDouble(&Ok3);
    double num4= (ui->SenSpan_B->text()).toDouble(&Ok4);
    if (!Ok1||!Ok2||!Ok3||!Ok4) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("t %1 %2 %3 %4\r\n").arg(QString::number(num1)) . arg(QString::number(num2)).arg(QString::number(num3)) . arg(QString::number(num4));
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}

void MainWindow::on_setFreq_B_r_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double num1= (ui->RecFreq_B->text()).toDouble(&Ok1);
    double num2= (ui->RecSpan_B->text()).toDouble(&Ok2);
    double num3= (ui->SenFreq_B->text()).toDouble(&Ok3);
    double num4= (ui->SenSpan_B->text()).toDouble(&Ok4);
    if (!Ok1||!Ok2||!Ok3||!Ok4) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("t %1 %2 %3 %4\r\n").arg(QString::number(num1)) . arg(QString::number(num2)).arg(QString::number(num3)) . arg(QString::number(num4));
        ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}
// } 串口数据处理函数
void MainWindow::on_CW_B_clicked()
{
    QString s1,s2;
    if(modem_CW_M)s1="1";else s1="0";
     if(modem_CW_B)s2="0";else s2="1";modem_CW_B=!modem_CW_B;
    QString str=  QString("v CSW %1 %2\r\n").arg(s1) . arg(s2);
    ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
}

void MainWindow::on_CW_M_clicked()
{
    QString s1,s2;
    if(modem_CW_M)s1="0";else s1="1";modem_CW_M=!modem_CW_M;
     if(modem_CW_B)s2="1";else s2="0"; 
    QString str=  QString("v CSW %1 %2\r\n").arg(s1) . arg(s2);
    ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
}

void MainWindow::on_LNB_10MHz_clicked()
{
    QString s1,s2;
    if(modem_LNB_Vo)s1="1";else s1="0";
     if(modem_LNB_10)s2="0";else s2="1";modem_LNB_10=!modem_LNB_10;
    QString str=  QString("v LNB %1 %2\r\n").arg(s1) . arg(s2);
    ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
}

void MainWindow::on_LNB_Voltage_clicked()
{
    QString s1,s2;
    if(modem_LNB_Vo)s1="0";else s1="1";modem_LNB_Vo=!modem_LNB_Vo;
     if(modem_LNB_10)s2="1";else s2="0";
    QString str=  QString("v LNB %1 %2\r\n").arg(s1) . arg(s2);
   ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
}

void MainWindow::on_BUC_10MHz_clicked()
{
    QString s1,s2;
    if(modem_BUC_Vo)s1="1";else s1="0";
     if(modem_BUC_10)s2="0";else s2="1";modem_BUC_10=!modem_BUC_10;
    QString str=  QString("v BUC %1 %2\r\n").arg(s1) . arg(s2);
   ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
}

void MainWindow::on_BUC_Voltage_clicked()
{
    QString s1,s2;
    if(modem_BUC_Vo)s1="0";else s1="1";modem_BUC_Vo=!modem_BUC_Vo;
     if(modem_BUC_10)s2="1";else s2="0";
    QString str=  QString("v BUC %1 %2\r\n").arg(s1) . arg(s2);
   ant_netManager->tcpSendToDevice2(str.toLatin1());// 发给设备2
}


void MainWindow::on_checkBox_2_toggled(bool checked)
{
    if(checked)    getAntTimer->start();
    else getAntTimer->stop();
}



void MainWindow::on_pwm_B_clicked()
{
    bool Ok1,Ok2;
    double num1= (ui->TranLevel_M->text()).toDouble(&Ok1);
    double num2= (ui->TranLevel_B->text()).toDouble(&Ok2);
    num1=num1*10;
    num2=num2*10;
    if (!Ok1||!Ok2) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {

        QString str=  QString("e %1 %2\r\n").arg(QString::number(num1)) . arg(QString::number(num2));
       ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}

void MainWindow::on_pwm_M_clicked()
{
    bool Ok1,Ok2;
    double num1= (ui->TranLevel_M->text()).toDouble(&Ok1);
    double num2= (ui->TranLevel_B->text()).toDouble(&Ok2);
    num1=num1*10;
    num2=num2*10;

    if (!Ok1||!Ok2||num1>0||num1<-400||num2>0||num2<-400) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        QString str=  QString("e %1 %2\r\n").arg(QString::number((int)num1)) . arg(QString::number((int)num2));
       ant_netManager->tcpSendToDevice2(str.toLatin1()); // 发给设备2
    }
}



void MainWindow::on_BUCGainButton_clicked()
{
    bool Ok1;
    double num1= ui->bucgainvalue->text().toDouble(&Ok1);

    if (!Ok1&&num1>70&&num1<50) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
        ant_netManager->sendQStringID(1,  QString("#gain,set buc gain,%1*ff\r\n").arg(QString::number(num1)));
        ant_netManager->sendQStringID(1,  QString("#gain,set buc gain,%1*ff\r\n").arg(QString::number(num1)));
    }
}

void MainWindow::on_BUCSwitchButton_clicked()
{
    if(!buc_send_state)
    {

        buc_send_state=true;
         ui->BUCSwitchButton->setText("关闭");
         ant_netManager->sendQStringID(1,  QString("#gain,set buc on*ff\r\n"));
          ant_netManager->sendQStringID(1,  QString("#gain,set buc on*ff\r\n"));
    }
    else{
         buc_send_state=false;
        ui->BUCSwitchButton->setText("打开");
        ant_netManager->sendQStringID(1,  QString("#gain,set buc off*ff\r\n"));
         ant_netManager->sendQStringID(1,  QString("#gain,set buc off*ff\r\n"));
    }
}


double MainWindow::getSpeed1()
{
    bool Ok;
    double num= (ui->speed1->text()).toDouble(&Ok);
    if (!Ok) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
return 0.0;
    }
    else return num;
}


void MainWindow::on_pit_Z_pressed()
{
     ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(3).arg(MainWindow::getSpeed1())); // 发给设备1
}
void MainWindow::on_pit_F_pressed()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(4).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_azi_F_pressed()
{
     ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(2).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_azi_Z_pressed()
{
     ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(1).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_rol_Z_pressed()
{
     ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(5).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_rol_F_pressed()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(6).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_pol_F_pressed()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(8).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_pol_Z_pressed()
{
     ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(7).arg(MainWindow::getSpeed1())); // 发给设备1
}

void MainWindow::on_pit_Z_released()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_azi_F_released()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_azi_Z_released()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_pit_F_released()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_rol_F_released()
{
  ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_rol_Z_released()
{
  ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_pol_F_released()
{
  ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_pol_Z_released()
{
    ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_pushButton_9_clicked()
{
   ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(0).arg(0)); // 发给设备1
}

void MainWindow::on_pushButton_10_clicked()
{
    bool Ok;
    double num= (ui->speed2->text()).toDouble(&Ok);
    if (!Ok) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else {
 ant_netManager->sendQStringID(1,commonOrder->manualcontrolvel.arg(ui->modeCbB->currentIndex() ).arg(num)); // 发给设备1

    }
}


void MainWindow::on_readCurrAngle_clicked()
{
    ui->currentAzi->setText(ui->CurAzi->text());
    ui->currentPit->setText(ui->CurPit->text());
    ui->currentRol->setText(ui->CurRol->text());
    ui->currentPol->setText(ui->CurPol->text());
}

void MainWindow::on_setControlAng_clicked()
{
    bool Ok1,Ok2,Ok3,Ok4;
    double azi= (ui->currentAzi->text()).toDouble(&Ok1);
    double pit= (ui->currentPit->text()).toDouble(&Ok2);
    double rol= (ui->currentRol->text()).toDouble(&Ok3);
    double pol= (ui->currentPol->text()).toDouble(&Ok4);
    if (!Ok1||!Ok2||!Ok3||!Ok4) {
        QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );
    }
    else
    {
         ant_netManager->sendQStringID(1,commonOrder->manualcontrolangle.arg(azi).arg(pit).arg(rol).arg(pol)); // 发给设备1
   }
}


void MainWindow::on_tabWidget_currentChanged(int index)
{
    tabnum=index;
}

void MainWindow::on_setSateBtn_clicked()
{
    QString str="0",str1="3",str2,str3,str4;
     double freq ,lon,sym,localFreq=0;
     bool cOk1,cOk2,cOk3; // 用于判断转换是否成功


        freq= (ui->sateFreq->text()).toDouble(&cOk1);



        lon=(ui->sateLon->text()).toDouble(&cOk2);
         if(ui->longitude->currentIndex()==1)lon*=-1;
            sym= (ui->sateSym->text()).toDouble(&cOk3);

         if(ui->radioH->isChecked()==true)str="0";
        else if(ui->radioV->isChecked()==true)str="1";
        else if(ui->radioL->isChecked()==true)str="2";
        else if(ui->radioR->isChecked()==true)str="3";
uint8_t mode=ui->sateMod->currentIndex()+1;


         if (!cOk1||!cOk2||!cOk3) {
             QMessageBox::warning( this, "警告", "参数输入错误！", QMessageBox::Ok );

         }
         else{
             if(freq <15000){

                 ant_netManager->sendQStringID(1,commonOrder->autosearch.arg(freq).arg(lon).arg(str).arg(3).arg(sym).arg(mode).arg(2)); // 发给设备1
                              }
                 else{
                     ant_netManager->sendQStringID(1,commonOrder->autosearch.arg(freq).arg(lon).arg(0).arg(str).arg(sym).arg(mode).arg(1)); // 发给设备1

                 }

   }
}
void MainWindow::setGlobalWidgetStyle(QWidget *widget)
{
    if (!widget) return;
        if (widget->inherits("QLabel"))
        {
            widget->setStyleSheet(localConnect->getLabelStyle());
        }
        else if (widget->inherits("QLineEdit"))
        {
            widget->setStyleSheet(localConnect->getLineEditStyle());
        }
        else if (widget->inherits("QComboBox"))
        {
            widget->setStyleSheet(localConnect->getComboBoxStyle());
        }
        else if (widget->inherits("QPushButton"))
        {
            QPushButton *btn = qobject_cast<QPushButton*>(widget);
            // 状态指示灯跳过通用按钮样式
            QStringList skipBtnNames = {
                "PLState", "TemState", "SendState",
                "pushButton_MS", "pushButton_MC",
                "pushButton_BS", "pushButton_BC",
                "pushButton_IS"
            };
            if(skipBtnNames.contains(btn->objectName()))
                return;
            // 默认主蓝色按钮
            btn->setStyleSheet(localConnect->getBtnStyleNormal());
        }
        // 复选框美化
        else if(widget->inherits("QCheckBox"))
        {
            widget->setStyleSheet(R"(
                QCheckBox{font-size:10pt;color:#333;spacing:6px;}
                QCheckBox::indicator{width:16px;height:16px;border-radius:4px;border:1px solid #dcdfe6;background:#fff;}
                QCheckBox::indicator:checked{background:#165DFF;border-color:#165DFF;image:url(:/res/check);}
            )");
        }
        // 单选框美化
        else if(widget->inherits("QRadioButton"))
        {
            widget->setStyleSheet(R"(
                QRadioButton{font-size:10pt;color:#333;spacing:6px;}
                QRadioButton::indicator{width:16px;height:16px;border-radius:8px;border:1px solid #dcdfe6;background:#fff;}
                QRadioButton::indicator:checked{border-color:#165DFF;}
                QRadioButton::indicator:checked::subcontrol-origin:indicator;
                QRadioButton::indicator:checked::subcontrol-position:center;
                QRadioButton::indicator:checked::indicator{width:8px;height:8px;background:#165DFF;border-radius:4px;}
            )");
        }
        foreach (QObject* child, widget->children())
        {
            QWidget* childWidget = qobject_cast<QWidget*>(child);
            if (childWidget)
            {
                setGlobalWidgetStyle(childWidget);
            }
        }
}

