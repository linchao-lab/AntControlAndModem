import QtQuick
import "."

/** 壳层条带（顶栏/上下文栏/底栏）上的渐变扫光与强调边线，不拦截鼠标 */
Item {
    id: root
    anchors.fill: parent
    z: 1

    /** top | bottom */
    property string edge: "bottom"
    property real sweep: Theme.light ? 0.04 : 0.11
    property bool showSweep: true
    property bool showEdge: true
    /** accent：渐变强调线；hairline：与侧栏分隔线一致的 Theme.border */
    property string edgeMode: "accent"

    Rectangle {
        anchors.fill: parent
        visible: root.showSweep
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop {
                position: 0.0
                color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, root.sweep)
            }
            GradientStop { position: 0.42; color: "transparent" }
            GradientStop { position: 1.0; color: "transparent" }
        }
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        anchors.top: root.edge === "top" ? parent.top : undefined
        anchors.bottom: root.edge === "bottom" ? parent.bottom : undefined
        visible: root.showEdge && root.edgeMode === "hairline"
        color: Theme.border
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        anchors.top: root.edge === "top" ? parent.top : undefined
        anchors.bottom: root.edge === "bottom" ? parent.bottom : undefined
        visible: root.showEdge && root.edgeMode === "accent"
        gradient: Gradient {
            GradientStop {
                position: 0.0
                color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, Theme.light ? 0.2 : 0.65)
            }
            GradientStop { position: 0.5; color: Theme.borderHi }
            GradientStop {
                position: 1.0
                color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, Theme.light ? 0.12 : 0.4)
            }
        }
    }
}
