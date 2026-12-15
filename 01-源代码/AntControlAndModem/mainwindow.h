#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QMessageBox>
#include <QLabel>
#include <QHostInfo>
#include "localconnect.h"
#include "antconnect.h"
#include "modemconnect.h"
#include "readandwrite.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
      QStatusBar *stBar ;//状态栏消息
      LocalConnect *localConnect;  // 仅用于跟踪当前打开的窗口
      AntConnect *antConnect;  //
      ModemConnect *modemConnect;
      QStringList   getnet();
     void scaleFontsForAllWidgets(QWidget* widget,  qreal scaleFactor);
     void receiveDataFromLocalConnect(const QStringList &data);
     void  receiveDataFromAntNet(const QStringList &data);

     void onLocalConnectDestroyed();
    void  onAntConnectDestroyed();
      void  onModemConnectDestroyed();

private slots:
    void onOpenLocalNetWindow();  // 修改为private slot
     void onOpenAntNetWindow();
        void onOpenAntNetWindow();
signals:
    // 向子窗口发送数据的信号
  void sendDataToLocalConnect(const QStringList &data);
};
#endif // MAINWINDOW_H
