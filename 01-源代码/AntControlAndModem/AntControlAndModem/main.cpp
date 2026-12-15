#include "mainwindow.h"

#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
        // 全局弹窗美化
        a.setStyle(QStyleFactory::create("Fusion"));
        QString msgBoxStyle = R"(
            QMessageBox{background:#f0f2f5;}
            QMessageBox QLabel{color:#333;font-size:10pt;}
            QMessageBox QPushButton{
                border-radius:6px;padding:5px 12px;
                background:#1677ff;color:#fff;
                min-width:70px;
            }
            QMessageBox QPushButton:hover{background:#4096ff;}
        )";
        a.setStyleSheet(msgBoxStyle);
        MainWindow w;
        w.show();
        return a.exec();
}
