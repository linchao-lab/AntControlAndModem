import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Column {
    id: stack
    objectName: "noticeStack"
    spacing: 6
    property int nextId: 0
    function push(text,error) {
        if (!text) return
        for (let i=messages.count-1;i>=0;--i)
            if (messages.get(i).body===text) messages.remove(i)
        messages.insert(0,{key: ++nextId,body: text,failed: error})
        if (messages.count>3) messages.remove(3)
    }
    function dismiss(key) {
        for (let i=0;i<messages.count;++i)
            if (messages.get(i).key===key) { messages.remove(i); return }
    }
    ListModel { id: messages }
    Repeater {
        model: messages
        Rectangle {
            id: notice
            required property int key
            required property string body
            required property bool failed
            readonly property color ink: failed ? Theme.danger : Theme.value
            width: stack.width
            height: Math.max(36,bodyText.implicitHeight+12)
            radius: Theme.radiusSm; color: Theme.card; border.color: Theme.borderHi
            Accessible.role: Accessible.AlertMessage
            Accessible.name: body
            Timer { interval: 4200; running: true; onTriggered: stack.dismiss(notice.key) }
            MouseArea { anchors.fill: parent; onWheel: wheel=>wheel.accepted=true }
            Rectangle { x: 1; y: 3; width: 3; height: parent.height-6; color: notice.ink; radius: 1 }
            RowLayout {
                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 5; spacing: 9
                Txt { text: notice.failed ? "失败" : "提示"; strong: true; color: notice.ink; size: Theme.fsLabel }
                Rectangle { width: 1; height: 14; color: Theme.border }
                Txt {
                    id: bodyText
                    Layout.fillWidth: true; Layout.minimumWidth: 0
                    text: notice.body; size: Theme.fsLabel; wrapMode: Text.Wrap; elide: Text.ElideNone
                }
                GcsButton {
                    objectName: "closeNotice"
                    iconName: "close"; iconSize: 14; accessibleName: "关闭提示"
                    ghost: true; small: true
                    onClicked: stack.dismiss(notice.key)
                }
            }
        }
    }
}
