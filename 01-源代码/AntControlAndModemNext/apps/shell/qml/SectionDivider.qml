import QtQuick
import QtQuick.Layouts
import "."

Item {
    property bool vertical: false
    Layout.fillWidth: !vertical
    Layout.fillHeight: vertical
    implicitWidth: vertical ? 12 : 0
    implicitHeight: vertical ? 0 : 6

    Rectangle {
        anchors.centerIn: parent
        width: parent.vertical ? 1 : Math.max(0, parent.width - (shell.compactWindow ? 28 : 40))
        height: parent.vertical ? Math.max(0, parent.height - 32) : 1
        color: Qt.alpha(Theme.border, .75)
    }
}
