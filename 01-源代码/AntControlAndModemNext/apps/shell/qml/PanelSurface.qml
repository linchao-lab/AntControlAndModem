import QtQuick
import "."

Rectangle {
    property bool embedded: false
    radius: embedded ? 0 : Theme.radius
    color: embedded ? "transparent" : Theme.card
    border.width: embedded ? 0 : 1
    border.color: Qt.alpha(Theme.border, Theme.light ? .65 : .5)
}
