#include "antconnect.h"
#include "ui_antconnect.h"

AntConnect::AntConnect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AntConnect)
{
    ui->setupUi(this);
}

AntConnect::~AntConnect()
{
    delete ui;
}
