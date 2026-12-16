#pragma once
#include <QTcpServer>
#include <QUdpSocket>
#include <QRandomGenerator>

// The station listens on the same number for TCP and UDP. Windows can
// reserve different ranges for the two protocols. Probe both after peers bind.
inline quint16 loopbackPort()
{
    for (int attempt=0;attempt<32;++attempt) {
        QUdpSocket udp;
        // Consecutive automatic UDP ports may all be in one TCP exclusion range.
        const auto port=quint16(QRandomGenerator::global()->bounded(49152,65536));
        if (!udp.bind(QHostAddress::LocalHost,port)) continue;
        QTcpServer tcp;
        if (tcp.listen(QHostAddress::LocalHost,udp.localPort())) return udp.localPort();
    }
    return 0;
}
