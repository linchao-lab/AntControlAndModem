import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

PanelSurface {
    id: root
    property string title
    property string icon
    property string note
    property string queryDevice
    property bool compact: false
    readonly property int inset: compact && shell.compactWindow ? 14 : 20
    default property alias contents: inner.data
    property alias space: inner
    property bool secondary: false
    embedded: secondary
    implicitHeight: inner.implicitHeight + (compact ? 54 : 76)
    RowLayout {
        x: root.inset; y: root.compact || shell.shortScreen ? 10 : 16
        width: parent.width-2*root.inset; height: 25; spacing: 10
        GcsIcon { visible: !root.secondary; name: root.icon; color: Theme.value; Layout.preferredWidth: 18; Layout.preferredHeight: 18 }
        Txt {
            text: root.title
            strong: true
            size: root.secondary ? Theme.fsLabel : Theme.fsBody
            color: root.secondary ? Theme.muted : Theme.text
            Layout.fillWidth: true
        }
        Txt { visible: text!==""; text: root.note; color: Theme.muted; size: Theme.fsCaption }
        GcsCheckBox {
            visible: root.queryDevice!==""
            objectName: root.queryDevice+"Polling"
            text: "查询"
            enabled: station.running
            checked: root.queryDevice==="ant"?station.antPolling:station.modemPolling
            onToggled: {
                if (root.queryDevice==="ant") station.antPolling=checked
                else station.modemPolling=checked
            }
        }
    }
    ColumnLayout {
        id: inner
        anchors.fill: parent
        anchors.margins: root.inset
        anchors.topMargin: root.compact || shell.shortScreen ? 44 : 56
        anchors.bottomMargin: root.compact ? 10 : shell.shortScreen ? 12 : 20
        spacing: root.compact ? 8 : 12
    }
}
