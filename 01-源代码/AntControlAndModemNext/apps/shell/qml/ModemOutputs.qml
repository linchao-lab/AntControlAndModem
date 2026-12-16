import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Panel {
    id: outputs
    required property string action
    required property var keys
    property var labels: ["馈电开关","10 MHz 输出"]
    icon: "power"
    Layout.fillWidth: true; Layout.fillHeight: true; Layout.preferredWidth: 1
    compact: true
    note: shell.d[keys[0]+"Set"]!==undefined?"等待回传":""
    function state(i) {
        const key=keys[i]
        return shell.d[key+"Set"]??shell.d[key]
    }
    function toggle(i) {
        const before=[state(0),state(1)]
        const pair=before.map(v=>Number(v)?"1":"0")
        pair[i]=pair[i]==="1"?"0":"1"
        const lines=pair.map((v,j)=>labels[j]+"    "+(v==="1"?"开启":"关闭"))
        if (before[1-i]===undefined) lines.push("另一路尚无回传，将默认关闭。")
        shell.write(action,pair,title,lines.join("\n"),false,
                    ()=>state(0)===before[0] && state(1)===before[1] && station.tcp)
    }
    Repeater {
        model: 2
        RowLayout {
            required property int index
            readonly property string key: outputs.keys[index]
            readonly property bool activeOutput: !!Number(outputs.state(index))
            Layout.fillWidth: true
            spacing: 12
            Txt {
                objectName: "outputLabel-"+parent.key
                text: outputs.labels[parent.index]; color: Theme.muted
                Layout.preferredWidth: 86
            }
            Txt {
                objectName: "outputState-"+parent.key
                text: shell.status(parent.key)
                color: text==="—" ? Theme.muted : Theme.value
                strong: text!=="—"
            }
            Item { Layout.fillWidth: true }
            GcsButton {
                objectName: "toggle-"+parent.key
                compact: true; iconName: "power"
                text: parent.activeOutput?"关闭":"开启"
                accessibleName: outputs.title+" "+outputs.labels[parent.index]+" "+text
                enabled: station.writable && station.tcp
                onClicked: outputs.toggle(parent.index)
            }
        }
    }
}
