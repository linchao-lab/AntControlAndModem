#include "libs/protocol/Protocol.h"
#include <cmath>

QVariantMap Protocol::antenna(const QByteArray &frame)
{
    if (!frame.startsWith('#') && !frame.startsWith('$')) return {};
    const auto end=frame.indexOf('*');
    if (end<0 || end+3!=frame.size()) return {};
    auto check=frame.right(2).toLower();
    if (check!="ff") {
        quint8 sum=0;
        for (char byte:frame.left(end)) sum+=quint8(byte);
        if (check!=QByteArray::number(sum,16).rightJustified(2,'0')) return {};
    }
    auto f=QString::fromLatin1(frame.left(end)).split(',');
    for (auto &s:f) s=s.trimmed();
    if (f.size()<3 || (f[0].toLower()!="#gain" && f[0].toLower()!="$cmd")) return {};
    auto type=f[1].toLower();
    if (type.startsWith("get ")) type.remove(0,4);
    if (type=="sys state") type="system state";
    const auto group=queries().key(type);
    static const QMap<QString,QString> mapping{
        {"state","preAz preEl preRoll prePol az el roll pol state head pitch bank lon lat alt gps beacon agc offset band sat ku ka fault"},
        {"buc","pll thermal muted power temp gain"},
        {"cal","cal0 cal1 cal2 cal3 cal4 cal5 cal6"},{"imu","imu0 imu1 imu2"},
        {"ref","ref0 ref1 ref2 ref3 ref4"},{"identity","identity0 identity1"},
        {"filter","filter0 filter1 filter2 filter3"},{"threshold","threshold0"}};
    if (!mapping.contains(group)) return {};
    auto keys=mapping[group].split(' ');
    // The V1.00 package has one pitch offset, the later source has two.
    if (group=="cal") {
        if (f.last().isEmpty()) f.removeLast();
        if (f.size()==8) keys.removeAt(2);
        else if (f.size()!=9) return {};
    }
    if (group=="filter" && f.size()==4) keys=keys.mid(0,2);
    if (f.size()<keys.size()+2) return {};
    QVariantMap out;
    if (group=="cal") {
        out["calCount"]=int(keys.size());
        if (keys.size()==6) out["cal2"]=QString();
    }
    if (group=="filter" && keys.size()==2) out["filter2"]=out["filter3"]=0;
    for (int i=0;i<keys.size();++i) {
        auto s=f[i+2];
        if (group=="identity") out[keys[i]]=s;
        else {
            bool ok;
            double n=s.toDouble(&ok);
            if (!ok || !std::isfinite(n)) return {};
            out[keys[i]]=n;
        }
    }
    if (group=="state" && f.size()>34) {
        out["symbol"]=f[33];
        out["mode"]=f[34];
    }
    if (group=="ref" && f.size()>=9) {
        out["ref2"]=f[8]=="1"?f[5]:f[4];
        out["ref3"]=f[6];
        out["ref4"]=f[7].toInt()-1;
    }
    return out;
}
