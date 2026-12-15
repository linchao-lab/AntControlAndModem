#ifndef ANTCONNECT_H
#define ANTCONNECT_H

#include <QWidget>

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
};

#endif // ANTCONNECT_H
