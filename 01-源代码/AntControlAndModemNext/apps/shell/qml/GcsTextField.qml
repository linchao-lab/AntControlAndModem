import QtQuick
import QtQuick.Controls
import "."

TextField {
    id: root
    /** 设为 "" 可关闭根据 placeholder 推断的左侧图标（标定/数值框常用） */
    property string iconName: Theme.controlIcon(placeholderText)
    /** 嵌在同色条带里时与底同色，避免再叠一层白/灰块 */
    property bool blend: false
    implicitHeight: Theme.controlH
    implicitWidth: 140
    leftPadding: iconName.length ? 30 : 10
    property string unit: ""
    rightPadding: unit ? unitText.implicitWidth+unitText.anchors.rightMargin+5 : 10
    Txt {
        id: unitText
        objectName: root.unit ? root.objectName+"Unit" : ""
        anchors.right: parent.right; anchors.rightMargin: root.width<132 ? 6 : 10
        anchors.verticalCenter: parent.verticalCenter
        text: root.unit; visible: text!==""; size: Theme.fsCaption; color: Theme.muted
    }
    color: Theme.text
    font.family: Theme.fontUi
    font.pixelSize: Theme.fsBody
    selectedTextColor: Theme.accentText
    selectionColor: Theme.accent
    placeholderTextColor: Theme.muted
    verticalAlignment: Text.AlignVCenter

    FontMetrics {
        id: fieldFm
        font: root.font
    }

    readonly property int padY: Math.max(4, Math.floor((Theme.controlH - fieldFm.height) / 2))
    topPadding: padY
    bottomPadding: padY

    GcsIcon {
        visible: root.iconName.length > 0
        name: root.iconName
        color: root.activeFocus ? Theme.accent : Theme.muted
        width: 14
        height: 14
        x: 8
        anchors.verticalCenter: parent.verticalCenter
    }

    background: Rectangle {
        radius: Theme.radiusSm
        color: root.blend ? "transparent" : Theme.input
        border.width: root.blend ? 0 : 1
        border.color: root.activeFocus ? Theme.value : (root.hovered ? Theme.borderHi : Theme.border)
    }
}
