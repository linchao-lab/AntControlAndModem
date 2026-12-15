#ifndef LOCALCONNECT_H
#define LOCALCONNECT_H

#include <QWidget>
#include <QHostInfo>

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

    void setGlobalWidgetStyle(QWidget *widget);
        // 按钮分类样式：普通/查询/设置/告警/开关状态按钮
        QString getBtnStyleNormal();
        QString getBtnStyleQuery();
        QString getBtnStyleSet();
        QString getBtnStyleWarn();
        QString getBtnStyleSuccess();
        QString getBtnStyleError();
        // 输入框、下拉框、标签统一样式
        QString getLineEditStyle();
        QString getComboBoxStyle();
        QString getLabelStyle();
        QString getGlobalBgStyle();
        QString getBtnStyleCancel();
protected:
    // 重写移动事件，限制窗口在父窗口范围内
    void moveEvent(QMoveEvent *event) override;
private:
    Ui::LocalConnect *ui;

public slots:
    void receiveDataFromParent(const QStringList &data);
signals:
    void sendDataToParent(const QStringList &data);
private slots:
    void on_cancel_clicked();
    void on_NetOpen_clicked();
};

#endif // LOCALCONNECT_H
