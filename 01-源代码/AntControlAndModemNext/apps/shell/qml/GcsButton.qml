import QtQuick
import QtQuick.Controls
import "."

Button {
    id: root
    property bool primary: false
    property bool danger: false
    property bool dangerFill: false
    /** 描边强调（比实心 primary 更轻） */
    property bool accentOutline: false
    property bool compact: false
    /** 比 compact 更小：用于卡片内嵌操作按钮（24px 高、更紧内边距） */
    property bool small: false
    /** 无底色描边，悬停略提亮 */
    property bool ghost: false
    property string iconName: Theme.controlIcon(text)
    property string accessibleName: ""
    /** 禁用时悬停说明（仍响应 hover，便于「开发中」等提示） */
    property string disabledHint: ""
    // iconSize < 0：纯图标 22px，带文字 15px
    property int iconSize: -1
    readonly property bool iconOnly: root.text.length === 0 && root.iconName.length > 0
    readonly property int glyphSize: root.iconSize > 0 ? root.iconSize
                                                    : (root.iconOnly ? 22
                                                       : (root.small ? 12
                                                          : (root.compact ? 14 : 15)))
    readonly property int btnH: root.small ? 24 : root.compact ? Theme.compactH : Theme.controlH
    implicitHeight: root.iconOnly ? Math.max(btnH, root.glyphSize + 12) : btnH
    implicitWidth: root.iconOnly ? implicitHeight
                                 : Math.max(root.small ? 44 : (root.compact ? 64 : 76),
                                            row.implicitWidth + (root.small ? 10
                                                                           : (root.compact ? 16 : 24)))
    font.family: Theme.fontUi
    font.pixelSize: root.small ? Theme.fsCaption : Theme.fsLabel
    hoverEnabled: root.enabled || root.disabledHint.length > 0
    padding: 0

    HoverHandler {
        cursorShape: root.enabled ? Qt.PointingHandCursor : Qt.ForbiddenCursor
    }

    ToolTip {
        visible: root.hovered && !root.enabled && root.disabledHint.length > 0
        text: root.disabledHint
        delay: 400
    }

    readonly property bool dangerOutline: root.danger && !root.dangerFill
    readonly property bool hot: root.enabled && (root.hovered || root.down)
    readonly property bool dangerSolid: root.danger && root.dangerFill
    readonly property bool accentSolid: root.primary && !root.accentOutline

    contentItem: Item {
        implicitWidth: row.implicitWidth
        implicitHeight: root.btnH
        Row {
            id: row
            spacing: root.small ? 4 : (root.compact ? 5 : 6)
            anchors.centerIn: parent
            GcsIcon {
                visible: root.iconName.length > 0
                name: root.iconName
                color: {
                    if (!root.enabled)
                        return Theme.faint
                    if (root.ghost && root.danger && !root.dangerFill)
                        return root.hot ? Qt.lighter(Theme.danger, 1.12) : Theme.danger
                    if (root.accentSolid || root.dangerSolid)
                        return Theme.accentText
                    if (root.dangerOutline)
                        return Theme.danger
                    if (root.accentOutline)
                        return Theme.value
                    if (root.ghost)
                        return root.hot ? Theme.text : Theme.muted
                    return Theme.value
                }
                width: root.glyphSize
                height: root.glyphSize
                anchors.verticalCenter: parent.verticalCenter
            }
            Text {
                visible: root.text.length > 0
                text: root.text
                color: {
                    if (!root.enabled)
                        return Theme.faint
                    if (root.ghost && root.danger && !root.dangerFill)
                        return root.hot ? Qt.lighter(Theme.danger, 1.12) : Theme.danger
                    if (root.accentSolid || root.dangerSolid)
                        return Theme.accentText
                    if (root.dangerOutline)
                        return Theme.danger
                    if (root.accentOutline)
                        return Theme.value
                    if (root.ghost)
                        return root.hot ? Theme.text : Theme.muted
                    return Theme.text
                }
                font: root.font
                elide: Text.ElideRight
                verticalAlignment: Text.AlignVCenter
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
    background: Rectangle {
        radius: Theme.radiusSm
        color: {
            if (root.ghost) {
                if (!root.enabled)
                    return "transparent"
                if (root.down)
                    return Theme.panelHi
                if (root.hot)
                    return Qt.rgba(255, 255, 255, Theme.light ? 0.06 : 0.04)
                return "transparent"
            }
            if (!root.enabled) {
                if (root.accentOutline)
                    return Theme.card
                return Theme.input
            }
            if (root.down) {
                if (root.dangerSolid)
                    return Qt.darker(Theme.danger, 1.18)
                if (root.dangerOutline)
                    return Qt.alpha(Theme.danger,0.16)
                if (root.accentOutline)
                    return Qt.alpha(Theme.value,0.14)
                if (root.accentSolid)
                    return Qt.darker(Theme.accent, 1.12)
                return Theme.panelHi
            }
            if (root.hot) {
                if (root.dangerSolid)
                    return Qt.lighter(Theme.danger, 1.12)
                if (root.dangerOutline)
                    return Qt.alpha(Theme.danger,0.1)
                if (root.accentOutline)
                    return Qt.alpha(Theme.value,0.1)
                if (root.accentSolid)
                    return Theme.accentHi
                return Theme.panelHi
            }
            if (root.dangerSolid)
                return Theme.danger
            if (root.accentSolid)
                return Theme.accent
            return Theme.card
        }
        border.width: root.visualFocus ? 2 : (root.ghost || root.accentSolid || root.dangerSolid ? 0 : 1)
        border.color: {
            if (root.visualFocus) return root.dangerOutline ? Theme.danger : Theme.value
            if (root.dangerOutline)
                return root.hot ? Theme.danger : Qt.alpha(Theme.danger,0.62)
            if (root.accentOutline) {
                if (!root.enabled)
                    return Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.38)
                return root.hot ? Theme.value : Qt.alpha(Theme.value,0.48)
            }
            return root.hot ? Theme.borderHi : Qt.alpha(Theme.borderHi,0.65)
        }
        Behavior on color { ColorAnimation { duration: Theme.uiAnimMs } }
    }

    Accessible.role: Accessible.Button
    Accessible.name: root.accessibleName.length > 0 ? root.accessibleName
                     : (root.text.length > 0 ? root.text : root.iconName)
}
