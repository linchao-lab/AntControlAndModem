#ifndef READANDWRITE_H
#define READANDWRITE_H

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDir>
#include "GlobalVariable.h"



class ReadAndWrite
{
public:
    ReadAndWrite();
    QVector<QVector<QString>> checkAndCreateConfigFile(QString filePath);
    QVector<QVector<QString>> checkAndCreateThisConfigFile(QString filePath);
       QString getConfigFilePath();
       int m_num=0;
        QVector<QVector<QString>>  satinfo;  // 二维数组存储卫星信息

             void WriteNet(const QString &ip,const quint16 &port);
              void WriteData(const QString &ip,const quint16 &port,const quint8 &verify,const quint8 &order);
             QString newPath;
};

#endif // READANDWRITE_H
