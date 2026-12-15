#include "localconnect.h"
#include "ui_LocalConnect.h"

LocalConnect::LocalConnect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LocalConnect)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#f7f8fa;");
        // 递归美化子控件
        setGlobalWidgetStyle(this);
        ui->cancel->setStyleSheet(getBtnStyleCancel());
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

    ui->localPortEdit->setText(QString::number(localLastPort));

    if(!com.isEmpty())
    {
        ui->local_IP_Box ->clear();
        ui->local_IP_Box->addItems(com);

        for(int i=com.length()-1;i>=0;i--){
            ui->local_IP_Box->setCurrentIndex(i);
            if(localLastIP==ui->local_IP_Box->currentText())break;
        }
    }
    else{
        ui->local_IP_Box->setEditText(localLastIP);
    }



}

void LocalConnect::on_cancel_clicked()
{
   LocalConnect::close();
}

void LocalConnect::on_NetOpen_clicked()
{
    QHostAddress localAddr;
    QString localIP;
    localIP=ui->local_IP_Box->currentText();
    bool Ok1;
    int port= (ui->localPortEdit->text()).toInt(&Ok1);
    if((!Ok1)||(port<=0)||(port>65535)) {
        QMessageBox::warning( this, "警告", "端口参数输入错误！", QMessageBox::Ok );
        return;
    }
    else if(!localAddr.setAddress(localIP)) {
        QMessageBox::warning(this, "错误", "本地IP格式错误");
        return;
    }
    else
    {
        localLastIP=localIP;
        localLastPort=port;
         LocalConnect::close();
//       emit sendDataToParent();
    }

}
void LocalConnect::setGlobalWidgetStyle(QWidget *widget)
{
    if (!widget) return;
    // 基础标签样式
    if (widget->inherits("QLabel"))
    {
        widget->setStyleSheet(getLabelStyle());
    }
    // 输入框
    else if (widget->inherits("QLineEdit"))
    {
        widget->setStyleSheet(getLineEditStyle());
    }
    // 下拉框
    else if (widget->inherits("QComboBox"))
    {
        widget->setStyleSheet(getComboBoxStyle());
    }
    // 普通按钮统一基础样式（后续特殊按钮单独覆盖）
    else if (widget->inherits("QPushButton"))
    {
        QPushButton *btn = qobject_cast<QPushButton*>(widget);
        // 跳过已经手动设置特殊样式的状态灯按钮
        if(btn->objectName() == "PLState" || btn->objectName() == "TemState" || btn->objectName() == "SendState"
           || btn->objectName() == "pushButton_MS" || btn->objectName() == "pushButton_MC"
           || btn->objectName() == "pushButton_BS" || btn->objectName() == "pushButton_BC"
           || btn->objectName() == "pushButton_IS")
        {
            return;
        }
        btn->setStyleSheet(getBtnStyleNormal());
    }
    // 递归遍历子控件
    foreach (QObject* child, widget->children())
    {
        QWidget* childWidget = qobject_cast<QWidget*>(child);
        if (childWidget)
        {
            setGlobalWidgetStyle(childWidget);
        }
    }
}


