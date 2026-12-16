import QtQuick
import "."

Item {
    id: root
    property bool active: false
    property bool connecting: false
    implicitWidth: 12
    implicitHeight: 12

    readonly property color coreColor: connecting ? Theme.warn : (active ? Theme.linkOk : Theme.faint)
    readonly property color ringColor: connecting ? Theme.warn : (active ? Theme.linkOkStrong : Theme.faint)

    Rectangle {
        anchors.centerIn: parent
        width: 7
        height: 7
        radius: 4
        color: root.coreColor
    }
    Rectangle {
        id: ring
        anchors.centerIn: parent
        width: 12
        height: 12
        radius: 6
        color: "transparent"
        border.color: root.ringColor
        border.width: 1
        visible: root.active || root.connecting
        opacity: 0.55
    }
}
