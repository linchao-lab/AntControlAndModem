#include "commonorder.h"

CommonOrder::CommonOrder()
{
    QString getSystemState ;
     QString getAntNet ;
     QString getCalibAnt ;
     QString getCalibAdu;
     QString getRefSearch;
     QString getThreshold;
     QString getAntInfo ;
     QString getDeviceInfo;
     QString getHumitureInfo ;


     QString getImuCalib ;
     QString setImuCalib;
     QString setImuCalibReset;
     QString setImuCalibManual ;
     QString setResetImuCalib;
     QString debugopen ;
     QString debugclose ;

     // 设置
     QString setantnet = "#gain,set local ip,%1,%2,%3,%4,%5,%6,%7,%8,%9*ff\r\n ";// 天线网络
     QString calibant = "#gain,set calib ant,%1,%2,%3,%4,%5,%6,%7*ff\r\n";
     QString calibadu = "#gain,set calib adu,%s,%s,%s*ff\r\n";
     QString manualsearchvel = "#gain,manual control vel,%s,%s*ff\r\n";
     QString manualpause = "#gain,motion pause*ff";
     QString manualcontrolangle = "#gain,manual control ang,%s,%s,%s,%s*ff";
     QString autosearch = "#gain,auto search,%s,%s,%s,%s,%s,%s,%s*ff";
     QString setrefsearch = "#gain,set ref search,%s,%s,%s,%s,%s*ff";
     QString setThreshold = "#gain,set catch threshold,%s*ff\r\n";
     QString setlocation = "#gain,set location,%s,%s*ff";

}
