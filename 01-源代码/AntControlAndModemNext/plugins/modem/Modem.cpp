#include "libs/protocol/Protocol.h"
#include <cmath>

QVariantMap Protocol::modem(const QByteArray &line)
{
    auto f=QString::fromLatin1(line).simplified().split(' ');
    auto type=f.takeFirst();
    if (type=="V" && !f.isEmpty()) type=f.takeFirst();
    static const QMap<QString,QString> mapping{
        {"C","snrM snrB"},{"E","levelM levelB"},{"H","rxM bwM txM spanM"},{"T","rxB bwB txB spanB"},
        {"Y","syncM carrierM syncB carrierB net"},{"I","sn ipM maskM ipB maskB"},
        {"DR","loss"},{"MOD","modM encM modB encB"},{"DEMOD","demM decM demB decB"},
        {"QBUC","bucV buc10"},{"QLNB","lnbV lnb10"}};
    if (!mapping.contains(type)) return {};
    const auto keys=mapping[type].split(' ');
    if (f.size()<keys.size()) return {};
    QVariantMap out;
    for (int i=0;i<keys.size();++i) {
        if (type=="I" || type=="MOD" || type=="DEMOD") out[keys[i]]=f[i];
        else {
            bool ok;
            double n=f[i].toDouble(&ok);
            if (!ok || !std::isfinite(n)) return {};
            if (type=="E") n/=10;
            if (type=="H" || type=="T") n/=i%2?1e3:1e6;
            out[keys[i]]=n;
        }
    }
    return out;
}
