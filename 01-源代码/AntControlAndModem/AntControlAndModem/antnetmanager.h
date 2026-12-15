#ifndef ANTNETMANAGER_H
#define ANTNETMANAGER_H

#include <QObject>
#include <QUdpSocket>
#include <QHostAddress>
#include <QMutex>
#include <QQueue>
#include <QTimer>
#include <QThread>
#include"GlobalVariable.h"
#include "ringbuffer.h"  // 需确保RingBuffer类已定义
#include <QMap>
#include <QTcpServer>
#include <QTcpSocket>

// 定义一个设备信息结构体，存储每个外部设备的IP、端口、数据缓冲区
struct DeviceInfo {
    QHostAddress addr;       // 设备IP
    quint16 port = 0;        // 设备端口
    RingBuffer* buffer = nullptr; // 该设备独立接收缓冲区
};

class antNetManager: public QObject
{
    Q_OBJECT

public:

    explicit antNetManager(QObject *parent = nullptr);
        ~antNetManager();

    // ========== 核心接口：多设备管理 ==========

       void addDevice(int deviceId, const QString& ip, quint16 port); // 添加设备（ID:1/2/3）
       bool sendToDevice(int deviceId, const QByteArray& data); // 发给指定设备

       // 读取指定设备的数据
       QByteArray readDeviceData(int deviceId, qint32 maxLen = 1024*1024);
       qint32 deviceAvailableData(int deviceId) const; // 设备待读数据大小


    bool openPort( quint16 localPort);
    bool closePort();
    bool setRemoteAddress(const QString &addr, quint16 port);
    bool sendData(const QByteArray &data);
    bool sendQString(const  QString &data);
    bool sendQStringID(int deviceId, const  QString &data);
    void setMaxReceiveBufferSize(qint64 maxSize);
    void setMaxSendQueueSize(int maxSize);
    void clearReceiveBuffer();
    void clearSendQueue();
    uint32_t readData(uint8_t *buffer, uint32_t maxLen);
    QByteArray readReceivedData(qint32 maxLen);
    qint32 availableDataSize() const;
    bool isUdpOpen() const;
    quint16 currentLocalPort() const;


    // ==================== TCP 服务器接口 ====================
    bool startTcpServer(quint16 listenPort);  // 启动TCP服务器
    void stopTcpServer();                     // 停止TCP服务器
    bool tcpSendToDevice2(const QByteArray &data); // TCP发往设备2
    QByteArray tcpReadDevice2();               // TCP读设备2数据
    bool isTcpConnected() const;               // TCP是否已连接
void disconnectTcpClient();
signals:
    void errorOccurred(const QString &errMsg);
    void udpStateChanged(bool isOpen);
    void sendQueueStatusChanged(int queueSize);
    void newDataReceived(int deviceId);
   //   void newDataFromDevice(int deviceId); // 关键信号：哪个设备来了新数据
    void dataReceived();  // 兼容原有逻辑，可根据需求保留/删除
    void receiveBufferSizeChanged(qint64 newSize); // 新增
    void tcpClientConnected();    // TCP客户端已连接
    void tcpClientDisconnected(); // TCP断开
    void tcpDataReceived();       // TCP收到数据
private slots:
    void onReadyRead();
    void processSendQueue();
    void handleError(QAbstractSocket::SocketError error);
 //   bool enqueueSendData(const QByteArray &data);
  //  void dataSent(qint64 bytes);
    // TCP 槽函数
        void onTcpNewConnection();       // 有新客户端接入
        void onTcpClientDisconnected();  // 客户端断开
        void onTcpClientError(QAbstractSocket::SocketError err);
        void onTcpReadyRead();           // TCP收到数据
private:
    QUdpSocket *m_udpSocket;
    RingBuffer *m_ringBuffer;
    QTimer *m_sendTimer;
    QQueue<QByteArray> m_sendQueue;  // 发送队列
    QMutex m_queueMutex;             // 线程安全锁
    QMutex m_remoteMutex;

    QHostAddress m_remoteAddr;
    QHostAddress m_lastSenderAddr;   // 记录最后一个发送方地址（可选）
    quint16 m_remotePort;

    QMutex m_dynamicPortMutex;
    quint16 m_lastSenderPort_2=0;        // 记录最后一个发送方端口（可选）
    quint16 m_localPort=6003;
    QHostAddress m_targetAddr;
     quint16 m_targetPort=6003;


    uint32_t m_maxReceiveBufferSize;  // 最大接收缓冲区大小
    int m_maxSendQueueSize;          // 最大发送队列长度


    // 核心成员

    bool m_isPortOpen = false;

    // 多设备管理：key=设备ID(1/2/3)，value=设备信息
    QMap<int, DeviceInfo> m_devices;

    mutable QMutex m_deviceMutex; // 线程安全锁
     int findDeviceId(const QHostAddress& addr, quint16 port) const;


      // ==================== TCP 服务端 ====================
      QTcpServer *m_tcpServer;       // TCP服务器
      QTcpSocket *m_tcpSocket;      // 与设备2的TCP连接
      quint16 m_tcpListenPort;      // TCP监听端口
      bool m_isTcpServerRunning;
      bool m_isTcpConnected;
    //  QMutex m_tcpMutex;
      mutable QMutex m_tcpMutex;
};

#endif // ANTNETMANAGER_H
