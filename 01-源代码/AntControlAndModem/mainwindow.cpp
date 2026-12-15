#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMenuBar>
#include <QScreen>
#include <QCoreApplication>
#include "GlobalVariable.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    showMaximized();//最大化
    // 获取屏幕信息
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();

    dpiRatio = screen->logicalDotsPerInch() / 96.0; // 计算DPI缩放比例

    // 根据DPI和屏幕尺寸动态计算窗口大小
    //       int baseWidth = 1600;  // 基准宽度
    //       int baseHeight = 900;  // 基准高度

    //       // 动态计算窗口尺寸，考虑屏幕大小和DPI
    //       int windowWidth = qMin(qRound(baseWidth * dpiRatio), screenRect.width() * 9 / 10);
    //       int windowHeight = qMin(qRound(baseHeight * dpiRatio), screenRect.height() * 9 / 10);

    //       // 居中显示
    //       int x = screenRect.x() + (screenRect.width() - windowWidth) / 2;
    //       int y = screenRect.y() + (screenRect.height() - windowHeight) / 2;

    //       setGeometry(x, y, windowWidth, windowHeight);

    // 设置字体大小根据DPI调整
    QFont font = this->font();
    font.setPointSizeF(font.pointSizeF() * dpiRatio*0.8);
    this->setFont(font);
    //状态栏
//    stBar =statusBar();
//    setStatusBar(stBar);
    // 状态栏添加DPI信息
//    connectMessage5 = new QLabel(this);
//    connectMessage5->setText(QString::number(dpiRatio));
//    stBar->addWidget(connectMessage5);

