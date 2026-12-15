#include "localconnect.h"
#include "ui_localconnect.h"

LocalConnect::LocalConnect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LocalConnect)
{
    ui->setupUi(this);
}

LocalConnect::~LocalConnect()
{
    delete ui;
}
void LocalConnect::moveEvent(QMoveEvent *event)
{
    if (parentWidget()) {
        QRect parentRect = parentWidget()->geometry();
        QRect currentRect = geometry();

        // 计算限制在父窗口内的位置
        int x = qBound(parentRect.left(), currentRect.x(),
                      parentRect.right() - currentRect.width());
        int y = qBound(parentRect.top(), currentRect.y(),
                      parentRect.bottom() - currentRect.height());

        // 如果位置有调整，则移动到新位置
        if (x != currentRect.x() || y != currentRect.y()) {
            move(x, y);
            return;
        }
    }
    QWidget::moveEvent(event);
}

void LocalConnect::receiveDataFromParent(const QStringList &data)
{
    QStringList com = data.mid(0);//获取第二个到末尾的数值

ui->localPortEdit->setText(lastLocal_Port);

    if(!com.isEmpty())
    {
        ui->local_IP_Box ->clear();
        ui->local_IP_Box->addItems(com);

        for(int i=com.length()-1;i>=0;i--){
            ui->local_IP_Box->setCurrentIndex(i);
            if(lastLocal_IP==ui->local_IP_Box->currentText())break;
        }
    }
    else{
        ui->local_IP_Box->setText(lastLocal_IP);
    }


//    switch (connectState) {
//    case 0:  ui->NetOpen->setText("打开网口");
//        ui->NetOpen->setEnabled(true);    break;
//    case 1:
//        ui->NetOpen->setEnabled(false);    break;
//    case 2:  ui->NetOpen->setText("关闭网口");
//        ui->NetOpen->setEnabled(true);    break;
//    }
}
