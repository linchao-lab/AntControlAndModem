import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ColumnLayout {
    id: modem
    property var d: shell.d
    spacing: 12
    Panel {
        Layout.fillWidth: true
        compact: true
        title: "同步状态"; icon: "net"; queryDevice: "modem"
        note: !station.running?"未连接":!station.tcp?"等待 TCP 连接":station.modemPolling?"TCP 已连接":"查询暂停 · 保留上次回传"
        RowLayout {
            spacing: 20
            Layout.fillWidth: true
            Repeater {
                model: [["网管同步","syncM"],["网管载波","carrierM"],["业务同步","syncB"],["业务载波","carrierB"],["入网同步","net"]]
                Item {
                    required property var modelData
                    Layout.fillWidth: true; implicitWidth: 86; implicitHeight: 24
                    Light { anchors.verticalCenter: parent.verticalCenter; label: parent.modelData[0]; lit: !!modem.d[parent.modelData[1]] }
                }
            }
            Txt { text: "丢包率    "+shell.fmt("loss",1," %"); color: Theme.muted }
        }
    }
    RowLayout {
        spacing: 12
        Repeater {
            model: ["M","B"]
            PanelGroup {
                required property string modelData
                id: channel
                readonly property string k: modelData
                readonly property bool mgmt: k==="M"
                Panel {
                    embedded: true
                    Layout.fillWidth: true; icon: "wave"; title: channel.mgmt?"网管通道":"业务通道"
                    compact: true
                    note: (readings.groups===3 ? "载波输出  "+shell.status("carrier"+channel.k)+"     " : "")
                          +"信噪比  "+shell.fmt("snr"+channel.k,1," dB")
                    Details {
                        id: readings
                        objectName: "channelReadings"+channel.k
                        groups: width>=418 ? 3 : 2
                        columnSpacing: groups===3 ? 14 : 20
                        rowHeight: groups===3 ? (shell.shortScreen ? 28 : 36) : 26
                        readonly property string suffix: channel.k
                        readonly property var rx: ["接收 MHz",shell.fmt("rx"+suffix,3)]
                        readonly property var tx: ["发射 MHz",shell.fmt("tx"+suffix,3)]
                        readonly property var rxWidth: ["收带宽 kHz",shell.fmt("bw"+suffix,3)]
                        readonly property var txWidth: ["发带宽 kHz",shell.fmt("span"+suffix,3)]
                        readonly property var demodulation: ["解调方式",modem.d["dem"+suffix]]
                        readonly property var modulation: ["调制方式",modem.d["mod"+suffix]]
                        readonly property var rxRate: ["接收码率",modem.d["dec"+suffix]]
                        readonly property var txRate: ["发射码率",modem.d["enc"+suffix]]
                        readonly property var level: ["发射电平",shell.fmt("level"+suffix,1)]
                        rows: groups===3 ? [rx,rxWidth,demodulation, tx,txWidth,modulation, rxRate,txRate,level]
                                         : [rx,tx, rxWidth,txWidth, demodulation,modulation, rxRate,txRate, level,["载波输出",shell.status("carrier"+suffix)]]
                    }
                }
                SectionDivider {}
                Form {
                    secondary: true
                    title: channel.mgmt?"网管接收设置":"业务收发设置"; icon: "freq"; action: channel.mgmt?"mH":"mT"
                    units: ["MHz","kHz","MHz","kHz"]
                    fields: channel.mgmt?[["接收频率","rxM"],["接收带宽","bwM"]]:
                        [["接收频率","rxB"],["接收带宽","bwB"],["发射频率","txB"],["发射带宽","spanB"]]
                }
            }
        }
    }
    PanelGroup {
        RowLayout {
            spacing: 0
            Form {
                embedded: true
                title: "发射电平"; icon: "chart"; action: "mE"; note: "同时设置两路"
                fields: [["网管电平","levelM"],["业务电平","levelB"]]
            }
            SectionDivider { vertical: true }
            Panel {
                embedded: true
                Layout.fillWidth: true; Layout.preferredWidth: 1; Layout.fillHeight: true; compact: true
                title: "网络信息"; icon: "net"; note: "SN   "+(modem.d.sn??"—")
                Details { rowHeight: 28; rows: [["管理 IP",modem.d.ipM],["业务 IP",modem.d.ipB],["管理掩码",modem.d.maskM],["业务掩码",modem.d.maskB]] }
            }
        }
        SectionDivider {}
        RowLayout {
            spacing: 0
            ModemOutputs { secondary: true; title: "载波输出"; icon: "wave"; action: "mCSW"; keys: ["carrierM","carrierB"]; labels: ["网管载波","业务载波"] }
            SectionDivider { vertical: true }
            ModemOutputs { secondary: true; title: "业务接收 · LNB"; action: "mLNB"; keys: ["lnbV","lnb10"] }
            SectionDivider { vertical: true }
            ModemOutputs { secondary: true; title: "业务发射 · BUC"; action: "mBUC"; keys: ["bucV","buc10"] }
        }
    }
    Item { visible: !shell.shortScreen; Layout.fillHeight: true }
}
