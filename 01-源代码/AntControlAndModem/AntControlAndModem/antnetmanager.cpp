#include "antnetmanager.h"

antNetManager::antNetManager(QObject *parent)
    : QObject(parent),
      m_maxReceiveBufferSize(1024 * 1024),  // 默认1MB接收缓冲区
      m_maxSendQueueSize(5000),            // 默认最大5000条发送队列
       m_udpSocket(new QUdpSocket(this)),
      m_ringBuffer(nullptr),
      m_sendTimer(nullptr),

      m_remotePort(0),m_localPort(0),
     m_isPortOpen(false),

     m_tcpServer(new QTcpServer(this)),// TCP 初始化
          m_tcpSocket(nullptr),
          m_tcpListenPort(9999), // 默认TCP监听端口
          m_isTcpServerRunning(false),
          m_isTcpConnected(false)

{

    // 1. 初始化
    m_ringBuffer = new RingBuffer(m_maxReceiveBufferSize);
    m_sendTimer = new QTimer(this);
    m_sendTimer->setInterval(10);
    m_sendTimer->start();


    connect(m_udpSocket, &QUdpSocket::readyRead,this, &antNetManager::onReadyRead,Qt::DirectConnection);
    connect(m_udpSocket, QOverload<QAbstractSocket::SocketError>::of(&QUdpSocket::error),
            this, &antNetManager::handleError);
    connect(m_sendTimer, &QTimer::timeout, this, &antNetManager::processSendQueue);

    // 初始化TCP服务器
      connect(m_tcpServer, &QTcpServer::newConnection, this, &antNetManager::onTcpNewConnection);
}
 antNetManager::~antNetManager()
{

    // 1. 确保关闭UDP端口
    closePort();
    stopTcpServer();

    QMutexLocker locker(&m_deviceMutex);
        for (auto& info : m_devices) {
            delete info.buffer;
        }
    // 2. 释放资源（定时器、Socket、缓冲区）
    if (m_sendTimer) {
        m_sendTimer->stop();
        delete m_sendTimer;
    }
    delete m_udpSocket;
        delete m_ringBuffer;
}
bool antNetManager::openPort(quint16 localPort)
{
    if (m_isPortOpen) closePort();

QHostAddress localAddr(localLastIP);
        // ========== 关键：必须加这个模式 ==========
        bool ok = m_udpSocket->bind(
            /*QHostAddress::Any,*/
           localAddr,
            localPort,
            QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint  // 👈 加上

        );

        if (!ok) {
            emit errorOccurred("UDP绑定失败：" + m_udpSocket->errorString());
            qDebug() << "bangdingwangkou失败" ;
            return false;
        }
    qDebug() << "bangdingwangkou ：" <<localLastIP<<"+++" <<localPort ;
        m_localPort = localPort;
        m_isPortOpen = true;
     //   emit udpStateChanged(true);
        return true;
}

bool antNetManager::closePort()
{
    if (m_isPortOpen) {

        m_udpSocket->close();
        m_isPortOpen = false;
        m_localPort = 0;  // 重置本地端口
        clearSendQueue(); // 关闭时清空发送队列

stopTcpServer();
      disconnectTcpClient();
    }
    return m_isPortOpen;
}
void antNetManager::addDevice(int deviceId, const QString &ip, quint16 port)
{
    QMutexLocker locker(&m_deviceMutex);
    DeviceInfo info;
    info.addr = QHostAddress(ip);
    info.port = port;
    info.buffer = new RingBuffer(1024*1024); // 每个设备1M缓冲区
    m_devices[deviceId] = info;
}
bool antNetManager::sendToDevice(int deviceId, const QByteArray &data)
{
    if (!m_isPortOpen || data.isEmpty())
            return false;

        QMutexLocker locker(&m_deviceMutex);
        if (!m_devices.contains(deviceId))
            return false;

        DeviceInfo& info = m_devices[deviceId]; // 用引用，可直接更新
        QHostAddress ip = info.addr;
        quint16 port = info.port;
        // --------------------------
        // 设备2：永远用最新端口
        // --------------------------
        if (deviceId == 2) {
            QMutexLocker lock(&m_dynamicPortMutex);
            if (m_lastSenderPort_2 != 0) {
                port = m_lastSenderPort_2;
                info.port = port; // 同步更新
            }
            qDebug() << "📤 发送到设备2：" << ip << ":" << port;
        }

        qint64 len = m_udpSocket->writeDatagram(data, ip, port);
        return (len == data.size());
}

