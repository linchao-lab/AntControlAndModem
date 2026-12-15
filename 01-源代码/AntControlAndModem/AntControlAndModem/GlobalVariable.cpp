#include "GlobalVariable.h"

qreal dpiRatio=1.0;//全局变量
QString localLastIP="192.168.1.1";
quint16 localLastPort=6003; //
QString antLastIP="192.168.1.3";
quint16 antLastPort=6003; //
QString FDLastIP="192.168.1.4";
quint16 FDLastPort=6004;
QString TDLastIP="192.168.1.5";
quint16 TDLastPort=6005;


bool antConnectState=false;

bool modem_CW_M=false;
bool modem_CW_B=false;
bool modem_BUC_10=false;
bool modem_BUC_Vo=false;
bool modem_LNB_10=false;
bool modem_LNB_Vo=false;
quint8 tabnum=0;
