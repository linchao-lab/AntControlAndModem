import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ColumnLayout {
    spacing: 16
    Panel {
        title: "设备连接"; icon: "net"; Layout.fillWidth: true
        note: station.running?"UDP 已打开":"未连接"
        GridLayout {
            id: network
            Layout.fillWidth: true
            enabled: !station.running
            opacity: enabled?1:.65
            readonly property int labelWidth: 86
            columns: 3; columnSpacing: 20; rowSpacing: 12
            Repeater {
                id: settings
                model: [["本地 IPv4","local"],["天线 IPv4","antenna"],["Modem IPv4","modem"],["本地端口","port","UDP / TCP"],["天线端口","remote","UDP"],["Modem 端口","modemPort","UDP"]]
                RowLayout {
                    id: endpoint
                    required property var modelData
                    spacing: 8
                    readonly property bool local: modelData[1]==="local"
                    readonly property string current: String(station.config[modelData[1]]??"")
                    readonly property string value: local?interfaces.editText:input.text
                    onCurrentChanged: { if (local) interfaces.editText=current; else input.text=current }
                    Layout.fillWidth: true; Layout.preferredWidth: 1
                    Txt { text: endpoint.modelData[0]; size: Theme.fsLabel; color: Theme.muted; Layout.preferredWidth: network.labelWidth }
                    GcsTextField {
                        id: input
                        objectName: "network-"+endpoint.modelData[1]
                        Accessible.name: endpoint.modelData[0]
                        visible: !endpoint.local; text: endpoint.current; Layout.fillWidth: true
                        rightPadding: protocol.visible ? protocol.implicitWidth+18 : 10
                        Txt {
                            id: protocol
                            text: endpoint.modelData[2]??""; visible: text!==""
                            anchors.right: parent.right; anchors.rightMargin: 10; anchors.verticalCenter: parent.verticalCenter
                            size: Theme.fsCaption; color: Theme.muted
                        }
                    }
                    GcsComboBox {
                        id: interfaces; visible: endpoint.local; editable: true
                        objectName: endpoint.local?"localAdapter":""
                        Accessible.name: endpoint.modelData[0]
                        Layout.fillWidth: true
                        model: endpoint.local?station.localAddresses():[]
                        Component.onCompleted: editText=endpoint.current
                        onActivated: i=> editText=model[i]
                    }
                }
            }
            function save(showNotice) {
                let cfg={}
                for (let i=0;i<settings.count;i++) {
                    let entry=settings.itemAt(i)
                    cfg[entry.modelData[1]]=entry.value.trim()
                }
                return station.saveConfig(cfg,showNotice)
            }
        }
        Rectangle { Layout.fillWidth: true; height: 1; color: Theme.border; Layout.topMargin: 8; Layout.bottomMargin: 6 }
        RowLayout {
            spacing: 18
            Light { label: "天线 UDP"; lit: shell.onlineA }
            Light { label: "Modem 遥测"; lit: shell.onlineM }
            Light { label: "Modem TCP"; lit: station.tcp }
            Item { Layout.fillWidth: true }
            GcsCheckBox {
                id: allowControl; objectName: "allowControl"
                visible: network.enabled
                text: "允许控制"
                ToolTip.visible: hovered
                ToolTip.text: "未勾选时仅查询设备状态。勾选后可操作设备并写入参数。"
            }
            GcsButton { visible: network.enabled; text: "保存配置"; onClicked: network.save(true) }
            GcsButton {
                text: network.enabled?"连接设备":"断开连接"; primary: network.enabled; danger: !network.enabled
                onClicked: {
                    if (!network.enabled) station.stop()
                    else if (network.save(false)) { station.start(allowControl.checked); allowControl.checked=false }
                }
            }
        }
    }
    Panel {
        title: "界面主题"; icon: "theme"; Layout.fillWidth: true
        RowLayout {
            spacing: 14
            Repeater {
                model: Theme.ids
                delegate: AbstractButton {
                    id: pick
                    required property string modelData
                    required property int index
                    readonly property var paletteData: Theme.table[modelData]
                    readonly property bool chosen: Theme.themeId===modelData
                    Layout.preferredWidth: 1; Layout.fillWidth: true
                    implicitHeight: 112
                    onClicked: shell.selectTheme(modelData)
                    Accessible.name: Theme.names[index]
                    background: Rectangle {
                        radius: 9; color: pick.paletteData.panel
                        border.width: pick.chosen?2:1; border.color: pick.chosen?Theme.accent:pick.hovered||pick.visualFocus?Theme.borderHi:Theme.border
                    }
                    contentItem: ColumnLayout {
                        spacing: 10
                        RowLayout {
                            Layout.alignment: Qt.AlignHCenter
                            Repeater {
                                model: [pick.paletteData.borderHi,pick.paletteData.accent,pick.paletteData.text,pick.paletteData.linkOk]
                                Rectangle { required property color modelData; color: modelData; radius: 4; width: 25; height: 25 }
                            }
                        }
                        Txt { Layout.alignment: Qt.AlignHCenter; text: Theme.names[pick.index]; color: pick.paletteData.text; strong: pick.chosen }
                    }
                    HoverHandler { cursorShape: Qt.PointingHandCursor }
                }
            }
        }
    }
    Item { Layout.fillHeight: true }
}
