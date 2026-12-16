import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ComboBox {
    id: root
    property string iconName: ""
    property var labelAt: null
    property var selectionLabel: null
    property int minimumPopupWidth: 0
    /** When set, delegate shows a status dot (onlineAt(id) → green vs gray). */
    property var onlineAt: null
    /** function(modelData) → bool；为 true 时在选项右侧显示删除按钮 */
    property var itemRemovableAt: null
    signal removeItemRequested(var modelData)

    function itemLabel(value) {
        return root.labelAt ? root.labelAt(value) : String(value)
    }

    function currentModelValue() {
        if (root.currentIndex < 0 || root.model === undefined || root.model === null)
            return undefined
        if (root.model.length !== undefined && root.currentIndex < root.model.length)
            return root.model[root.currentIndex]
        return undefined
    }

    readonly property string fieldDisplayText: {
        var v = root.currentModelValue()
        return v !== undefined ? (root.selectionLabel ? root.selectionLabel(v) : root.itemLabel(v)) : root.displayText
    }

    readonly property int delegateRowH: 34
    /** 可删除行右侧为 × 预留的宽度 */
    readonly property int delegateActionColW: 32
    readonly property int delegateActionRightInset: 6
    readonly property int popupMaxRows: 7
    readonly property int popupListHeight: Math.min(popupMaxRows * delegateRowH,
                                                    Math.max(count, 1) * delegateRowH)
    /** 与 popup 内 ListView 同宽；勿用 ListView.view.width（首帧常为 0 导致 × 右距异常） */
    readonly property int popupContentWidth: Math.max(0, comboPopup.width - comboPopup.leftPadding - comboPopup.rightPadding)

    implicitWidth: 160
    implicitHeight: Theme.controlH
    font.family: Theme.fontUi
    font.pixelSize: Theme.fsBody
    hoverEnabled: true
    padding: 0

    contentItem: Item {
        implicitHeight: Theme.controlH
        readonly property bool showOnlineDot: root.onlineAt !== null && root.currentIndex >= 0
                                              && root.currentText.length > 0
        readonly property bool currentOnline: showOnlineDot && root.onlineAt(root.currentText)
        GcsIcon {
            id: lead
            visible: root.iconName.length > 0
            name: root.iconName
            color: Theme.accent
            width: 15
            height: 15
            x: 8
            anchors.verticalCenter: parent.verticalCenter
        }
        StatusPulseDot {
            id: headDot
            visible: parent.showOnlineDot
            active: parent.currentOnline
            x: lead.visible ? 26 : 8
            anchors.verticalCenter: parent.verticalCenter
        }
        Text {
            objectName: root.selectionLabel ? root.objectName+"Selection" : ""
            visible: !root.editable
            anchors.fill: parent
            leftPadding: (lead.visible ? 28 : root.width<148 ? 6 : 10) + (headDot.visible ? 16 : 0)
            rightPadding: root.width<148 ? 24 : 28
            text: root.fieldDisplayText
            font: root.font
            fontSizeMode: root.selectionLabel ? Text.HorizontalFit : Text.FixedSize
            minimumPixelSize: Theme.fsCaption
            color: Theme.text
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }
        TextField {
            id: editor
            visible: root.editable
            anchors.fill: parent
            leftPadding: lead.visible ? 28 : 10
            anchors.rightMargin: 30
            rightPadding: 0
            topPadding: 0
            bottomPadding: 0
            text: root.editText
            color: Theme.text
            font: root.font
            verticalAlignment: Text.AlignVCenter
            selectionColor: Theme.accent
            selectedTextColor: Theme.accentText
            placeholderTextColor: Theme.muted
            background: Item {}
            onTextEdited: root.editText = text
            Connections {
                target: root
                function onEditTextChanged() {
                    if (root.editable && editor.text!==root.editText) editor.text=root.editText
                }
            }
        }
    }
    background: Rectangle {
        radius: Theme.radiusSm
        color: Theme.input
        border.color: root.down || root.popup.visible || root.activeFocus ? Theme.value : root.hovered ? Theme.borderHi : Theme.border
        border.width: 1
    }
    indicator: GcsIcon {
        name: "chevron"
        color: Theme.muted
        width: 12
        height: 12
        x: root.width - 20
        y: (root.height - 12) / 2
    }
    popup: Popup {
        id: comboPopup
        y: root.height + 4
        width: Math.max(root.minimumPopupWidth,root.width)
        padding: 4
        implicitHeight: root.popupListHeight + 8
        background: Rectangle {
            color: Theme.card
            radius: Theme.radiusSm
            border.color: Theme.border
        }
        contentItem: ListView {
            id: comboList
            clip: true
            width: root.popupContentWidth
            height: root.popupListHeight
            model: root.delegateModel
            currentIndex: root.highlightedIndex
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar {
                policy: root.count > root.popupMaxRows ? ScrollBar.AsNeeded : ScrollBar.AlwaysOff
            }
        }
        onOpened: {
            if (root.currentIndex >= 0)
                comboList.positionViewAtIndex(root.currentIndex, ListView.Contain)
        }
    }
    delegate: ItemDelegate {
        required property int index
        required property var modelData
        readonly property bool rowRemovable: root.itemRemovableAt ? !!root.itemRemovableAt(modelData) : false

        width: root.popupContentWidth
        implicitHeight: root.delegateRowH
        highlighted: root.highlightedIndex === index
        topPadding: 0
        bottomPadding: 0
        leftPadding: 10
        rightPadding: 0
        contentItem: Item {
            anchors.fill: parent

            RowLayout {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: 8
                anchors.rightMargin: rowRemovable ? root.delegateActionColW : 12
                anchors.verticalCenter: parent.verticalCenter
                spacing: 6
                Rectangle {
                    visible: root.onlineAt !== null
                    width: 6
                    height: 6
                    radius: 3
                    Layout.alignment: Qt.AlignVCenter
                    color: root.onlineAt && root.onlineAt(modelData) ? Theme.accentHi : Theme.faint
                }
                Text {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignVCenter
                    text: root.itemLabel(modelData)
                    color: Theme.text
                    font: root.font
                    elide: Text.ElideRight
                    verticalAlignment: Text.AlignVCenter
                }
                Text {
                    visible: rowRemovable
                    Layout.alignment: Qt.AlignVCenter
                    text: "自定义"
                    font.pixelSize: Theme.fsCaption
                    color: Theme.muted
                }
            }

            ToolButton {
                anchors.verticalCenter: parent.verticalCenter
                anchors.right: parent.right
                anchors.rightMargin: root.delegateActionRightInset
                width: 26
                height: 26
                visible: rowRemovable
                padding: 0
                text: "×"
                font.pixelSize: Theme.fsBody + 2
                onClicked: root.removeItemRequested(modelData)
                background: Rectangle {
                    radius: 4
                    color: parent.hovered ? Theme.accentDim : "transparent"
                }
                contentItem: Text {
                    text: parent.text
                    font: parent.font
                    color: parent.hovered ? Theme.warn : Theme.muted
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
        background: Rectangle {
            color: highlighted ? Theme.accentDim : "transparent"
            radius: 4
        }
    }
}
