#ifndef ANTCONNECT_H
#define ANTCONNECT_H

#include <QWidget>
#include <QHostInfo>
#include <QMessageBox>
#include "GlobalVariable.h"

namespace Ui {
class AntConnect;
}

class AntConnect : public QWidget
{
    Q_OBJECT

public:
    explicit AntConnect(QWidget *parent = nullptr);
    ~AntConnect();

private:
    Ui::AntConnect *ui;

public slots:
  //  void receiveDataFromParent(const QStringList &data);
signals:
    void sendDataToParent(const QStringList &data);
private slots:

    void on_antIPset_clicked();
    void on_FDIPset_clicked();
    void on_TDIPset_clicked();
    void onCommonButtonClicked();
};

#endif // ANTCONNECT_H
