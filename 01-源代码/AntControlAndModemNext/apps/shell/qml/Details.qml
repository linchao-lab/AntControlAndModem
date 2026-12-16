import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

GridLayout {
    id: grid
    property var rows: []
    property int groups: 2
    property int rowHeight: 38
    columns: groups
    columnSpacing: 24
    rowSpacing: 0
    Layout.fillWidth: true
    Layout.fillHeight: true
    Repeater {
        model: grid.rows
        delegate: Item {
            required property var modelData
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            implicitHeight: grid.rowHeight
            RowLayout {
                anchors.fill: parent
                spacing: 5
                Txt { text: modelData[0]; size: 13; color: Theme.muted; Layout.fillWidth: true }
                Txt {
                    text: modelData[1] ?? "—"; size: grid.groups===3 ? Theme.fsLabel : mono ? Theme.fsTitle : Theme.fsBody
                    font.weight: mono ? Theme.fontWeightData : Theme.fontWeightBody
                    mono: /^[-+0-9]/.test(text)
                    color: text==="—" ? Theme.faint : modelData[2] || Theme.text
                    Layout.maximumWidth: parent.width * .7
                }
            }
        }
    }
}
