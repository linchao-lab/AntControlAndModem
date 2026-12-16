import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

CheckBox {
    id: root
    implicitHeight: Theme.controlH
    padding: 0
    spacing: 0
    font.family: Theme.fontUi
    font.pixelSize: Theme.fsLabel

    indicator: Item {
        implicitWidth: 0
        implicitHeight: 0
        visible: false
    }

    contentItem: RowLayout {
        spacing: 6
        Rectangle {
            id: box
            Layout.preferredWidth: 16
            Layout.preferredHeight: 16
            Layout.alignment: Qt.AlignVCenter
            radius: 4
            color: root.checked ? Theme.accent : Theme.input
            border.color: root.checked || root.hovered ? Theme.accent : Theme.border
            border.width: 1
            GcsIcon {
                anchors.centerIn: parent
                width: 12
                height: 12
                name: "check"
                color: Theme.accentText
                visible: root.checked
            }
        }
        Text {
            Layout.alignment: Qt.AlignVCenter
            text: root.text
            font: root.font
            color: root.enabled ? Theme.text : Theme.faint
            elide: Text.ElideNone
        }
    }
}
