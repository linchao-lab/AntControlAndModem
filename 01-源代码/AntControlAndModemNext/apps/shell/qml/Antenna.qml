import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ColumnLayout {
    id: ant
    readonly property var d: shell.d
    spacing: 12
    RowLayout {
        spacing: 12
        Form {
            title: "自动寻星"; icon: "satellite"; action: "search"; usePreset: true
            presets: station.satellites; submitText: "开始寻星"
            // Visual order pairs preset and polarization, frequency and rate, longitude and direction.
            fieldSlots: [2,4,1,3,6,5]
            units: ["MHz","°"]
            fields: [["信标频率",""],["卫星经度",""],["极化方式","",["水平","垂直","左旋","右旋"]],
                     ["符号率",""],["跟踪模式","",["信标","检波","DVB"]],["经度方向","",["东经","西经"]]]
        }
        Panel {
            Layout.preferredWidth: 1; Layout.fillHeight: true; compact: true
            id: telemetryPanel
            readonly property string trackingMode: ["—","信标","检波","DVB"][ant.d.mode]??"—"
            title: "天线遥测"; icon: "antenna"; queryDevice: "ant"; Layout.fillWidth: true
            note: (station.running && !station.antPolling ? "查询暂停   " : "")
                  + (telemetry.groups===3 ? "跟踪模式  "+trackingMode+"    " : "")+"状态  "+shell.stateText
            Details {
                id: telemetry
                objectName: "antennaTelemetry"
                groups: width>=408 ? 3 : 2
                columnSpacing: groups===3 ? 14 : 20
                rowHeight: groups===3 ? 29 : 26
                readonly property var measurements: [
                    ["当前方位",shell.fmt("az",2,"°")],["预置方位",shell.fmt("preAz",2,"°")],["卫星经度",shell.fmt("sat",2,"°")],
                    ["当前俯仰",shell.fmt("el",2,"°")],["预置俯仰",shell.fmt("preEl",2,"°")],["俯仰偏移",shell.fmt("offset",2,"°")],
                    ["横滚 / 发射",shell.fmt("roll",2,"°")],["预置发射",shell.fmt("preRoll",2,"°")],["频段",["—","Ka","Ku"][ant.d.band]??"—"],
                    ["接收极化",shell.fmt("pol",2,"°")],["预置接收",shell.fmt("prePol",2,"°")],["极化方式",["水平","垂直","左旋","右旋"][ant.d.band===2?ant.d.ku:ant.d.ka]??"—"],
                    ["信标 MHz",shell.fmt("beacon",3)],["AGC 电平",shell.fmt("agc",3," V")],["符号率",ant.d.symbol],
                    ["跟踪模式",telemetryPanel.trackingMode]]
                // Keep each measured angle next to its preset in either layout.
                rows: groups===3 ? measurements.slice(0,15) :
                      [0,1,3,4,6,7,9,10,5,15,12,13,2,8,11,14].map(i=>measurements[i])
            }
        }
    }
    PanelGroup {
        RowLayout {
            spacing: 0
            ColumnLayout {
                Layout.fillWidth: true; Layout.preferredWidth: 1; spacing: 0
                Form {
                    embedded: true
                    title: "位置控制"; icon: "target"; action: "angle"; submitText: "转到指定角度"
                    units: ["°","°","°","°"]
                    fields: [["方位角","az"],["俯仰角","el"],["横滚/发射角","roll"],["接收极化角","pol"]]
                }
                SectionDivider {}
                Form {
                    secondary: true
                    title: "速度控制"; icon: "compass"; action: "velocity"; submitText: "开始转动"
                    units: ["","°/s"]
                    fields: [["转动轴向","",["全部停止","方位正转","方位反转","俯仰正转","俯仰反转","横滚正转","横滚反转","极化正转","极化反转"],0],["速度","",[],0]]
                }
            }
            SectionDivider { vertical: true }
            Panel {
                embedded: true
                Layout.preferredWidth: 1; Layout.fillHeight: true; compact: true
                title: "手动点动"; icon: "compass"; note: "按住转动，松开停止"; Layout.fillWidth: true
                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    Layout.topMargin: 10
                    spacing: 10
                    Txt { text: "速度"; color: Theme.muted; size: Theme.fsLabel }
                    GcsTextField { id: speed; text: "0"; unit: "°/s"; Layout.preferredWidth: 114; validator: DoubleValidator { bottom: 0; locale: "C" } }
                    Txt { text: "0 – 19.9 °/s"; size: Theme.fsCaption; color: Theme.muted }
                }
                GridLayout {
                    columns: 2; columnSpacing: 16; rowSpacing: 12
                    Layout.alignment: Qt.AlignHCenter
                    Layout.topMargin: 6
                    Layout.bottomMargin: 12
                    Repeater {
                        model: ["方位  +","方位  −","俯仰  +","俯仰  −","横滚  +","横滚  −","极化  +","极化  −"]
                        GcsButton {
                            required property string modelData
                            required property int index
                            property bool moving: false
                            Layout.preferredWidth: 112; Layout.preferredHeight: Theme.actionH
                            text: modelData; iconName: ""
                            enabled: station.writable && shell.onlineA
                            function halt() {
                                if (moving) { moving=false; station.apply("velocity",["0","0"],"") }
                            }
                            onPressed: moving=station.apply("velocity",[String(index+1),speed.text],"")
                            onEnabledChanged: if(!enabled) halt()
                            onVisibleChanged: if(!visible) halt()
                            onReleased: halt()
                            onCanceled: halt()
                            Component.onDestruction: halt()
                        }
                    }
                }
            }
        }
    }
    PanelGroup {
        RowLayout {
            spacing: 0
            Panel {
                embedded: true
                Layout.preferredWidth: 1; Layout.fillHeight: true; compact: true
                title: "惯导信息"; icon: "loc"; note: shell.gpsText; Layout.fillWidth: true
                Details { rowHeight: 30; rows: [
                    ["载体航向",shell.fmt("head",2,"°")],["本地经度",shell.fmt("lon",6,"°")],
                    ["载体俯仰",shell.fmt("pitch",2,"°")],["本地纬度",shell.fmt("lat",6,"°")],
                    ["载体横滚",shell.fmt("bank",2,"°")],["本地高度",shell.fmt("alt",1," m")]] }
            }
            SectionDivider { vertical: true }
            Panel {
                embedded: true
                Layout.preferredWidth: 1; Layout.fillHeight: true; compact: true
                title: "功放控制"; icon: "power"; Layout.fillWidth: true
                Details {
                    groups: width>=418 ? 3 : 2
                    rowHeight: 28
                    columnSpacing: groups===3 ? 14 : 20
                    rows: [["锁相环",ant.d.pll===undefined?"—":ant.d.pll?"异常":"正常",ant.d.pll?Theme.danger:Theme.text],["温度",shell.fmt("temp",1," °C"),ant.d.thermal?Theme.danger:Theme.text],
                    ["温度状态",ant.d.thermal===undefined?"—":ant.d.thermal?"异常":"正常",ant.d.thermal?Theme.danger:Theme.text],["输出功率",shell.fmt("power",1," dB")],
                    ["发射",ant.d.muted===undefined?"—":ant.d.muted?"关闭":"开启"],["增益",shell.fmt("gain",1," dB")]] }
                RowLayout {
                    GcsTextField { id: gain; placeholderText: "增益"; unit: "dB"; Layout.fillWidth: true; Layout.minimumWidth: 70 }
                    GcsButton { text: "设置增益"; enabled: station.writable; onClicked: shell.write("gain",[gain.text],"设置增益",gain.text+" dB") }
                    GcsButton { text: ant.d.muted?"开启发射":"关闭发射"; enabled: station.writable && ant.d.muted!==undefined
                        onClicked: shell.write("output",[ant.d.muted?"1":"0"],"功放",text) }
                }
            }
        }
    }
    Item { visible: !shell.shortScreen; Layout.fillHeight: true }
}