//    connectMessage6 = new QLabel(this);
//    connectMessage6->setText("无校验");

    //标签控件

    //菜单栏
    QMenuBar * bar= menuBar();
    //将菜单栏放入窗口
    bar->setStyleSheet(
                "QMenuBar { font-size: 12pt; }"  // 菜单栏本身的字体大小
                "QMenu { font-size: 12pt; }"     // 下拉菜单的字体大小
                "QAction { font-size: 12pt; }"   // 菜单项的字体大小
                );
    //菜单的返回值
    QMenu *fileMenu=bar->addMenu("设备连接");
    //创建菜单项
    QAction * localnetwindow= fileMenu->addAction("本地网口");
    fileMenu->addSeparator();
    QAction * antnetwindow =fileMenu->addAction("天线网口");
    fileMenu->addSeparator();
    QAction * modemnetwindow =fileMenu->addAction("设备网口");
    fileMenu->addSeparator();
    QAction * closewindow =fileMenu->addAction("关闭软件");
    fileMenu->addSeparator();

     connect(localnetwindow, &QAction::triggered, this, &MainWindow::onOpenLocalNetWindow);
      connect(antnetwindow, &QAction::triggered, this, &MainWindow::onOpenAntNetWindow);
        connect(closewindow, &QAction::triggered, this, &MainWindow::close);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::scaleFontsForAllWidgets(QWidget* widget,  qreal scaleFactor)
{
    // 安全性判断：若父控件为空，直接返回
    if (!widget) return;


    // -------------------------- 1. 优先处理控件自身设置的字体（核心：解决“天线状态”问题） --------------------------
    // 获取控件自身的字体（而非继承的）：“天线状态”标签这里会拿到14pt
    QFont widgetFont = widget->font();
    qreal originalSize = widgetFont.pointSizeF();

    // 保存原始字体大小（仅首次保存，避免多次缩放累积误差）
    if (!widget->property("originalFontPointSize").isValid()) {
        widget->setProperty("originalFontPointSize", originalSize);
        // 调试：打印“天线状态”等控件的原始字体大小（发布时可删除）
        if (widget->objectName() == "label") { // “天线状态”标签的objectName是“label”
      //      qDebug() << "[控件字体调试] 找到'天线状态'标签，原始大小：" << originalSize << "pt";
        }
    } else {
        // 后续缩放时，读取首次保存的原始大小（避免用已缩放的大小再次计算）
        originalSize = widget->property("originalFontPointSize").toReal();
    }

    // 计算缩放后的字体大小，并应用到控件
    qreal scaledSize = originalSize * scaleFactor;
    widgetFont.setPointSizeF(scaledSize);
    widget->setFont(widgetFont);

    // 调试：确认“天线状态”标签的缩放结果（发布时可删除）
    if (widget->objectName() == "label") {
    //    qDebug() << "[控件字体调试] '天线状态'标签缩放后大小：" << scaledSize << "pt（dpiRatio：" << scaleFactor << "）";
    }

    // -------------------------- 2. 处理带HTML标签的QLabel（如“故障状态”，不影响“天线状态”） --------------------------
    if (widget->inherits("QLabel")) {
        QLabel* label = qobject_cast<QLabel*>(widget);
        QString originalText = label->text();
        if (originalText.startsWith("<")) { // 仅处理HTML文本
            QRegExp rx("font-size\\s*:\\s*(\\d+)\\s*pt", Qt::CaseInsensitive);
            int pos = 0;
            QString processedText = originalText;
            while ((pos = rx.indexIn(processedText, pos)) != -1) {
                int htmlOriginalPt = rx.cap(1).toInt();
                int htmlScaledPt = qRound(htmlOriginalPt * scaleFactor);
                processedText.replace(rx.pos(1), rx.cap(1).length(), QString::number(htmlScaledPt));
                pos += rx.matchedLength();
            }
            if (processedText != originalText) {
                label->setText(processedText);
            }
        }
    }

    // -------------------------- 3. 递归遍历所有子控件（确保“天线状态”标签被遍历到） --------------------------
    foreach (QObject* child, widget->children()) {
        QWidget* childWidget = qobject_cast<QWidget*>(child);
        if (childWidget) {
            // 调试：打印正在处理的控件名称（确认“label”被遍历到，发布时可删除）
            //  qDebug() << "[递归调试] 正在处理控件：" << childWidget->objectName();
            scaleFontsForAllWidgets(childWidget, scaleFactor);
        }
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
    bool connectSuccess = connect(localConnect, &LocalConnect::sendDataToParent,this, &MainWindow::receiveDataFromLocalConnect );
    // 检查连接是否成功（调试用，发布时可删除）
    if (!connectSuccess) {
        //    qDebug() << "Error: 信号槽连接失败！";
        QMessageBox::warning(this, "错误", "串口窗口信号连接失败，请重试！");
        delete localConnect;
        localConnect = nullptr;
        return;
    }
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
    int childWidth = qRound(350 * dpiRatio);  //
    int childHeight = qRound(330 * dpiRatio); //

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
  //  bool connectSuccess = connect(antConnect, &AntConnect::sendDataToParent,this, &MainWindow::receiveDataFromAntNet );
    // 检查连接是否成功（调试用，发布时可删除）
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
    connect(this, &MainWindow::sendDataToNetConnect, antConnect, &AntConnect::receiveDataFromParent);
    connect(antConnect, &AntConnect::destroyed, this, &MainWindow::onAntConnectDestroyed);






    // 6. 定位并显示子窗口
    //          QRect parentRect = this->geometry();
    //          QRect childRect(0, 0, 310, 270);
    childRect.moveCenter(parentRect.center());
    netConnect->setGeometry(childRect);
    netConnect->show();

}

void MainWindow::receiveDataFromLocalConnect(const QStringList &data){
    if(connectState==0){


        bool ok;
        QString localAddr= data.at(0);
        quint16 localPort = data.at(1).toUShort(&ok);
        if ((!ok)||(localPort<0)||(localPort>65535)) {
            QMessageBox::warning(this, "错误", "本地端口格式错误");
            return;
        }

        QHostAddress targetAddr;
        targetName  = data.at(2);
        if (!targetAddr.setAddress(targetName)) {
            QMessageBox::warning(this, "错误", "目标IP格式错误");
            return;
        }

        targetPort= data.at(3).toUShort(&ok);
        if((!ok)||(targetPort<0)||(targetPort>65535)) {
            QMessageBox::warning(this, "错误", "目标端口格式错误");
            return;
        }



        if ((!netManager->openPort(localAddr,localPort))||(!netManager->setRemoteAddress(targetName, targetPort))){
            QMessageBox::critical(this, "错误", "端口打开失败：可能被占用或无权限");
        }
        else
        {
            netName=localAddr;netPort=localPort;
            lastIP=targetName;lastPort=targetPort;
            connectState=2;
            connectMessage->setText("           网口连接");
            connectMessage2->setText(targetName);
            connectMessage3->setText(QString::number(targetPort));
            QStringList netname=getnet();
            emit sendDataToNet(netname);
            m_periodicTimer->start();


            connect(netManager, &NetManager::newDataReceived, this, &AntControl::handleDataReceived);
            connect(netManager, &NetManager::errorOccurred, this, &AntControl::handleError);

              rw->WriteNet(targetName,targetPort);
        }

    }
    else if(connectState==2){
        connectState=0;
          m_periodicTimer->stop();
        netManager->closePort();
        connectMessage->setText("           网口断开");
        connectMessage2->setText("");
        connectMessage3->setText("");
        QStringList netname=getnet();
        emit sendDataToNet(netname);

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
