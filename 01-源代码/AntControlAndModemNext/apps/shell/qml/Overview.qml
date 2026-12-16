import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ColumnLayout {
    id: dashboard
    readonly property bool tight: shell.height<660
    spacing: tight?8:shell.shortScreen?12:16
    readonly property var d: shell.d
    readonly property bool small: width<1070
    PanelSurface {
        Layout.fillWidth: true; Layout.preferredHeight: dashboard.tight?68:shell.shortScreen?78:96
        RowLayout {
            anchors.fill: parent; anchors.margins: 12; spacing: 0
            Repeater {
                model: [
                    ["天线状态",shell.stateText,"","satellite",d.state===3?shell.teal:Theme.warn],
                    ["AGC 电平",shell.fmt("agc",2),"V","chart",Theme.text],
                    ["网管信噪比",shell.fmt("snrM",1),"dB","wave",shell.blue],
                    ["业务信噪比",shell.fmt("snrB",1),"dB","wave",Theme.businessSeries],
                    ["入网同步",d.net===undefined?"—":d.net?"已同步":"未同步","","net",d.net?shell.teal:Theme.warn]]
                delegate: Item {
                    required property var modelData
                    required property int index
                    Layout.preferredWidth: 1; Layout.fillWidth: true; Layout.fillHeight: true
                    Rectangle { visible: index>0; height: 48; width: 1; anchors.verticalCenter: parent.verticalCenter; color: Theme.border }
                    Column {
                        x: dashboard.small?15:26; anchors.verticalCenter: parent.verticalCenter; spacing: 5
                        RowLayout {
                            spacing: 8
                            GcsIcon { name: modelData[3]; color: Theme.muted; width: 16; height: 16 }
                            Txt { text: modelData[0]; size: 13; color: Theme.muted }
                        }
                        RowLayout {
                            spacing: 8
                            Txt {
                                text: modelData[1]; mono: modelData[2]!==""
                                size: mono ? (dashboard.small ? Theme.fsDataSm : Theme.fsData)
                                           : (dashboard.small ? Theme.fsDataTextSm : Theme.fsDataText)
                                strong: true; color: text==="—"?Theme.muted:modelData[4]
                            }
                            Txt { text: modelData[2]; color: Theme.muted; size: 13; visible: text!==""; Layout.alignment: Qt.AlignBottom; Layout.bottomMargin: 4 }
                        }
                    }
                }
            }
        }
    }
    RowLayout {
        spacing: 16
        Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredHeight: dashboard.tight?244:shell.shortScreen?250:350
        Panel {
            Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredWidth: 49
            title: "天线指向"; icon: "compass"; note: "方位 / 俯仰"
            RowLayout {
                Layout.fillHeight: true; Layout.fillWidth: true; spacing: dashboard.small?6:16
                Scope { Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredWidth: 3 }
                ColumnLayout {
                    Layout.fillWidth: true; Layout.preferredWidth: 2; Layout.minimumWidth: 138; spacing: dashboard.tight?4:shell.shortScreen?7:12
                    Repeater {
                        model: [["当前方位","az","preAz"],["当前俯仰","el","preEl"]]
                        delegate: Column {
                            required property var modelData
                            spacing: dashboard.tight?1:4
                            Txt { text: modelData[0]; color: Theme.muted; size: 13 }
                            Txt { text: shell.fmt(modelData[1],2,"°"); size: dashboard.small||shell.shortScreen?Theme.fsDataSm:Theme.fsData; mono: true; strong: true }
                            Txt { text: "预置   "+shell.fmt(modelData[2],2,"°"); color: Theme.muted; size: 12 }
                        }
                    }
                    GcsButton { text: "天线控制"; iconName: "target"; compact: true; onClicked: shell.page=1 }
                }
            }
        }
        Panel {
            Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredWidth: 51
            title: "信噪比趋势"; icon: "wave"; note: !station.running ? "未连接设备" : d.snrM===undefined && d.snrB===undefined ? "等待数据" : "单位  dB"
            RowLayout {
                spacing: 18
                Light { label: "网管通道"; lit: true; ink: shell.blue }
                Light { label: "业务通道"; lit: true; ink: Theme.businessSeries }
                Item { Layout.fillWidth: true }
                GcsComboBox { id: windowSize; model: ["最近 1 分钟","最近 5 分钟"]; Layout.preferredWidth: 128 }
            }
            Trend { Layout.fillWidth: true; Layout.fillHeight: true; duration: windowSize.currentIndex?300:60 }
        }
    }
    RowLayout {
        spacing: 16; Layout.fillWidth: true; Layout.fillHeight: true; Layout.preferredHeight: dashboard.tight?154:shell.shortScreen?168:212
        Panel {
            title: "惯导信息"; icon: "loc"; note: shell.gpsText
            Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredWidth: 49
            Details { rows: [
                ["载体航向",shell.fmt("head",2,"°")],["本地经度",shell.fmt("lon",4,"°")],
                ["载体俯仰",shell.fmt("pitch",2,"°")],["本地纬度",shell.fmt("lat",4,"°")],
                ["载体横滚",shell.fmt("bank",2,"°")],["本地高度",shell.fmt("alt",1," m")]] }
        }
        Panel {
            title: "射频与功放"; icon: "freq"; note: ["—","Ka 波段","Ku 波段"][d.band]??"—"
            Layout.fillHeight: true; Layout.fillWidth: true; Layout.preferredWidth: 51
            Details { rows: [
                ["信标频率",shell.fmt("beacon",1," MHz")],["功放温度",shell.fmt("temp",1," °C")],
                ["卫星经度",shell.fmt("sat",2,"°")],["输出功率",shell.fmt("power",1," dB")],
                ["发射状态",d.muted===undefined?"—":d.muted?"关闭":"开启",d.muted===0?shell.teal:Theme.muted],
                ["天线故障",d.fault===undefined?"—":d.fault?"故障":"正常",d.fault===undefined?Theme.muted:d.fault===0?shell.teal:Theme.warn]] }
        }
    }
}
