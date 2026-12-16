import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Panel {
    title: "通信记录"; icon: "terminal"; note: "保留最近 500 条  ·  拖选文字后按 Ctrl+C 复制"
    implicitHeight: 450
    RowLayout {
        GcsTextField { id: filter; placeholderText: "筛选消息或指令"; Layout.fillWidth: true }
        GcsButton { text: view.frozen?"继续":"暂停"; onClicked: { view.frozen=!view.frozen; view.refresh() } }
        GcsButton { text: "导出全部"; iconName: "save"; onClicked: station.exportLog() }
        GcsButton { text: "清空"; iconName: "clear"; onClicked: { view.snapshot=[]; station.clearLog() } }
    }
    ListView {
        id: view; Layout.fillHeight: true; Layout.fillWidth: true; clip: true
        property bool frozen: false
        property var snapshot: []
        function refresh() { if (!frozen) snapshot=station.logs }
        Component.onCompleted: refresh()
        Connections {
            target: station
            function onLogged() { if (!view.frozen && !updateTimer.running) updateTimer.start() }
        }
        Timer { id: updateTimer; interval: 120; onTriggered: view.refresh() }
        model: snapshot.filter(function(line){return line.toLowerCase().includes(filter.text.toLowerCase())})
        ScrollBar.vertical: ScrollBar {}
        delegate: Rectangle {
            required property string modelData
            required property int index
            width: view.width; height: row.implicitHeight+18
            color: index%2?Theme.card:Theme.panelHi
            TextEdit {
                id: row; x: 12; width: parent.width-28; anchors.verticalCenter: parent.verticalCenter
                objectName: "logLine-"+index
                font.family: Theme.fontMono; font.pixelSize: Theme.fsCode; text: modelData
                readOnly: true; textFormat: TextEdit.PlainText; wrapMode: TextEdit.Wrap
                selectByMouse: true; selectionColor: Theme.accent; selectedTextColor: Theme.accentText
                onSelectedTextChanged: if (selectedText.length) view.frozen=true
                color: text.includes("失败")||text.includes("NAK")?Theme.danger:text.includes("RX")?shell.teal:Theme.text
            }
        }
        Txt { anchors.centerIn: parent; visible: view.count===0; text: filter.text?"没有匹配的记录":"暂无通信记录"; color: Theme.muted }
    }
}
