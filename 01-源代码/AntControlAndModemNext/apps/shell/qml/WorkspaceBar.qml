import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Rectangle {
    id: bar
    required property ApplicationWindow host
    signal toggleNavigation()
    readonly property real feedbackLeft: controls.x+modeBadge.x+modeBadge.width+12
    readonly property real feedbackRight: controls.x+space.x+space.width-2
    implicitHeight: 44
    color: Theme.panel
    ShellChromeOverlay { edgeMode: "hairline"; showSweep: false }

    AbstractButton {
        id: menuButton
        objectName: "toggleNavigation"
        width: bar.host.menuWidth; height: parent.height
        hoverEnabled: true
        text: bar.host.narrow ? "展开菜单栏" : "收起菜单栏"
        Accessible.name: text
        ToolTip.text: text
        ToolTip.visible: hovered && !down
        ToolTip.delay: 450
        onClicked: bar.toggleNavigation()
        background: Rectangle {
            color: "transparent"
            border.color: menuButton.visualFocus ? Theme.accent : "transparent"
        }
        contentItem: Item {
            RowLayout {
                anchors.centerIn: parent
                spacing: 7
                GcsIcon {
                    Layout.preferredWidth: 17; Layout.preferredHeight: 17; name: "list"
                    color: menuButton.hovered ? Theme.accentHi : Theme.value
                }
                Txt {
                    objectName: "navigationTitle"
                    visible: !bar.host.narrow
                    text: "菜单栏"; size: Theme.fsBody; strong: true
                    color: menuButton.hovered ? Theme.accentHi : Theme.value
                    Rectangle {
                        anchors.top: parent.bottom; anchors.topMargin: 2
                        width: parent.width; height: menuButton.hovered ? 2 : 1
                        color: parent.color; opacity: menuButton.hovered ? 1 : .38
                    }
                }
            }
        }
        HoverHandler { cursorShape: Qt.PointingHandCursor }
    }
    Rectangle {
        anchors.left: menuButton.right
        width: 3; height: parent.height-1
        color: Theme.value
    }
    RowLayout {
        id: controls
        anchors.left: menuButton.right; anchors.right: parent.right
        anchors.leftMargin: bar.host.gap; anchors.rightMargin: bar.host.gap
        anchors.verticalCenter: parent.verticalCenter
        spacing: 10
        GcsIcon { Layout.preferredWidth: 16; Layout.preferredHeight: 16; name: bar.host.symbols[bar.host.page]; color: bar.host.blue }
        Txt {
            objectName: "workspaceTitle"
            text: bar.host.pages[bar.host.page]; size: Theme.fsBody; strong: true
        }
        Rectangle {
            id: modeBadge
            Layout.leftMargin: 3
            implicitWidth: 72; implicitHeight: 23; radius: 5
            color: Qt.alpha(mode.color,.12)
            Txt {
                id: mode
                objectName: "workspaceMode"
                anchors.centerIn: parent
                text: !station.running ? "未连接" : station.writable ? "允许控制" : "仅监控"
                color: !station.running ? Theme.muted : station.writable ? Theme.warn : Theme.value
                size: Theme.fsCaption
            }
        }
        Item { id: space; Layout.fillWidth: true }
        GcsButton {
            visible: station.writable
            Layout.preferredHeight: Theme.actionH
            text: "全部停止"; iconName: "stop"; danger: true
            onClicked: station.apply("velocity",["0","0"],"")
        }
        GcsButton {
            visible: bar.host.page!==5
            Layout.preferredHeight: Theme.actionH
            primary: !station.running
            iconName: primary ? "plug" : "unplug"
            text: primary ? "连接设备" : "断开连接"
            onClicked: { if (primary) bar.host.page=5; else station.stop() }
        }
    }
}