// ===================== 4. 读取指定设备的数据 =====================
QByteArray antNetManager::readDeviceData(int deviceId, qint32 maxLen)
{
    QByteArray res;
    QMutexLocker locker(&m_deviceMutex);
    if (!m_devices.contains(deviceId)) return res;

    auto buf = m_devices[deviceId].buffer;
    uint8_t temp[maxLen];
    uint32_t readLen = buf->read(temp, maxLen);
    if (readLen > 0) {
        res = QByteArray((char*)temp, readLen);
    }
    return res;
}

// ===================== 5. 自动识别来源设备（核心） =====================
void antNetManager::onReadyRead()
{

    while (m_udpSocket->hasPendingDatagrams()) {
        QByteArray datagram;
        QHostAddress senderAddr;
        quint16 senderPort;

        datagram.resize(m_udpSocket->pendingDatagramSize());
        m_udpSocket->readDatagram(datagram.data(), datagram.size(), &senderAddr, &senderPort);

        int devId = findDeviceId(senderAddr, senderPort);
        if (devId == -1) {
            if (senderAddr.toString() == FDLastIP) {  // 改成你真实的设备2IP
                  addDevice(2, senderAddr.toString(), senderPort);
                qDebug() << "✅ 自动发现设备2，已添加：" << senderAddr << ":" << senderPort;
                QMutexLocker lock2(&m_deviceMutex);
                if (m_devices.contains(2)) {
                    m_devices[2].port = senderPort;
                }
                m_lastSenderPort_2 = senderPort;

                FDLastPort=m_lastSenderPort_2;

                // ========== 发现设备2 → 自动启动 TCP 服务器 ==========
                if (!m_isTcpServerRunning) {
                    startTcpServer(localLastPort); // 监听 9999
                }
                devId = 2;
            } else {
                continue;
            }
        }

        // 写入缓冲区
        QMutexLocker locker(&m_deviceMutex);
        m_devices[devId].buffer->write((uint8_t*)datagram.data(), datagram.size());

        emit newDataReceived(devId);
    }
}

// 根据IP+端口匹配设备ID
int antNetManager::findDeviceId(const QHostAddress &addr, quint16 port) const
{
    QMutexLocker locker(&m_deviceMutex);
       quint32 senderIpv4 = addr.toIPv4Address();

       for (auto it = m_devices.begin(); it != m_devices.end(); ++it) {
           const DeviceInfo& info = it.value();
           quint32 deviceIpv4 = info.addr.toIPv4Address();
           int devId = it.key();

           if (devId == 2) {
               if (deviceIpv4 == senderIpv4)
                   return devId;
           } else {
               if (deviceIpv4 == senderIpv4 && info.port == port)
                   return devId;
           }
       }
       return -1;
}
bool antNetManager::startTcpServer(quint16 listenPort)
{
    QMutexLocker lock(&m_tcpMutex);

    if (m_isTcpServerRunning) return true;

    m_tcpListenPort = listenPort;
    if (!m_tcpServer->listen(QHostAddress::Any, m_tcpListenPort)) {
        emit errorOccurred("TCP服务器启动失败：" + m_tcpServer->errorString());
        return false;
    }

    m_isTcpServerRunning = true;
    qDebug() << "TCP服务器启动成功，监听端口：" << m_tcpListenPort;
    return true;
}

