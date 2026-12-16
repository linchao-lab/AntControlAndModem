import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

AbstractButton {
    id: caption
    required property string glyph
    property bool destructive: false
    implicitWidth: 44
    implicitHeight: 34
    hoverEnabled: true
    Accessible.name: text
    ToolTip.text: text
    ToolTip.visible: hovered && !down
    ToolTip.delay: 550
    background: Rectangle {
        radius: 5
        border.color: caption.visualFocus ? Theme.accent : "transparent"
        color: caption.hovered || caption.down
                ? (caption.destructive ? Theme.danger : Theme.accentDim) : "transparent"
        Behavior on color { ColorAnimation { duration: Theme.fastAnimMs } }
    }
    contentItem: Item {
        GcsIcon {
            anchors.centerIn: parent
            width: 21; height: 21
            name: caption.glyph
            color: caption.destructive && (caption.hovered || caption.down) ? "white" : Theme.text
        }
    }
}
