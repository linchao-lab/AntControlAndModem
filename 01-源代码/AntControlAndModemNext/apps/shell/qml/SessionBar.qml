import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Rectangle {
    id: footer
    implicitHeight: 30
    color: Theme.panel
    radius: shell.cornerRadius
    Rectangle { width: parent.width; height: footer.radius; color: parent.color }
    function showBytes(n) {
        if (n<1024) return n+" B"
        if (n<1048576) return (n/1024).toFixed(1)+" KiB"
        return (n/1048576).toFixed(2)+" MiB"
    }
    ShellChromeOverlay { edge: "top"; edgeMode: "hairline"; showSweep: false }
    RowLayout {
        anchors.fill: parent; anchors.leftMargin: 19; anchors.rightMargin: 17
        spacing: footer.width<1100 ? 10 : 16
        StatusPulseDot {
            active: shell.onlineA && shell.onlineM
            connecting: station.running && !active
        }
        Txt {
            Layout.leftMargin: -8; size: 12; color: Theme.muted
            text: !station.running ? "未连接设备" :
                  (shell.onlineA ? "天线在线" : "天线等待数据")+"  /  "+(shell.onlineM ? "Modem 在线" : "Modem 等待数据")
        }
        Rectangle { width: 1; height: 14; color: Theme.border }
        Txt { size: Theme.fsCaption; text: "运行时长"; color: Theme.muted }
        Txt { Layout.leftMargin: -5; mono: true; size: Theme.fsLabel; text: station.elapsedText }
        Txt { visible: station.running || station.received>0 || station.sent>0; mono: true; size: 13; text: "RX  "+footer.showBytes(station.received); color: shell.teal }
        Txt { visible: station.running || station.received>0 || station.sent>0; mono: true; size: 13; text: "TX  "+footer.showBytes(station.sent); color: shell.blue }
        Txt { visible: station.running && footer.width>1100; size: 12; text: station.tcp ? "TCP 已连接" : station.running ? "TCP 监听中" : "TCP 已关闭"; color: Theme.muted }
        Item { Layout.fillWidth: true }
        RowLayout {
            spacing: 10
            Txt { objectName: "companyName"; text: "北京增益星通科技有限公司"; size: Theme.fsCaption; color: Theme.muted }
            Txt { objectName: "stationVersion"; text: "版本 "+Qt.application.version; size: Theme.fsCaption; color: Theme.muted }
            AbstractButton {
                id: site
                objectName: "companySite"
                text: "官网"; hoverEnabled: true
                implicitWidth: 32; implicitHeight: 24
                Accessible.role: Accessible.Link
                Accessible.name: "北京增益星通科技有限公司官网"
                contentItem: Txt {
                    text: site.text; size: Theme.fsCaption; font.underline: true
                    horizontalAlignment: Text.AlignHCenter
                    color: site.hovered || site.visualFocus ? Theme.text : Theme.value
                }
                HoverHandler { cursorShape: Qt.PointingHandCursor }
                onClicked: Qt.openUrlExternally("https://www.gainsat.cn/")
            }
        }
    }
}
