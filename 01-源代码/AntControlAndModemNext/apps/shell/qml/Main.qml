import QtQuick
import QtCore
import QtQuick.Controls
import QtQuick.Layouts
import "."

ApplicationWindow {
    id: shell
    flags: Qt.Window | Qt.FramelessWindowHint | Qt.WindowSystemMenuHint
           | Qt.WindowMinimizeButtonHint | Qt.WindowMaximizeButtonHint | Qt.WindowCloseButtonHint
    visible: true
    readonly property int defaultWidth: 1312
    readonly property int defaultHeight: 820
    readonly property real initialScale: Math.min(1, Screen.desktopAvailableWidth * .94 / defaultWidth,
                                                      (Screen.desktopAvailableHeight - 40) / defaultHeight)
    width: Math.max(minimumWidth, Math.round(defaultWidth * initialScale))
    height: Math.max(minimumHeight, Math.round(defaultHeight * initialScale))
    minimumWidth: 960
    minimumHeight: 620
    title: "站控网管"
    readonly property int cornerRadius: visibility===Window.Windowed ? 8 : 0
    color: "transparent"
    background: Rectangle { color: Theme.bg; radius: shell.cornerRadius }
    property int page: 0
    readonly property bool shortScreen: height<844
    readonly property bool compactWindow: width<1100
    property bool menuOpen: false
    readonly property bool narrow: compactWindow ? !menuOpen : prefs.collapsed
    readonly property int menuWidth: narrow ? 72 : Theme.navW
    // Let the expanded navigation float over narrow pages without resizing the controls.
    readonly property int rail: compactWindow ? 72 : menuWidth
    readonly property int gap: rail===72 ? 14 : 16
    onCompactWindowChanged: menuOpen=false
    onPageChanged: menuOpen=false
    Shortcut { sequence: "Escape"; enabled: shell.menuOpen; onActivated: shell.menuOpen=false }
    readonly property var pages: ["综合监控","天线控制","调制解调器","参数与标定","通信日志","系统设置"]
    readonly property var symbols: ["home","antenna","wave","filter","terminal","settings"]
    readonly property var d: station.data
    readonly property bool onlineA: !!d.antOnline
    readonly property bool onlineM: !!d.modemOnline
    readonly property color teal: Theme.linkOk
    readonly property color blue: Theme.value
    readonly property string stateText: ["初始","寻星","手动","已锁定","停止","失锁","其他"][d.state] ?? "—"
    readonly property string gpsText: d.gps===undefined?"—":d.gps===1?"定位":d.gps===2?"定向":"失锁"
    function fmt(k, decimals=2, unit="") {
        let v=d[k]
        return v===undefined || v===null || v==="" || !isFinite(Number(v))?"—":Number(v).toFixed(decimals)+unit
    }
    function status(k) { return d[k]===undefined?"—":Number(d[k])?"开启":"关闭" }
    function write(action,params,caption,summary,protectedOp=false,stillValid=null) {
        confirm.action=action
        confirm.args=params
        confirm.heading=caption
        confirm.summary=summary
        confirm.protectedOp=protectedOp
        confirm.stillValid=stillValid
        password.clear()
        confirm.open()
    }
    Popup {
        id: confirm
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: 418; padding: 24; modal: true; focus: true
        property string action
        property var args
        property string heading
        property string summary
        property bool protectedOp
        property var stillValid: null
        readonly property bool valid: !visible || !stillValid || stillValid()
        background: Rectangle { color: Theme.card; border.color: Theme.borderHi; radius: 12 }
        contentItem: ColumnLayout {
            spacing: 16
            Txt { text: "发送至设备  ·  "+confirm.heading; size: Theme.fsTitle; strong: true }
            Txt { text: confirm.summary; wrapMode: Text.Wrap; elide: Text.ElideNone; Layout.fillWidth: true; color: Theme.muted }
            Txt { visible: !confirm.valid; text: "设备状态已变化，请取消后重新操作"; color: Theme.danger }
            GcsTextField { id: password; visible: confirm.protectedOp; echoMode: TextInput.Password; placeholderText: "请输入操作密码"; Layout.fillWidth: true }
            RowLayout {
                Item { Layout.fillWidth: true }
                GcsButton { text: "取消"; onClicked: confirm.close() }
                GcsButton { primary: true; text: "确认发送"; enabled: confirm.valid; onClicked: if (station.apply(confirm.action,confirm.args,password.text)) confirm.close() }
            }
        }
        onClosed: password.clear()
    }
    Settings {
        id: prefs
        category: "visual"
        property string paletteName: "cloud"
        property bool collapsed: false
    }
    function selectTheme(key) { prefs.paletteName=key; Theme.apply(key) }
    Component.onCompleted: Theme.apply(prefs.paletteName)
    TitleBar {
        id: caption
        objectName: "appCaption"
        host: shell
        width: parent.width
        z: 3
    }
    WorkspaceBar {
        id: workspaceBar
        objectName: "workspaceBar"
        host: shell
        anchors.top: caption.bottom
        width: parent.width
        onToggleNavigation: {
            if (shell.compactWindow) shell.menuOpen=!shell.menuOpen
            else prefs.collapsed=!prefs.collapsed
        }
    }
    SessionBar {
        id: footerBar
        width: parent.width
        anchors.bottom: parent.bottom
    }
    WindowFrame { host: shell }
    MouseArea {
        visible: shell.menuOpen
        z: 1
        anchors.top: workspaceBar.bottom; anchors.bottom: footerBar.top
        anchors.left: navigation.right; anchors.right: parent.right
        onClicked: shell.menuOpen=false
        onWheel: wheel=>wheel.accepted=true
    }
    Rectangle {
        objectName: "navigationAccent"
        anchors.top: workspaceBar.top; anchors.bottom: footerBar.top
        x: 1; width: 3; z: 3; color: Theme.value
    }
    Rectangle {
        id: navigation
        z: 2
        anchors.top: workspaceBar.bottom; anchors.bottom: footerBar.top
        width: shell.menuWidth; color: Theme.panel
        MouseArea { anchors.fill: parent; enabled: shell.menuOpen; onWheel: wheel=>wheel.accepted=true }
        Rectangle { anchors.right: parent.right; height: parent.height; width: 1; color: Theme.border }
        Column {
            width: parent.width-20; x: 11; y: 10; spacing: 2
            Repeater {
                model: shell.pages
                delegate: AbstractButton {
                    id: nav
                    required property int index
                    required property string modelData
                    readonly property bool chosen: shell.page===index
                    width: parent.width; height: 36
                    onClicked: { shell.menuOpen=false; shell.page=index }
                    Accessible.name: modelData
                    ToolTip.visible: hovered && shell.narrow
                    ToolTip.text: modelData
                    hoverEnabled: true
                    background: Rectangle {
                        color: nav.chosen?Theme.navSelectionFill():"transparent"
                        radius: Theme.radiusSm
                        border.color: nav.visualFocus ? Theme.accent : nav.chosen && Theme.light ? Qt.alpha(Theme.accent,.28) : "transparent"
                    }
                    contentItem: RowLayout {
                        spacing: 8
                        GcsIcon {
                            Layout.leftMargin: shell.narrow?17:14
                            Layout.preferredWidth: 16; Layout.preferredHeight: 16
                            name: shell.symbols[nav.index]
                            color: nav.chosen?shell.blue:nav.hovered?Theme.text:Theme.muted
                        }
                        Txt { visible: !shell.narrow; text: nav.modelData; color: nav.chosen && Theme.light?shell.blue:Theme.text; strong: nav.chosen }
                        Item { Layout.fillWidth: true }
                    }
                    HoverHandler { cursorShape: Qt.PointingHandCursor }
                }
            }
        }
    }
    Item {
        anchors.top: workspaceBar.bottom; anchors.bottom: footerBar.top
        anchors.left: parent.left; anchors.leftMargin: shell.rail+shell.gap
        anchors.right: parent.right; anchors.rightMargin: shell.gap
        anchors.topMargin: shell.shortScreen?8:16
        anchors.bottomMargin: shell.shortScreen?8:16
        Flickable {
            id: scroll
            objectName: "pageScroll"
            anchors.fill: parent
            clip: true; boundsBehavior: Flickable.StopAtBounds
            contentWidth: width; contentHeight: Math.max(height,loader.item?loader.item.implicitHeight:0)
            interactive: contentHeight > height
            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
            Item {
                id: loader
                objectName: "pageLoader"
                width: scroll.width; height: scroll.contentHeight
                readonly property var current: pageList.count===6 ? pageList.itemAt(shell.page) : null
                readonly property var item: current ? current.item : null
                readonly property int status: current ? current.status : Loader.Null
                onCurrentChanged: scroll.contentY=0
                Repeater {
                    id: pageList
                    model: ["Overview.qml","Antenna.qml","Modem.qml","Calibration.qml","Logs.qml","Setup.qml"]
                    Loader {
                        id: pageView
                        required property int index
                        required property string modelData
                        readonly property bool devicePage: index>=1 && index<=3
                        property bool keep: false
                        property bool resetting: false
                        anchors.fill: parent
                        visible: shell.page===index
                        active: !resetting && (shell.page===index || keep)
                        source: modelData
                        onLoaded: keep=devicePage
                        Connections {
                            target: station
                            function onSessionReset() {
                                if (!pageView.devicePage) return
                                pageView.resetting=true
                                pageView.keep=false
                                pageView.resetting=false
                            }
                        }
                    }
                }
            }
        }
    }
    Connections {
        target: station
        function onSessionReset() { confirm.close() }
        function onMessage(text,error) { notices.push(text,error) }
    }
    NoticeStack {
        id: notices
        parent: confirm.visible ? Overlay.overlay : shell.contentItem
        z: 200
        y: caption.height+4
        width: Math.min(460,workspaceBar.feedbackRight-workspaceBar.feedbackLeft)
        x: Math.max(workspaceBar.feedbackLeft,Math.min((shell.width-width)/2,workspaceBar.feedbackRight-width))
    }
}
