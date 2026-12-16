import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

RowLayout {
    property string label
    property bool lit: false
    property color ink: lit ? Theme.linkOk : Theme.faint
    spacing: 7
    Rectangle { width: 7; height: 7; radius: 4; color: ink }
    Txt { text: parent.label; size: 13; color: parent.lit ? Theme.text : Theme.muted }
}
