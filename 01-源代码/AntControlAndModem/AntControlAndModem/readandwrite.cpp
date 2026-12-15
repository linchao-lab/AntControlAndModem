#include "readandwrite.h"

#include <QSettings>


#include <QVector>
#include <QDebug>



ReadAndWrite::ReadAndWrite()
{
    // 检查并创建配置文件
     //  checkAndCreateConfigFile();
}
// 获取配置文件路径（与程序同级目录）
QString ReadAndWrite::getConfigFilePath()
{
    // 获取应用程序所在目录
    QString appDir = QDir::currentPath();
    // 配置文件名为AntConfig.ini

    return QDir(appDir).filePath("AntConfig.ini");
}

// 检查并创建配置文件
// 检查并创建配置文件，返回二维数组指针
QVector<QVector<QString>>  ReadAndWrite::checkAndCreateConfigFile(const QString filePath)
{
    // 先释放旧数据（避免内存泄漏）
   // freeSatinfo();

    QFile file(filePath);
 // qDebug() << "端口名称: " << filePath;
       if (!file.exists()) {
           // 文件不存在：创建文件并写入默认内容
           QSettings settings(filePath, QSettings::IniFormat);
           settings.setIniCodec("UTF-8"); // 设置编码为UTF-8，支持中文

           settings.beginGroup("AntSet");
           settings.setValue("SateNum", 2); // 卫星数量为2

           // 第一个卫星（索引0）
           settings.setValue("SateName0", "中星10号 水平");
           settings.setValue("SateLon0", 110.5);
           settings.setValue("SateBea0", 12745);
           settings.setValue("SatePol0", "水平");
           settings.setValue("SateSym0", "0");
           settings.setValue("SateMod0", "0");

           // 第二个卫星（索引1，修正了之前的索引错误）
           settings.setValue("SateName1", "中星10号 垂直");
           settings.setValue("SateLon1", 110.5);
           settings.setValue("SateBea1", 12748);
           settings.setValue("SatePol1", "垂直");
           settings.setValue("SateSym1", "0");
           settings.setValue("SateMod1", "0");

           settings.endGroup();

           settings.sync(); // 强制将数据写入磁盘

           return {}; // 新创建文件，返回空指针
    } else {
           try{
        // 文件存在：读取数据到二维数组并返回
        QSettings settings(filePath, QSettings::IniFormat);
        settings.setIniCodec("UTF-8");  // 解决中文乱码
        settings.beginGroup("AntSet");

        // 读取卫星数量（默认0，无效时返回空）
        bool ok;
        m_num = settings.value("SateNum", 0).toInt(&ok);
        if (!ok || m_num <= 0) {
            settings.endGroup();
            return {};
        }

        satinfo.resize(m_num); // 先初始化行数为卫星数量
        for (int i = 0; i < m_num; ++i) {
            satinfo[i].resize(6); // 每行初始化6列（对应6个属性：名称、经度、波束等）
        }
        // 读取每个卫星的6个属性
        for (int i = 0; i < m_num; ++i) {
            satinfo[i][0] = settings.value(QString("SateName%1").arg(i), "").toString().trimmed();
            satinfo[i][1] = settings.value(QString("SateLon%1").arg(i), "").toString().trimmed();
            satinfo[i][2] = settings.value(QString("SateBea%1").arg(i), "").toString().trimmed();
            satinfo[i][3] = settings.value(QString("SatePol%1").arg(i), "").toString().trimmed();
            satinfo[i][4] = settings.value(QString("SateSym%1").arg(i), "").toString().trimmed();
            satinfo[i][5] = settings.value(QString("SateMod%1").arg(i), "").toString().trimmed();
        }

        settings.endGroup();

        return satinfo;  // 返回有效数组指针
          }

           catch (const std::exception& e) {
    //           qDebug() << "标准异常：" << e.what();
               return {};
           }

    }
}
QVector<QVector<QString>>  ReadAndWrite::checkAndCreateThisConfigFile(const QString filePath)
{
    // 先释放旧数据（避免内存泄漏）
   // freeSatinfo();
newPath=filePath;
    QFile file(filePath);
 // qDebug() << "端口名称: " << filePath;
       if (!file.exists()) {
           // 文件不存在：创建文件并写入默认内容
           QSettings settings(filePath, QSettings::IniFormat);
           settings.setIniCodec("UTF-8"); // 设置编码为UTF-8，支持中文


           settings.beginGroup("ThisSet");
            settings.setValue("lastLocal_IP",localLastIP); // 上次网络地址
           settings.setValue("lastLocal_Port",localLastPort); // 上次网络地址
           settings.setValue("lastAnt_IP",antLastIP); // 上次网络地址
           settings.setValue("lastAnt_Port",antLastPort); // 上次网络端口
           settings.setValue("lastFD_IP",FDLastIP); // 上次网络地址
           settings.setValue("lastFD_Port",FDLastPort); // 上次网络端口
              settings.endGroup();
           settings.sync(); // 强制将数据写入磁盘

           return {}; // 新创建文件，返回空指针
    } else {
           try{
        // 文件存在：读取数据到二维数组并返回
        QSettings settings(filePath, QSettings::IniFormat);
        settings.setIniCodec("UTF-8");  // 解决中文乱码

          settings.beginGroup("ThisSet");
          bool ok1;

      localLastIP=settings.value("lastLocal_IP").toString().trimmed();
          localLastPort=(settings.value("lastLocal_Port").toString().trimmed()).toUInt();
        antLastIP=settings.value("lastAnt_IP").toString().trimmed();
      antLastPort=(settings.value("lastAnt_Port").toString().trimmed()).toUInt();
        FDLastIP=settings.value("lastFD_IP").toString().trimmed();
        FDLastPort=(settings.value("lastFD_Port").toString().trimmed()).toUInt();

            settings.endGroup();
        return satinfo;  // 返回有效数组指针
          }

           catch (const std::exception& e) {
    //           qDebug() << "标准异常：" << e.what();
               return {};
           }

    }
//         qDebug() << "111111113：" <<kukaDoubleBand;
}

