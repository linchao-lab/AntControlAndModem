import QtQuick
import QtQuick.Layouts
import "."

PanelSurface {
    default property alias sections: body.data
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 1
    implicitHeight: body.implicitHeight

    ColumnLayout {
        id: body
        anchors.fill: parent
        spacing: 0
    }
}
