#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QTimer>
#include <QMessageBox>
#include <QLabel>
#include <QHostInfo>
#include <QThread>
#include "localconnect.h"
#include "antconnect.h"
#include "modemconnect.h"
#include "readandwrite.h"
#include "antnetmanager.h"
#include "commonorder.h"
#include <QInputDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
        QThread *revice_dataThread;
private:
    Ui::MainWindow *ui;
      QStatusBar *stBar ;//状态栏消息
      LocalConnect *localConnect;  // 仅用于跟踪当前打开的窗口
      AntConnect *antConnect;  //
      ModemConnect *modemConnect;
       antNetManager *ant_netManager;
        ReadAndWrite *rw;
       CommonOrder  *commonOrder;

          QTimer * sendTimer;
             QTimer * getAntTimer;
          int time_num=0;
            QAction *connectAction;
            double getSpeed1();
            QStringList mode={"全部停止","方位正转","方位反转","俯仰正转","俯仰反转","横滚/发射正转","横滚/发射反转","接收极化正转","接收极化反转"};

      QString antTargetIP;
      quint16 antTargetPort=0;
      QString TDTargetIP;
      quint16 TDTargetPort=0;
      QString FDTargetIP;
      quint16 FDTargetPort=0;
       QString netName;quint16 netPort;

        QVector<QVector<QString>>  StarList;
        const int FifoLen = 1024;
         bool m_isFrameSync = false;
           bool buc_send_state = false;//功放输出状态
       QByteArray m_antReceiveCache;  // 天线数据接收缓存（拼接半包用）
          QMutex m_antCacheMutex;        // 线程安全锁          
          QByteArray m_ModemReceive;  // 数据接收缓存（拼接半包用）
             QMutex m_ModemMutex;        // 线程安全锁
quint8 antsendnum =0;
             QList<QString>  refp ;
               QList<QString>  refm ;
               void setGlobalWidgetStyle(QWidget *widget);
void sendTimeString();
void sendGetAntString();
qint8 calculateChecksum(const QByteArray &dataToCheck);
QPair<QChar, QChar> splitChecksumToTwoChars(qint8 checksum);
      QStringList   getnet();
     void scaleFontsForAllWidgets(QWidget* widget,  qreal scaleFactor);
  //   void receiveDataFromLocalConnect(const QStringList &data);
     void  receiveDataFromAntNet(const QStringList &data);

     void onLocalConnectDestroyed();
    void  onAntConnectDestroyed();
      void  onModemConnectDestroyed();
      void handleDataReceived();
      void handleError(const QString &msg);
      void onNetNewDataReceived(int devId, const QByteArray &data);
      bool GetDataFromFIFO(const QByteArray& inData,
                                       QByteArray& outFrame,
                                       QByteArray& outUnparsed);
void AntDataDecode(const QByteArray &data);
void ModemDecode(const QByteArray &data);
void AntStateDisplay(const QByteArray &data);
void AntCalibDisplay(const QByteArray &data);
void AduCalibDisplay(const QByteArray &data);
void refSearchDisplay(const QByteArray &data);
void deviceInfoplay(const QByteArray &data);
void  thresholdDisplay(const QByteArray &data);
void  filterDisplay(const QByteArray &data);
void bucStateDisplay(const QByteArray &data);
void sendData(const QString &Sdata);

void onSetFormFirst();
void   NoiseRatioDisplay(const float &num1,const float &num2);
void TranLevelDisplay(const double &num1,const double &num2);
 void  FreqSpan_MDisplay(const double &num1,const double &num2,const double &num3,const double &num4);
void  FreqSpan_BDisplay(const double &num1,const double &num2,const double &num3,const double &num4);
void IP_Display(const QStringList &data);
 void LossDisplay(const float &num1);
void   StateDisplay(const QStringList &data);
void   PWM_10_Display(const QStringList &data);
void   MOD_Display(const QStringList &data);
void   DEMOD_Display(const QStringList &data);
void   BUCPWRDisplay(const QStringList &data);
void   LNBPWRDisplay(const QStringList &data);
private slots:
    void onOpenLocalNetWindow();  // 修改为private slot
     void onOpenAntNetWindow();
    void onOpenAllConnect();
    


    void on_getAntCalibBtn_clicked();

    void on_getAduCalibBtn_clicked();

    void on_getRefBtn_clicked();

    void on_getLimitBtn_clicked();

    void on_getFilterBtn_clicked();

    void on_getDeviceBtn_clicked();

    void on_setAntCalibBtn_clicked();

    void on_setAduCalibBtn_clicked();

    void on_setRefBtn_clicked();

    void on_setLimitBtn_clicked();

    void on_setFilterBtn_clicked();

    void on_setDeviceBtn_clicked();

    void on_setPosition_clicked();

    void on_checkBox_toggled(bool checked);

    void on_setFreq_M_clicked();

    void on_setSpan_M_clicked();


    void on_setSpan_B_t_clicked();

    void on_setFreq_B_t_clicked();

    void on_setSpan_B_r_clicked();

    void on_setFreq_B_r_clicked();

    void on_CW_B_clicked();

    void on_CW_M_clicked();

    void on_LNB_10MHz_clicked();

    void on_LNB_Voltage_clicked();

    void on_BUC_10MHz_clicked();

    void on_BUC_Voltage_clicked();

    void on_sateName_currentIndexChanged(int index);

    void on_checkBox_2_toggled(bool checked);

    void on_pwm_B_clicked();

    void on_pwm_M_clicked();



    void on_BUCGainButton_clicked();

    void on_BUCSwitchButton_clicked();
    void on_pit_Z_pressed();

    void on_pit_Z_released();

    void on_pit_F_pressed();

    void on_azi_F_pressed();

    void on_azi_Z_pressed();

    void on_rol_Z_pressed();

    void on_rol_F_pressed();

    void on_pol_F_pressed();

    void on_pol_Z_pressed();

    void on_azi_F_released();

    void on_azi_Z_released();

    void on_pit_F_released();

    void on_rol_F_released();

    void on_rol_Z_released();

    void on_pol_F_released();

    void on_pol_Z_released();

    void on_pushButton_9_clicked();

    void on_pushButton_10_clicked();



    void on_setControlAng_clicked();

    void on_readCurrAngle_clicked();

    void on_tabWidget_currentChanged(int index);

    void on_setSateBtn_clicked();

signals:
    // 向子窗口发送数据的信号
  void sendDataToLocalConnect(const QStringList &data);
    void sendDataToAntConnect(const QStringList &data);
    void sendDataToAntData( const QByteArray &data);

};
// 将DataProcessor作为独立类，而非嵌套类
class DataProcessor : public QThread
{
    Q_OBJECT
public:
    explicit DataProcessor(const QByteArray &data, QObject *parent = nullptr)
        : QThread(parent), m_data(data) {}

signals:
    void processFinished(const QStringList &result);

protected:
    void run() override;

private:
    QByteArray m_data;


};
#endif // MAINWINDOW_H