// 警告按钮（橙黄）
QString LocalConnect::getBtnStyleWarn()
{
    return R"(
            QPushButton{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ffad46,stop:1 #fa8c16);
                color: #000000;
                border: none;
                border-radius: 6px;
                padding: 6px 12px;
                font-size:10pt;
            }
            QPushButton:hover{background:#ffc57a;}
            QPushButton:pressed{background:#d46b08;}
        )";
}
// 正常状态绿色
QString LocalConnect::getBtnStyleSuccess()
{
    return R"(
            QPushButton{
                background-color: #52c41a;
                color: #ffffff;
                border: none;
                border-radius: 20px;
                min-width:36px;min-height:36px;
                padding:5px 8px;
            }
            QPushButton:hover{background:#73e03b;}
        )";
}
// 故障红色
QString LocalConnect::getBtnStyleError()
{
    return R"(
            QPushButton{
                background-color: #f5222d;
                color: #ffffff;
                border: none;
                border-radius: 20px;
                min-width:36px;min-height:36px;
                padding:5px 8px;
            }
            QPushButton:hover{background:#ff4d4f;}
        )";
}
// 输入框样式
QString LocalConnect::getLineEditStyle()
{
    return R"(
            QLineEdit{
                border: 1px solid #dcdfe6;
                border-radius: 6px;
                padding: 5px 10px;
                font-size: 10pt;
                background-color: #ffffff;
                min-height: 22px;
            }
            QLineEdit:hover{
                border-color: #c0c4cc;
            }
            QLineEdit:focus{
                border: 1px solid #165DFF;
                box-shadow: 0 0 0 2px rgba(22, 93, 255, 0.15);
            }
            QLineEdit:disabled{
                background-color: #f5f7fa;
                color: #909399;
            }
        )";
}
// 下拉框样式
QString LocalConnect::getComboBoxStyle()
{
    return R"(
            QComboBox{
                border:1px solid #dcdfe6;
                border-radius:6px;
                padding:4px 10px;
                min-height:24px;
                background:#fff;
                font-size:10pt;
            }
            QComboBox:hover{border-color:#c0c4cc;}
            QComboBox:focus{
                border:1px solid #165DFF;
                box-shadow:0 0 0 2px rgba(22,93,255,0.15);
            }
            QComboBox::drop-down{
                width:24px;
                border:none;
            }
            QComboBox::down-arrow{
                width:10px;height:10px;
                image: url(:/res/arrow\_down);
            }
            QComboBox QAbstractItemView{
                border:1px solid #dcdfe6;
                border-radius:4px;
                background:#fff;
                selection-background-color:#e6f7ff;
                selection-color:#165DFF;
            }
        )";
}
//全局背景
QString LocalConnect::getGlobalBgStyle()
{
    return R"(
        QWidget{background-color: #f0f2f5;}
    )";
}
// 标签样式
QString LocalConnect::getLabelStyle()
{
    return R"(
            QLabel{
                font-size: 10pt;
                color: #333333;
                padding: 2px;
            }
            QLabel\[title="true"\]{
                font-size: 11pt;
                font-weight: bold;
                color: #165DFF;
            }
        )";
}
// 普通功能按钮样式
QString LocalConnect::getBtnStyleNormal()
{
    return R"(
            QPushButton{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #4096ff,stop:1 #1677ff);
                color: #ffffff;
                border: none;
                border-radius: 6px;
                padding: 7px 14px;
                font-size: 10pt;
                font-weight: 500;
            }
            QPushButton:hover{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #69b1ff,stop:1 #4096ff);
            }
            QPushButton:pressed{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #0958d9,stop:1 #1677ff);
            }
            QPushButton:disabled{
                background: #b3d8ff;
                color: #86a9d8;
            }
        )";
}
// 查询按钮（蓝色）
QString LocalConnect::getBtnStyleQuery()
{
    return R"(
            QPushButton{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #33b5e5,stop:1 #0099cc);
                color: white;
                border-radius: 6px;
                padding: 6px 12px;
                font-size:10pt;
            }
            QPushButton:hover{background:#66d1f0;}
            QPushButton:pressed{background:#006699;}
        )";
}
// 设置按钮（绿色）
QString LocalConnect::getBtnStyleSet()
{
    return R"(
            QPushButton{
                background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #36d35a,stop:1 #00b42a);
                color: #fff;
                border: none;
                border-radius: 6px;
                padding: 6px 12px;
                font-size: 10pt;
            }
            QPushButton:hover{background:#52e077;}
            QPushButton:pressed{background:#00871c;}
            QPushButton:disabled{background:#b7e8c3;color:#73b889;}
        )";
}

QString LocalConnect::getBtnStyleCancel()
{
    return R"(
        QPushButton{
            background-color: #e5e6eb;
            color: #4e5969;
            border:none;
            border-radius:6px;
            padding:6px 12px;
            font-size:10pt;
        }
        QPushButton:hover{background:#dcdfe6;}
        QPushButton:pressed{background:#c9cdd4;}
    )";
}
