import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Text {
    property bool mono: false
    property bool strong: false
    property int size: Theme.fsBody
    font.family: mono ? Theme.fontMono : Theme.fontUi
    font.pixelSize: size
    font.weight: strong ? Font.DemiBold : Font.Normal
    color: Theme.text
    textFormat: Text.PlainText
    elide: Text.ElideRight
    verticalAlignment: Text.AlignVCenter
}
