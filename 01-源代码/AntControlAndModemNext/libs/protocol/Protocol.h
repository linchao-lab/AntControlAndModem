#pragma once
#include <QVariantMap>
#include <QStringList>

namespace Protocol {
QList<QByteArray> extract(QByteArray &buffer, bool antenna);
QVariantMap antenna(const QByteArray &frame);
QVariantMap modem(const QByteArray &line);
QByteArray command(const QString &action, QStringList fields, const QString &password,
                   QString &error);
QByteArray encode(const QString &action, QStringList fields, QString &error);
QByteArray gain(const QString &body);
const QMap<QString,QString> &queries();
}