void antNetManager::stopTcpServer()
{
    QMutexLocker lock(&m_tcpMutex);

       if (m_tcpSocket) {
           m_tcpSocket->disconnect();
           m_tcpSocket->close();
           m_tcpSocket->deleteLater();
           m_tcpSocket = nullptr;
       }

       if (m_tcpServer) {
           m_tcpServer->close();  // 真正释放监听端口
       }
m_tcpServer->close();
       m_isTcpServerRunning = false;
       m_isTcpConnected = false;
    }
void antNetManager::disconnectTcpClient()
{
    QMutexLocker lock(&m_tcpMutex);

    if (m_tcpSocket) {
        // 先断开信号，防止回调时崩溃
        m_tcpSocket->disconnect();
        m_tcpSocket->close();
        m_tcpSocket->deleteLater();
        m_tcpSocket = nullptr;
    }

    m_isTcpConnected = false;
}
void antNetManager::onTcpNewConnection()
{
     qDebug() << "设备2 TCPXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX：";
    QTcpSocket *socket = m_tcpServer->nextPendingConnection();
    if (!socket) return;


    QMutexLocker lock(&m_tcpMutex); // 必须加锁！

        // 清理旧连接（防止覆盖导致野指针）
        if (m_tcpSocket)
        {
            m_tcpSocket->disconnectFromHost();
            m_tcpSocket->deleteLater();
            m_tcpSocket = nullptr;
        }



            m_tcpSocket = socket;
            m_isTcpConnected = true;

            connect(m_tcpSocket, &QTcpSocket::disconnected, this, &antNetManager::onTcpClientDisconnected);
            connect(m_tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error),
                    this, &antNetManager::onTcpClientError);
            connect(m_tcpSocket, &QTcpSocket::readyRead, this, &antNetManager::onTcpReadyRead);

            emit tcpClientConnected();

        }
void antNetManager::onTcpReadyRead()
{
    QMutexLocker lock(&m_tcpMutex);

        // 安全判断
        if (!m_tcpSocket || !m_isTcpConnected) return;

        // 循环读取所有数据（解决只读一次就卡死）
        while (m_tcpSocket->bytesAvailable() > 0)
        {
            QByteArray data = m_tcpSocket->readAll();
            if (data.isEmpty()) break;

            qDebug() << "设备2 TCP 接收数据长度：" << data.size();

            // 写入缓冲区
            QMutexLocker locker(&m_deviceMutex);
            if (m_devices.contains(2))
            {
                m_devices[2].buffer->write((uint8_t*)data.data(), data.size());

            }

           emit newDataReceived(2);
        }
}
void antNetManager::onTcpClientDisconnected()
{
    QMutexLocker lock(&m_tcpMutex);

        // 已经断开就直接返回，防止重复调用崩溃
    if (m_tcpSocket) {
            m_tcpSocket->deleteLater();
            m_tcpSocket = nullptr;
        }

        m_isTcpConnected = false;
        emit tcpClientDisconnected();
        qDebug() << "设备2 TCP 断开连接"   ;
}

void antNetManager::onTcpClientError(QAbstractSocket::SocketError err)
{
//    // 【必须先加锁】所有操作都在锁内，防止多线程崩溃
//      QMutexLocker lock(&m_tcpMutex);

//      // 空指针直接返回
//      if (!m_tcpSocket) {
//          m_isTcpConnected = false;
//          return;
//      }

//      // 打印错误
//      qDebug() << "TCP 错误：" << m_tcpSocket->errorString();

//      // 安全关闭socket
//      m_tcpSocket->disconnect();
//      m_tcpSocket->close();
//      m_tcpSocket->deleteLater();
//      m_tcpSocket = nullptr;

//      // 更新状态
//      m_isTcpConnected = false;
//      if (m_isTcpServerRunning) {
//              m_tcpServer->close();
//              m_tcpServer->listen(QHostAddress::Any, m_tcpListenPort);
//          }

//      // 【关键】网线断开 → 同时关闭 UDP，彻底清理状态
//      closePort();
//       emit tcpClientDisconnected();       // 通知UI断开
//         emit errorOccurred("TCP异常断开：" );
    Q_UNUSED(err);
        QMutexLocker lock(&m_tcpMutex);

        if (m_tcpSocket) {
            m_tcpSocket->disconnect();
            m_tcpSocket->deleteLater();
            m_tcpSocket = nullptr;
        }

        m_isTcpConnected = false;
        emit tcpClientDisconnected();

        // 关键：不关闭UDP，不关闭服务器，只重置连接，允许设备2重连
        if (m_tcpServer && !m_tcpServer->isListening()) {
            m_tcpServer->listen(QHostAddress::Any, m_tcpListenPort);
        }
}
bool antNetManager::tcpSendToDevice2(const QByteArray &data)
{
    QMutexLocker lock(&m_tcpMutex);
    if (!m_tcpSocket) return false;
    if (!m_isTcpConnected || !m_tcpSocket || data.isEmpty()) {
        return false;
    }

    qint64 len = m_tcpSocket->write(data);
    m_tcpSocket->flush();
    return (len == data.size());
}

