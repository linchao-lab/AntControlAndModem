import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Panel {
    id: form
    objectName: action+"Panel"
    compact: true
    required property string action
    required property var fields
    property int cols: 2
    FontMetrics { id: labelMetrics; font.family: Theme.fontUi; font.pixelSize: Theme.fsLabel }
    property var units: []
    readonly property int labelWidth: {
        let width=32
        for (const field of fields)
            width=Math.max(width,Math.ceil(labelMetrics.advanceWidth(field[0]))+2,field[0].length*Theme.fsLabel+2)
        return width
    }
    property bool readable: false
    property bool protectedOp: false
    property string submitText: "应用设置"
    property var presets: []
    property bool usePreset: false
    property var fieldSlots: []
    property bool dirty: false
    property bool awaitingRead: false
    function restore() {
        awaitingRead=false
        dirty=action==="angle"
        for (let i=0;i<items.count;i++) {
            let it=items.itemAt(i)
            it.edited=false
            it.setValue(it.current)
        }
    }
    Connections {
        target: station
        function onGroupReceived(group) {
            if (form.awaitingRead && group===form.action) form.restore()
        }
        function onModemSettingsSent(group) {
            if (group!==form.action) return
            form.dirty=false
            for (let i=0;i<items.count;i++) items.itemAt(i).edited=false
        }
    }
    readonly property bool available: station.writable && (action.startsWith("m")?station.tcp:true)
    note: station.running && !station.writable?"只读":protectedOp?"受保护参数":""
    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 1
    function fill(values) {
        for (let i=0;i<items.count;i++) {
            let v=values[i]
            if (action==="search" && i===1) v=Math.abs(Number(v))
            if (action==="search" && i===5) v=Number(values[1])<0?1:0
            items.itemAt(i).setValue(v)
        }
        dirty=true
    }
    function submit(command) {
        let params=[], rows=[]
        for (let i=0;i<items.count;i++){
            let it=items.itemAt(i)
            params.push(it.value())
            rows.push(fields[i][0]+"    "+it.description()+(units[i]?" "+units[i]:""))
        }
        if (action==="search") {
            const west=params.pop()==="1"
            if (params[1]!=="" && Number.isFinite(Number(params[1])))
                params[1]=String((west?-1:1)*Math.abs(Number(params[1])))
        }
        if (action==="filter" && (!params[2] || !params[3])) {
            params[2]=params[3]="0"
            rows[2]="横滚    0"; rows[3]="极化    0"
        }
        let heading=title
        if (command==="mE" || command==="mEB") {
            const mgmt=command==="mE"
            heading=mgmt?"网管电平设置":"业务电平设置"
            rows.push(mgmt?"两路同时设置，乘 10 后向零取整，范围为 -40 至 0。":"两路同时设置，乘 10 后保留小数。请核对设备允许的电平范围。")
        }
        if (command==="mTRx" || command==="mT") {
            const rx=command==="mTRx"
            heading=rx?"业务接收设置":"业务发射设置"
            rows.push(rx?"四项数值均按界面单位发送。":"四项数值均换算为 Hz 发送。")
        }
        shell.write(command,params,heading,rows.join("\n"),protectedOp)
    }
    Item {
        Layout.fillWidth: true; Layout.fillHeight: true
        implicitHeight: fieldGrid.implicitHeight
        GridLayout {
            id: fieldGrid
            width: parent.width
            columns: Math.min(form.cols,form.fields.length)
            rowSpacing: 8; columnSpacing: form.width<470 ? 12 : 18
            RowLayout {
                visible: form.usePreset
                Layout.row: 0; Layout.column: 0
                Layout.preferredWidth: 160; Layout.fillWidth: true; spacing: 8
                Txt {
                    text: "卫星预设"; color: Theme.muted; size: Theme.fsLabel
                    Layout.minimumWidth: form.labelWidth; Layout.preferredWidth: form.labelWidth
                }
                GcsComboBox {
                    id: preset
                    objectName: form.usePreset ? "satellitePreset" : ""
                    Accessible.name: "卫星预设"
                    Layout.fillWidth: true
                    minimumPopupWidth: 264
                    model: form.presets
                    selectionLabel: item=>item.name
                    labelAt: item=>item.name+"  ·  "+item.args[0]+" MHz"
                    ToolTip.visible: hovered && !popup.visible && currentIndex>=0
                    ToolTip.text: currentIndex>=0 && currentIndex<count ? itemLabel(model[currentIndex]) : ""
                    onActivated: i=> form.fill(form.presets[i].args)
                }
            }
            Repeater {
                id: items
                model: form.fields
                delegate: RowLayout {
                    id: field
                    required property var modelData
                    required property int index
                    readonly property int slotIndex: form.fieldSlots[index]??index
                    Layout.row: Math.floor(slotIndex/fieldGrid.columns)
                    Layout.column: slotIndex%fieldGrid.columns
                    readonly property var options: modelData[2]??[]
                    readonly property var current: shell.d[modelData[1]]??modelData[3]??""
                    function setValue(v) {
                        if (options.length) choice.currentIndex=v===""?-1:Number(v)
                        else entry.text=String(v??"")
                    }
                    function value() { return options.length?String(choice.currentIndex):entry.text.trim() }
                    function description() { return options.length?choice.currentText:value() }
                    property bool edited: false
                    function markEdited() {
                        edited=true
                        form.awaitingRead=false
                        form.dirty=true
                    }
                    onCurrentChanged: if (form.action.startsWith("m")?!edited:!form.dirty) setValue(current)
                    Component.onCompleted: setValue(current)
                    Layout.preferredWidth: 160; Layout.fillWidth: true
                    spacing: 8
                    Txt {
                        objectName: form.action+"Label"+field.index
                        text: field.modelData[0]; color: Theme.muted; size: Theme.fsLabel
                        Layout.minimumWidth: form.labelWidth
                        Layout.preferredWidth: form.labelWidth
                    }
                    GcsTextField {
                        id: entry; visible: !field.options.length; Layout.fillWidth: true
                        unit: form.units[field.index]??""
                        Accessible.name: field.modelData[0]+(unit?" "+unit:"")
                        objectName: form.action+"Input"+field.index
                        iconName: ""; placeholderText: "—"; selectByMouse: true
                        leftPadding: width<132 ? 6 : 10
                        onTextEdited: field.markEdited()
                    }
                    GcsComboBox {
                        id: choice; visible: field.options.length>0; Layout.fillWidth: true
                        Accessible.name: field.modelData[0]
                        objectName: form.action+"Choice"+field.index
                        model: field.options; onActivated: field.markEdited()
                    }
                }
            }
            Item {
                visible: form.usePreset
                Layout.row: 3; Layout.column: 1
                Layout.preferredWidth: 160; Layout.fillWidth: true
                implicitHeight: startSearch.implicitHeight
                GcsButton {
                    id: startSearch
                    anchors.right: parent.right
                    primary: true; text: form.usePreset ? form.submitText : ""
                    enabled: form.available; onClicked: form.submit(form.action)
                }
            }
        }
    }
    RowLayout {
        visible: !form.usePreset
        Layout.fillHeight: false
        GcsButton {
            visible: form.readable; text: "读取"; iconName: "download"; enabled: station.running
            onClicked: {
                form.awaitingRead=true
                station.readGroup(form.action)
            }
        }
        GcsButton {
            visible: !form.readable && !form.usePreset
            compact: form.action==="mT" || form.action==="mE"
            text: form.action==="velocity"?"重置":form.action==="angle"?"读取当前":"载入当前值"; iconName: "refresh"
            onClicked: form.restore()
        }
        Item { Layout.fillWidth: true }
        GcsButton {
            visible: form.action==="mE"; text: "网管设置"; compact: true
            enabled: form.available; onClicked: form.submit("mE")
        }
        GcsButton {
            visible: form.action==="mT"; text: "设置接收"; compact: true
            enabled: form.available; onClicked: form.submit("mTRx")
        }
        GcsButton {
            primary: true; text: form.usePreset?"":form.action==="mT"?"设置发射":form.action==="mE"?"业务设置":form.submitText
            compact: form.action==="mT" || form.action==="mE"; enabled: form.available
            onClicked: form.submit(form.action==="mE"?"mEB":form.action)
        }
    }
    Component.onCompleted: if (usePreset && presets.length) fill(presets[0].args)
}
