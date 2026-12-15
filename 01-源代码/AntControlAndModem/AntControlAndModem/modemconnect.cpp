#include "modemconnect.h"
#include "ui_modemconnect.h"

ModemConnect::ModemConnect(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ModemConnect)
{
    ui->setupUi(this);
}

ModemConnect::~ModemConnect()
{
    delete ui;
}