QByteArray antNetManager::tcpReadDevice2()
{
    return readDeviceData(2);
}
bool antNetManager::isTcpConnected() const
{

    return m_isTcpConnected;
}
// ===================== 工具函数 =====================
qint32 antNetManager::deviceAvailableData(int deviceId) const
{
    QMutexLocker locker(&m_deviceMutex);
    if (!m_devices.contains(deviceId)) return 0;
    return m_devices[deviceId].buffer->usedSize();
}
bool antNetManager::setRemoteAddress(const QString & addr, quint16 port)
{
        QHostAddress targetAddr(addr);
       if (targetAddr.isNull()) {
           emit errorOccurred("无效的目标IP地址：" + addr);
           return false;
       }

       // 验证目标端口（1-65535）
       if (port < 1 || port > 65535) {
           emit errorOccurred("无效的目标端口：" + QString::number(port));
           return false;
       }

       m_targetAddr = targetAddr;
       m_targetPort = port;
       return  true;
}
bool antNetManager::sendData(const QByteArray &data)
{
    // 1. 前置校验：端口未开/数据为空
    if (!m_isPortOpen) {
           emit errorOccurred(tr("UDP端口未打开，无法发送数据"));
           return false;
       }

       if (m_targetAddr.isNull() || m_targetPort == 0) {
           emit errorOccurred("发送失败：未设置目标地址和端口（需先调用setTarget）");
           return false;
       }
       if (data.isEmpty()) {
           emit errorOccurred("发送失败：数据为空");
           return false;
       }

       // 发送UDP数据报
       qint64 bytesSent = m_udpSocket->writeDatagram(
           data.constData(),  // 更安全的const数据指针
           data.size(),
           m_targetAddr,
           m_targetPort
       );

       // 检查发送结果
       if (bytesSent == -1) {
           emit errorOccurred("发送失败：" + m_udpSocket->errorString());
           return false;
       } else if (bytesSent != data.size()) {
           emit errorOccurred(QString("发送不完整：预期%1字节，实际发送%2字节")
                             .arg(data.size()).arg(bytesSent));
           return false;
       }

       // 发送成功
    //   emit dataSent(bytesSent);
       return true;
}

bool antNetManager::sendQString(const  QString &data)
{
    // 复用sendData，统一字符串转字节数组逻辑
    return sendData(data.toLatin1());
}

bool antNetManager::sendQStringID(int deviceId, const  QString &data)
{
    // 复用sendData，统一字符串转字节数组逻辑
    return sendToDevice(deviceId,data.toLatin1());
}
void antNetManager::setMaxReceiveBufferSize(qint64 maxSize)
{
    // 1. 无效大小直接返回
    if (maxSize <= 0 || static_cast<uint32_t>(maxSize) == m_maxReceiveBufferSize) {
        return;
    }

    // 2. 线程安全重建环形缓冲区
    QMutexLocker locker(&m_queueMutex);
    delete m_ringBuffer;
    m_maxReceiveBufferSize = static_cast<uint32_t>(maxSize);
    m_ringBuffer = new RingBuffer(m_maxReceiveBufferSize);
  //  emit errorOccurred(tr("UDP环形缓冲区容量已更新为 %1 字节").arg(m_maxReceiveBufferSize));
    emit receiveBufferSizeChanged(m_maxReceiveBufferSize);
}

