#ifndef GLOBALVARIABLE_H
#define GLOBALVARIABLE_H


#include <QtGlobal>
#include <QString>


extern qreal dpiRatio;//全局变量
extern  QString localLastIP;
extern quint16 localLastPort;
extern  QString antLastIP;
extern quint16 antLastPort;
extern  QString FDLastIP;
extern quint16 FDLastPort;
extern  QString TDLastIP;
extern quint16 TDLastPort;


extern bool antConnectState;
extern bool modem_CW_M;
extern bool modem_CW_B;
extern bool modem_BUC_10;
extern bool modem_BUC_Vo;
extern bool modem_LNB_10;
extern bool modem_LNB_Vo;
extern quint8 tabnum;


#endif // GLOBALVARIABLE_H
