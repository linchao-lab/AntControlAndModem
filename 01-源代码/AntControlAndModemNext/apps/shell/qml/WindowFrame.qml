import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Item {
    id: frame
    required property ApplicationWindow host
    anchors.fill: parent
    visible: host.visibility===Window.Windowed
    z: 100
    Rectangle {
        anchors.fill: parent
        radius: frame.host.cornerRadius
        color: "transparent"
        border.color: frame.host.active ? Theme.borderHi : Theme.border
    }
    Repeater {
        model: [Qt.LeftEdge, Qt.RightEdge, Qt.TopEdge, Qt.BottomEdge,
                Qt.TopEdge|Qt.LeftEdge, Qt.TopEdge|Qt.RightEdge,
                Qt.BottomEdge|Qt.LeftEdge, Qt.BottomEdge|Qt.RightEdge]
        MouseArea {
            required property int modelData
            required property int index
            objectName: "resize-"+index
            readonly property bool side: !!(modelData & (Qt.LeftEdge|Qt.RightEdge))
            readonly property bool end: !!(modelData & (Qt.TopEdge|Qt.BottomEdge))
            readonly property int extent: side && end ? 10 : 5
            width: side ? extent : parent.width-20
            height: end ? extent : parent.height-20
            x: !side ? 10 : (modelData & Qt.LeftEdge) ? 0 : parent.width-width
            y: !end ? 10 : (modelData & Qt.TopEdge) ? 0 : parent.height-height
            cursorShape: !side ? Qt.SizeVerCursor : !end ? Qt.SizeHorCursor :
                         (index===4 || index===7) ? Qt.SizeFDiagCursor : Qt.SizeBDiagCursor
            onPressed: frame.host.startSystemResize(modelData)
        }
    }
}
