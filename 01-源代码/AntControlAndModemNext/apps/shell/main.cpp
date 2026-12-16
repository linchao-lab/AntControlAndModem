#include "libs/ui/Station.h"
#include <QGuiApplication>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QIcon>
#include <QScreen>
#include <QDir>

int main(int argc,char **argv)
{
    QGuiApplication app(argc,argv);
    app.setOrganizationName(QString());
    app.setApplicationName("Gainsat Station Control");
    app.setApplicationVersion(STATION_VERSION);
    app.setWindowIcon(QIcon(":/qml/assets/app-icon.png"));
    QQuickStyle::setStyle("Basic");
    QQuickWindow::setDefaultAlphaBuffer(true);
    Station station;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("station",&station);
    engine.load(QUrl("qrc:/qml/Main.qml"));
    if (engine.rootObjects().isEmpty()) return 1;
    auto window=qobject_cast<QQuickWindow*>(engine.rootObjects().first());
    if (window && window->screen() && window->visibility()==QWindow::Windowed) {
        const QRect area=window->screen()->availableGeometry();
        window->setPosition(area.x()+qMax(0,(area.width()-window->width())/2),
                            area.y()+qMax(0,(area.height()-window->height())/2));
    }
    auto args=app.arguments();
    if (window && args.contains("--preview")) {
        const QString path=args.value(args.indexOf("--preview")+1);
        if (path.isEmpty() || !QDir().mkpath(path)) return 2;
        window->resize(args.value(3,"1440").toInt(),args.value(4,"900").toInt());
        QTimer capture;
        int page=0;
        QObject::connect(&capture,&QTimer::timeout,&app,[&]{
            if (!window->grabWindow().save(path+"/"+QString::number(page)+".png")) app.exit(3);
            else if (++page==6) app.quit();
            else window->setProperty("page",page);
        });
        capture.start(550);
        return app.exec();
    }
    return app.exec();
}
