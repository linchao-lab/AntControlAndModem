#ifndef COMMONORDER_H
#define COMMONORDER_H
#include <QString>

class CommonOrder
{
public:
    CommonOrder();
    //查询
     QString getSystemState = "#gain,get system state*ff\r\n";
      QString getAntNet = "#gain,get local ip*ff\r\n";
      QString getCalibAnt= "#gain,get calib ant*ff\r\n" ;
      QString getCalibAdu = "#gain,get calib adu*ff\r\n";
      QString getRefSearch = "#gain,get ref search*ff\r\n";
      QString getThreshold = "#gain,get catch threshold*ff\r\n";
      QString getAntInfo = "#gain,get softver*ff\r\n";
      QString getDeviceInfo ="#gain,get device info*ff\r\n";
      QString getHumitureInfo ="#gain,get humiture*ff\r\n";
      QString getFilterInfo ="#gain,get filter*ff\r\n";


      QString getImuCalib = "#gain,get calib imu*ff\r\n";
      QString setImuCalib = "#gain,static calib imu*ff\r\n";
      QString setImuCalibReset = "#gain,reset calib imu*ff\r\n";
      QString setImuCalibManual = "#gain,manual trig driftz*ff\r\n";
      QString setResetImuCalib = "#gain,set driftz,0*ff\r\n";
      QString debugopen = "#gain,debug open*ff\r\n";
      QString debugclose = "#gain,debug close*ff\r\n";

      // 设置
      QString setantnet = "#gain,set local ip,%s,%s,%s,%s,%s,%s,%s,%s,%s*ff\r\n ";// 天线网络
      QString setCalibAnt = "#gain,set calib ant,%1,%2,%3,%4,%5,%6,%7,%8*ff\r\n";
      QString setCalibAdu = "#gain,set calib adu,%1,%2,%3*ff\r\n";
      QString manualcontrolvel = "#gain,manual control vel,%1,%2*ff\r\n";
      QString manualpause = "#gain,motion pause*ff\r\n";
      QString manualcontrolangle = "#gain,manual control ang,%1,%2,%3,%4*ff";
      QString autosearch = "#gain,auto search,%1,%2,%3,%4,%5,%6,%7*ff";
      QString setRefSearch = "#gain,set ref search,%1,%2,%3,%4,%5*ff";
      QString setThreshold = "#gain,set catch threshold,%1*ff\r\n";
      QString setlocation = "#gain,set location,%1,%2*ff\r\n";
      QString setFilterInfo="#gain,set filter,%1,%2,%3,%4*ff\r\n";
      QString setDeviceInfo="#gain,set device info,%1,%2*ff\r\n";


              //cmd
                QString getCalibAntc = "$cmd,get calib ant*ff\r\n";
                 QString getCalibAduc = "$cmd,get calib adu*ff\r\n";
  QString getRefSearchc = "$cmd,get ref search*ff\r\n";
         QString getThresholdc = "$cmd,get agc threshold*ff\r\n";
          QString getFilterInfoc ="$cmd,get filter*ff\r\n";
          QString getDeviceInfoc ="$cmd,get device info*ff\r\n";
           QString getSystemStatec = "$cmd,get system state*ff\r\n";
              // ////
               QString autosearchc = "$cmd,auto search,%s,%s,%s,%s,%s,%s,%s*ff";
                QString manualsearchc = "$cmd,manual search,%s,%s*ff\r\n";
                QString searchstopc = "$cmd,stop search*ff\r\n";
                   QString manualcontrolc = "$cmd,manual control,%s,%s,%s,%s*ff";
                     QString setCalibAntc = "$cmd,set calib ant,%s,%s,%s,%s,0,0,0*ff\r\n";
                      QString setCalibAduc = "$cmd,set calib adu,%s,%s,%s*ff\r\n";
                       QString setRefSearchc = "$cmd,set ref search,%s,%s,%s,%s,%s*ff";
                        QString setThresholdc = "$cmd,agc threshold,%s*ff\r\n";
                        QString setFilterInfoc="$cmd,set filter,%s,%s,%s,%s*ff\r\n";
                        QString setDeviceInfoc="$cmd,set device info,%s,%s*ff\r\n";
                           QString setlocationc="$cmd,position,%s,%s*ff\r\n";
};

#endif // COMMONORDER_H
