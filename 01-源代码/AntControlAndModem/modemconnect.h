#ifndef MODEMCONNECT_H
#define MODEMCONNECT_H

#include <QWidget>

namespace Ui {
class ModemConnect;
}

class ModemConnect : public QWidget
{
    Q_OBJECT

public:
    explicit ModemConnect(QWidget *parent = nullptr);
    ~ModemConnect();

private:
    Ui::ModemConnect *ui;
};

#endif // MODEMCONNECT_H
