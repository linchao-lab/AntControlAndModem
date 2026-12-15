#include "antconnect.h"
#include "ui_antconnect.h"

AntConnect::AntConnect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AntConnect)
{
    ui->setupUi(this);

    ui->antIPline->setText(antLastIP);
    ui->antPORTline->setText(QString::number(antLastPort));
    ui->FDIPline->setText(FDLastIP);
    ui->FDPORTline->setText(QString::number(FDLastPort));
//    ui->TDIPline->setText(TDLastIP);
//    ui->TDPORTline->setText(QString::number(TDLastPort));
    connect(ui->cancel1, &QPushButton::clicked, this, &AntConnect::onCommonButtonClicked);
    connect(ui->cancel2, &QPushButton::clicked, this, &AntConnect::onCommonButtonClicked);

}

AntConnect::~AntConnect()
{
    delete ui;
}
//void AntConnect::receiveDataFromParent(const QStringList &data)
//{

//}



void AntConnect::on_antIPset_clicked()
{
    QHostAddress Addr;
    QString IP;
    IP=ui->antIPline->text();
    bool Ok1;
    int port= (ui->antPORTline->text()).toInt(&Ok1);
    if((!Ok1)||(port<=0)||(port>65535)) {
        QMessageBox::warning( this, "警告", "天线端口参数输入错误！", QMessageBox::Ok );
        return;
    }
    else if(!Addr.setAddress(IP)) {
        QMessageBox::warning(this, "错误", "天线IP格式错误");
        return;
    }
    else
    {
        antLastIP=IP;
        antLastPort=port;
//         LocalConnect::close();
//       emit sendDataToParent();
    }

}

void AntConnect::on_FDIPset_clicked()
{
    QHostAddress Addr;
    QString IP;
    IP=ui->FDIPline->text();
    bool Ok1;
    int port= (ui->FDPORTline->text()).toInt(&Ok1);
    if((!Ok1)||(port<=0)||(port>65535)) {
        QMessageBox::warning( this, "警告", "业务猫端口参数输入错误！", QMessageBox::Ok );
        return;
    }
    else if(!Addr.setAddress(IP)) {
        QMessageBox::warning(this, "错误", "业务猫IP格式错误");
        return;
    }
    else
    {
        FDLastIP=IP;
        FDLastPort=port;
//         close();
//       emit sendDataToParent();
    }
}

void AntConnect::on_TDIPset_clicked()
{
//    QHostAddress Addr;
//    QString IP;
//    IP=ui->TDIPline->text();
//    bool Ok1;
//    int port= (ui->TDPORTline->text()).toInt(&Ok1);
//    if((!Ok1)||(port<=0)||(port>65535)) {
//        QMessageBox::warning( this, "警告", "业务猫端口参数输入错误！", QMessageBox::Ok );
//        return;
//    }
//    else if(!Addr.setAddress(IP)) {
//        QMessageBox::warning(this, "错误", "业务猫IP格式错误");
//        return;
//    }
//    else
//    {
//        TDLastIP=IP;
//        TDLastPort=port;
////         close();
//    }
}
void AntConnect::onCommonButtonClicked()
{
    close();
}


