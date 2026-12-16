import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Rectangle {
    id: bar
    required property ApplicationWindow host
    property bool maximized: host.visibility === Window.Maximized
    implicitHeight: Theme.headerH
    property date now: new Date()
    Timer { interval: 1000; running: true; repeat: true; onTriggered: bar.now=new Date() }
    color: Theme.panel
    radius: host.cornerRadius
    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: bar.radius; color: parent.color }
    function toggleMaximized() {
        if (maximized) host.showNormal()
        else host.showMaximized()
    }
    ShellChromeOverlay { showSweep: false }
    MouseArea {
        objectName: "titleDragArea"
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton
        property point origin
        onPressed: mouse => origin = Qt.point(mouse.x,mouse.y)
        onDoubleClicked: bar.toggleMaximized()
        onPositionChanged: mouse => {
            if (pressed && Math.hypot(mouse.x-origin.x,mouse.y-origin.y) >= Qt.styleHints.startDragDistance)
                bar.host.startSystemMove()
        }
    }
    RowLayout {
        anchors.fill: parent
        anchors.rightMargin: 7
        spacing: 0
        Item {
            Layout.preferredWidth: Theme.headerBrandW
            Layout.fillHeight: true
            Row {
                anchors.verticalCenter: parent.verticalCenter
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 10
                BrandMark { width: 34; height: 34; anchors.verticalCenter: parent.verticalCenter }
                Txt {
                    objectName: "systemName"
                    anchors.verticalCenter: parent.verticalCenter
                    text: bar.host.title; size: 16; strong: true; font.letterSpacing: 2
                    color: Theme.light ? Theme.value : Theme.text
                }
            }
            Rectangle { anchors.right: parent.right; anchors.verticalCenter: parent.verticalCenter; width: 1; height: 24; color: Theme.border }
        }
        RowLayout {
            Layout.leftMargin: 22
            spacing: 9
            GcsIcon { name: "clock"; color: Theme.value; Layout.preferredWidth: 16; Layout.preferredHeight: 16 }
            Txt {
                objectName: "headerClockTime"
                text: Qt.formatTime(bar.now,"HH:mm:ss")
                mono: true; size: Theme.fsBody; strong: true; font.letterSpacing: 1.5
                color: Theme.fieldText()
            }
            Txt {
                objectName: "headerClockDate"
                text: Qt.formatDate(bar.now,"yyyy-MM-dd")+"  周"+"日一二三四五六"[bar.now.getDay()]
                size: Theme.fsCaption; color: Theme.muted; mono: true
            }
        }
        Item { Layout.fillWidth: true; Layout.minimumWidth: 54 }
        GcsButton {
            id: paletteButton
            objectName: "paletteButton"
            Layout.leftMargin: 12
            text: bar.host.width>=1080 ? Theme.displayName(Theme.themeId) : ""
            accessibleName: "界面主题"
            iconName: "palette"; iconSize: 18; ghost: true
            ToolTip.text: accessibleName
            ToolTip.visible: hovered && !palettePopup.visible
            ToolTip.delay: 450
            onClicked: palettePopup.open()
            Popup {
                id: palettePopup
                objectName: "paletteMenu"
                x: parent.width-width; y: parent.height+8
                width: 216; padding: 10; focus: true
                background: Rectangle { radius: 10; color: Theme.card; border.color: Theme.borderHi }
                contentItem: ColumnLayout {
                    spacing: 4
                    Repeater {
                        model: Theme.ids
                        AbstractButton {
                            id: choice
                            required property string modelData
                            required property int index
                            property bool selected: Theme.themeId===modelData
                            text: Theme.names[index]
                            objectName: "palette-"+modelData
                            Layout.fillWidth: true
                            implicitHeight: 36
                            hoverEnabled: true
                            background: Rectangle {
                                radius: 5
                                color: choice.hovered || choice.visualFocus ? Theme.panelHi : "transparent"
                            }
                            contentItem: RowLayout {
                                spacing: 10
                                Rectangle {
                                    Layout.leftMargin: 8
                                    width: 18; height: 18; radius: 5
                                    color: Theme.table[choice.modelData].card
                                    border.color: Theme.table[choice.modelData].accent
                                    border.width: 3
                                }
                                Txt { text: choice.text; Layout.fillWidth: true; color: choice.selected ? Theme.value : Theme.text }
                                GcsIcon { visible: choice.selected; name: "check"; color: Theme.value; Layout.rightMargin: 10 }
                            }
                            onClicked: { bar.host.selectTheme(modelData); palettePopup.close() }
                        }
                    }
                }
            }
        }
        Rectangle { Layout.leftMargin: 10; Layout.rightMargin: 8; width: 1; height: 20; color: Theme.border }
        WindowCaptionButton {
            text: "最小化"; glyph: "winmin"
            onClicked: bar.host.showMinimized()
        }
        WindowCaptionButton {
            text: bar.maximized ? "还原" : "最大化"
            glyph: bar.maximized ? "winrestore" : "winmax"
            onClicked: bar.toggleMaximized()
        }
        WindowCaptionButton {
            text: "关闭"; glyph: "close"; destructive: true
            onClicked: bar.host.close()
        }
    }
}
