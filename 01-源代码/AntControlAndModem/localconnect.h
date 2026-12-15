#ifndef LOCALCONNECT_H
#define LOCALCONNECT_H

#include <QWidget>

#include "readandwrite.h"

namespace Ui {
class LocalConnect;
}

class LocalConnect : public QWidget
{
    Q_OBJECT

public:
    explicit LocalConnect(QWidget *parent = nullptr);
    ~LocalConnect();
protected:
    // 重写移动事件，限制窗口在父窗口范围内
    void moveEvent(QMoveEvent *event) override;
private:
    Ui::LocalConnect *ui;

public slots:
    void receiveDataFromParent(const QStringList &data);
signals:
    void sendDataToParent(const QStringList &data);
};

#endif // LOCALCONNECT_H