void ReadAndWrite::WriteNet(const QString &ip,const quint16 &port){
           if (newPath.isEmpty()) {
                 newPath = getConfigFilePath(); // 兜底默认路径
             }
           QSettings settings(newPath, QSettings::IniFormat);
           settings.setIniCodec("UTF-8"); // 设置编码为UTF-8，支持中文
           settings.beginGroup("ThisSet");
             settings.setValue("lastLocal_IP",localLastIP); // 上次网络地址
           settings.setValue("lastLocal_Port",localLastPort); // 上次网络地址
           settings.setValue("lastAnt_IP",antLastIP); // 上次网络地址
           settings.setValue("lastAnt_Port",antLastPort); // 上次网络端口
           settings.setValue("lastFD_IP",FDLastIP); // 上次网络地址
           settings.setValue("lastFD_Port",FDLastPort); // 上次网络端口

              settings.endGroup();
           settings.sync(); // 强制将数据写入磁盘
       }
       void ReadAndWrite::WriteData(const QString &ip,const quint16 &port,const quint8 &verify,const quint8 &order){
           if (newPath.isEmpty()) {
                 newPath = getConfigFilePath(); // 兜底默认路径
             }
           QSettings settings(newPath, QSettings::IniFormat);
           settings.setIniCodec("UTF-8"); // 设置编码为UTF-8，支持中文
           settings.beginGroup("ThisSet");
           settings.setValue("lastAnt_IP",ip); // 上次网络地址
           settings.setValue("lastAnt_Port",port); // 上次网络端口
            settings.setValue("verify",verify); //
             settings.setValue("order",order); //
       //      settings.setValue("double",kukaDoubleBand); //
              settings.endGroup();
           settings.sync(); // 强制将数据写入磁盘
       }

