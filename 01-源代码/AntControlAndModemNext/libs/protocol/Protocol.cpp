#include "Protocol.h"
#include "plugins/antenna/LegacyChecks.h"
#include <QCryptographicHash>
#include <QRegularExpression>
#include <cmath>

namespace Protocol {
QList<QByteArray> extract(QByteArray &buffer, bool ant)
{
    QList<QByteArray> result;
    while (!buffer.isEmpty()) {
        if (ant) {
            int start = 0;
            while (start < buffer.size() && !QByteArrayView("#$\x06\x15").contains(buffer[start])) ++start;
            buffer.remove(0, start);
            if (buffer.isEmpty()) break;
            if (buffer.front() == 6 || buffer.front() == 21) {
                result.append(buffer.left(1));
                buffer.remove(0,1);
                continue;
            }
            int end = 1;
            while (end < buffer.size() && !QByteArrayView("*#$").contains(buffer[end])) ++end;
            if (end == buffer.size()) break;
            if (buffer[end] != '*') {
                buffer.remove(0,end);
                continue;
            }
            if (end+3 > buffer.size()) break;
            result.append(buffer.left(end+3));
            buffer.remove(0,end+3);
        } else {
            const auto end = buffer.indexOf('\n');
            if (end < 0) break;
            const auto line = buffer.left(end).trimmed();
            if (!line.isEmpty()) result.append(line);
            buffer.remove(0,end+1);
        }
    }
    if (buffer.size() > 16384) buffer.clear();
    return result;
}

QByteArray gain(const QString &body) { return "#gain," + body.toLatin1() + "*ff\r\n"; }

const QMap<QString,QString> &queries()
{
    static const QMap<QString,QString> names{
        {"cal","calib ant"},{"imu","calib adu"},{"ref","ref search"},{"identity","device info"},
        {"threshold","catch threshold"},{"filter","filter"},{"state","system state"},{"buc","buc state"}};
    return names;
}

QByteArray command(const QString &action, QStringList f, const QString &password, QString &error)
{
    const int check = QStringList{"cal","imu","ref","identity"}.indexOf(action);
    if (check>=0 && QCryptographicHash::hash(password.toUtf8(),QCryptographicHash::Sha256).toHex()!=legacyChecks[check]) {
        error="操作密码不正确";
        return {};
    }
    return encode(action,f,error);
}

QByteArray encode(const QString &action,QStringList f,QString &error)
{
    error = "请检查参数数量、格式与取值范围";
    static const QMap<QString,int> counts{
        {"cal",7},{"imu",3},{"ref",5},{"identity",2},{"threshold",1},{"filter",4},{"location",2},
        {"search",5},{"angle",4},{"velocity",2},{"gain",1},{"output",1},
        {"mH",2},{"mT",4},{"mTRx",4},{"mE",2},{"mEB",2},{"mCSW",2},{"mLNB",2},{"mBUC",2}};
    const bool singlePitch=action=="cal" && f.size()==6;
    if (!counts.contains(action) || (!singlePitch && f.size()!=counts[action])) return {};
    if (action=="filter" && (f[2].trimmed().isEmpty() || f[3].trimmed().isEmpty()))
        f[2]=f[3]="0";
    static const QRegularExpression number(R"(^[+-]?(?:\d+\.?\d*|\.\d+)$)");
    static const QRegularExpression identifier("^[A-Za-z0-9_.-]{1,48}$");
    QList<double> v;
    for (auto &s:f) {
        s=s.trimmed();
        if (action=="identity") {
            if (!identifier.match(s).hasMatch()) return {};
        } else {
            bool ok=false;
            double x=s.toDouble(&ok);
            if (!ok || !std::isfinite(x) || std::abs(x)>1e9 || s.size()>20 || !number.match(s).hasMatch()) return {};
            v<<x;
        }
    }
    auto index=[&](int i,int max){return v[i]>=0 && v[i]<=max && std::floor(v[i])==v[i];};
    // Match the old slots' toDouble() followed by QString::number(double).
    // Serial numbers and model identifiers must retain leading zeroes.
    if (!action.startsWith('m') && action!="identity") {
        for (int i=0;i<v.size();++i) f[i]=QString::number(v[i]);
    }
    QString body;
    if (action=="search" || action=="ref") {
        if (v[0]<=0 || std::abs(v[1])>180 || !index(2,3) || v[3]<0 || !index(4,2)) return {};
        if (action=="search") {
            const bool ku=v[0]<15000;
            body="auto search";
            f[4]=QString::number(int(v[4])+1);
            if (ku) f.insert(3,"3"); else f.insert(2,"0");
            f.append(ku?"2":"1");
        }
    }
    if (action=="velocity") {
        if (!index(0,8) || v[1]<0 || v[1]>19.9) return {};
        if (v[0]==0) f[1]="0";
        f[0]=QString::number(int(v[0]));
        body="manual control vel";
    } else if (action=="angle") {
        if (v[0]<0 || v[0]>360 || v[1]<-90 || v[1]>180 || v[2]<-50 || v[2]>360 || v[3]<0 || v[3]>360) return {};
        body="manual control ang";
    } else if (action=="location") {
        if (std::abs(v[0])>180 || v[1]<0 || v[1]>90) return {};
        body="set location";
    } else if (action=="gain") body="set buc gain";
    else if (action=="output") {
        if (!index(0,1)) return {};
        body=v[0]?"set buc on":"set buc off";
        f.clear();
    } else if (action.startsWith('m')) {
        auto verb=action.mid(1);
        if (action=="mTRx") {
            // Legacy receive buttons pass the four displayed numbers without scaling.
            for (int i=0;i<v.size();++i) {
                if (v[i]<=0) return {};
                f[i]=QString::number(v[i]);
            }
            verb="t";
        } else if (verb=="H" || verb=="T") {
            for (int i=0;i<f.size();++i) {
                const double n=v[i]*(i%2?1e3:1e6);
                if (n<=0) return {};
                f[i]=QString::number(n);
            }
            verb=verb.toLower();
        } else if (action=="mE" || action=="mEB") {
            verb="e";
            for (int i=0;i<2;++i) {
                const double tenths=v[i]*10;
                if (action=="mE" && (tenths < -400 || tenths>0)) {
                    error="网管设置要求两路电平均在 -40 至 0 之间";
                    return {};
                }
                // pwm_M casts both numbers to int. pwm_B uses QString::number(double).
                f[i]=action=="mE"?QString::number(int(tenths)):QString::number(tenths);
            }
        }
        else {
            if (!index(0,1) || !index(1,1)) return {};
            verb="v "+verb;
        }
        error.clear();
        return (verb+" "+f.join(' ')+"\r\n").toLatin1();
    } else if (queries().contains(action)) {
        body="set "+queries()[action];
        if (action=="cal") f<<(singlePitch?"0":"1");
    }
    if (body.isEmpty()) return {};
    error.clear();
    auto packet=gain(body+(f.isEmpty()?QString():","+f.join(',')));
    // These three UDP templates in the old CommonOrder end directly at *ff.
    if (action=="angle" || action=="search" || action=="ref") packet.chop(2);
    return packet;
}
}