void antNetManager::setMaxSendQueueSize(int maxSize)
{
    // 仅允许设置正整数大小
    if (maxSize > 0) {
        QMutexLocker locker(&m_queueMutex);
        m_maxSendQueueSize = maxSize;
    }
}

void antNetManager::clearReceiveBuffer()
{
    // 清空环形缓冲区（线程安全由RingBuffer内部保证）
    m_ringBuffer->clear();
}

void antNetManager::clearSendQueue()
{
    // 线程安全清空发送队列
    QMutexLocker locker(&m_queueMutex);
    m_sendQueue.clear();
    emit sendQueueStatusChanged(0);
}

uint32_t antNetManager::readData(uint8_t *buffer, uint32_t maxLen)
{
    // 底层读取接口：供外部模块从环形缓冲区取数据（线程安全）
    if (!buffer || maxLen == 0) {
        return 0;
    }
    return m_ringBuffer->read(buffer, maxLen);
}

QByteArray antNetManager::readReceivedData(qint32 maxLen)
{
    // 上层QByteArray读取接口：兼容原有逻辑，内部调用底层readData
    QByteArray data;
    if (maxLen <= 0) {
        return data;
    }

    uint8_t *tempBuffer = new uint8_t[maxLen];
    uint32_t readLen = readData(tempBuffer, static_cast<uint32_t>(maxLen));
    if (readLen > 0) {
        data = QByteArray(reinterpret_cast<char*>(tempBuffer), readLen);
      //  emit dataReceived();
    }

    delete[] tempBuffer;
    return data;
}

qint32 antNetManager::availableDataSize() const
{
    // 查询缓冲区已用大小（供外部判断是否需要读取）
    return static_cast<qint32>(m_ringBuffer->usedSize());
}

bool antNetManager::isUdpOpen() const
{
    // 统一状态查询接口，与SerialManager的isSerialOpen对应
    return m_isPortOpen;
}

quint16 antNetManager::currentLocalPort() const
{
    // 查询当前绑定的本地端口
    return m_localPort;
}

void antNetManager::processSendQueue()
{
    if (!m_isPortOpen || m_sendQueue.isEmpty()) {
           return;
       }
    QHostAddress remoteAddr = m_targetAddr;
       quint16 remotePort = m_targetPort;
       // 加锁获取远程地址的副本
//       QHostAddress remoteAddr;
//       quint16 remotePort = 0;
       {
           QMutexLocker locker(&m_remoteMutex);
           if (m_remotePort == 0 || m_remoteAddr.isNull()) {
               emit errorOccurred(tr("未设置远程地址或端口"));
               return;
           }
           remoteAddr = m_remoteAddr;
           remotePort = m_remotePort;
       }

       QMutexLocker locker(&m_queueMutex);
       while (!m_sendQueue.isEmpty()) {
           QByteArray data = m_sendQueue.dequeue();
           qint64 sentLen = m_udpSocket->writeDatagram(data, remoteAddr, remotePort);

           if (sentLen == -1) {
               emit errorOccurred(tr("UDP发送失败: %1").arg(m_udpSocket->errorString()));
           } else if (sentLen != data.size()) {
               emit errorOccurred(tr("UDP数据发送不完整: 预期%1字节，实际%2字节")
                                 .arg(data.size()).arg(sentLen));
           }
       }

       emit sendQueueStatusChanged(m_sendQueue.size());
}

void antNetManager::handleError(QAbstractSocket::SocketError error)
{
    // 直接使用整数常量（兼容所有 Qt 5.x 版本）
    if (error == 0 /* NoError */ || error == 13 /* NotOpenError */) {
        return;
    }
    QString errMsg = m_udpSocket->errorString();
    emit errorOccurred(errMsg);

    if (error == 4 /* AddressInUseError */ ||
        error == 5 /* PermissionError */ ||
        error == 9 /* ResourceError */) {
        closePort();
    }
}
