pragma Singleton
import QtQuick

QtObject {
    id: root

    property string themeId: "cloud"
    readonly property int fastAnimMs: 100
    readonly property int uiAnimMs: 100

    readonly property var ids: ["ocean", "graphite", "cloud", "celadon"]
    readonly property var names: ["深海蓝", "石墨橙", "云雾白", "青瓷绿"]
    readonly property var current: table[themeId]
    readonly property color bg: current.bg
    readonly property color panel: current.panel
    readonly property color panelHi: current.panelHi
    readonly property color card: current.card
    readonly property color input: current.input
    readonly property color border: current.border
    readonly property color borderHi: current.borderHi
    readonly property color accent: current.accent
    readonly property color accentHi: current.accentHi
    readonly property color accentDim: current.accentDim
    readonly property color text: current.text
    readonly property color muted: current.muted
    readonly property color faint: current.faint
    readonly property color value: current.value
    readonly property color warn: current.warn
    readonly property color danger: current.danger
    readonly property color accentText: current.accentText
    readonly property color linkOk: current.linkOk
    readonly property color linkOkStrong: current.linkOkStrong
    readonly property color businessSeries: themeId==="celadon" ? "#684DA5" : linkOk
    readonly property bool light: current.light

    function linkOkFill(alpha) {
        return Qt.rgba(linkOk.r, linkOk.g, linkOk.b, alpha)
    }

    readonly property int radius: 8
    readonly property int radiusSm: 6
    readonly property int headerH: 48
    readonly property int navW: 176
    /** 顶栏内容区左右边距；品牌面板宽度与侧栏同为 navW */
    readonly property int shellMargin: 12
    readonly property int headerBrandW: navW
    readonly property int statusH: 32
    readonly property int controlH: 30
    readonly property int compactH: 28
    readonly property int actionH: 32
    readonly property int pagePad: 16
    readonly property string fontUi: "Microsoft YaHei UI"
    readonly property string fontMono: "Consolas"
    readonly property var fontUiFamilies: ["Microsoft YaHei UI", "Microsoft YaHei", "Noto Sans CJK SC", "Source Han Sans SC"]
    readonly property var fontMonoFamilies: ["Consolas", "Sarasa Mono SC", "Noto Sans Mono CJK SC", "monospace"]

    readonly property int fsTitle: 15
    readonly property int fsBody: 14
    readonly property int fsLabel: 13
    readonly property int fsCaption: 12
    readonly property int fsData: 26
    readonly property int fsDataSm: 24
    /** 与 fsData(Sm) 同格展示的中文状态/枚举，略小以接近等宽数字视觉高度 */
    readonly property int fsDataText: 19
    readonly property int fsDataTextSm: 18
    readonly property int fsCode: 13
    readonly property int fontWeightTitle: Font.DemiBold
    readonly property int fontWeightBody: Font.Normal
    readonly property int fontWeightData: Font.Medium

    readonly property var table: ({
        "ocean": {
            bg: "#091422", panel: "#101F31", panelHi: "#203A55", card: "#14273C",
            input: "#0B192A", border: "#304963", borderHi: "#587B99", accent: "#56B8FF",
            accentHi: "#82CCFF", accentDim: "#1D4265", text: "#EBF5FF", muted: "#ACC5DA",
            faint: "#809AAF", value: "#77CBFF", warn: "#FFC36D", danger: "#FF8589",
            accentText: "#071A2C", linkOk: "#4CDEB2", linkOkStrong: "#24C694", light: false
        },
        "graphite": {
            bg: "#131415", panel: "#1D1E20", panelHi: "#37383A", card: "#252628",
            input: "#18191B", border: "#414246", borderHi: "#737579", accent: "#FFA452",
            accentHi: "#FFB879", accentDim: "#503724", text: "#F8F4ED", muted: "#C5C2BE",
            faint: "#999794", value: "#FFBA76", warn: "#F4D66D", danger: "#FF858D",
            accentText: "#261606", linkOk: "#63D7AD", linkOkStrong: "#42BE91", light: false
        },
        "cloud": {
            bg: "#F0F3F8", panel: "#E6ECF5", panelHi: "#F5F8FF", card: "#FFFFFF",
            input: "#F7F9FD", border: "#C7D1E0", borderHi: "#8096B2", accent: "#2159CC",
            accentHi: "#1649B6", accentDim: "#D5E4FF", text: "#182941", muted: "#445872",
            faint: "#60718A", value: "#174CB3", warn: "#8A5200", danger: "#BC2B42",
            accentText: "#FFFFFF", linkOk: "#087457", linkOkStrong: "#066347", light: true
        },
        "celadon": {
            bg: "#E8F0EB", panel: "#DCEAE4", panelHi: "#EFF7F1", card: "#F9FCF8",
            input: "#EFF5EF", border: "#B8CEC4", borderHi: "#6C9186", accent: "#006D66",
            accentHi: "#005D57", accentDim: "#C4E5DA", text: "#16312E", muted: "#405F59",
            faint: "#586E69", value: "#005F5A", warn: "#88510B", danger: "#B53639",
            accentText: "#FFFFFF", linkOk: "#386F2D", linkOkStrong: "#2F6228", light: true
        }
    })

    function displayName(id) {
        var i = ids.indexOf(normalize(id))
        return i >= 0 ? names[i] : names[0]
    }

    function normalize(key) {
        if (ids.includes(key)) return key
        const index = names.indexOf(key)
        if (index >= 0) return ids[index]
        // Preserve the previous light/dark preference on upgrade.
        if (["chart","极简高亮白","白昼海图","白昼海图色","测控日间版"].includes(key)) return "cloud"
        if (["polar","深空星尘银","深空战术银","深空银战术","深空暗黑战术","极昼银辉",
             "北欧霜夜","北欧霜青夜","测控寒区青"].includes(key)) return "graphite"
        return "ocean"
    }

    function controlIcon(label) {
        var t = String(label || "")
        if (!t.length)
            return ""
        if (t.indexOf("寻零") >= 0) return "search"
        if (t.indexOf("低位") >= 0 || t.indexOf("反") >= 0) return "down"
        if (t.indexOf("中位") >= 0) return "mid"
        if (t.indexOf("高位") >= 0 || t.indexOf("正") >= 0) return "up"
        if (t.indexOf("失能") >= 0) return "unplug"
        if (t.indexOf("使能") >= 0) return "power"
        if (t.indexOf("锚零") >= 0) return "home"
        if (t.indexOf("软限位关") >= 0) return "close"
        if (t.indexOf("软限位开") >= 0) return "lock"
        if (t.indexOf("微调") >= 0 || t.indexOf("只写偏置") >= 0) return "edit"
        if (t.indexOf("清障") >= 0) return "warn"
        if (t.indexOf("通信恢复") >= 0) return "play"
        if (t.indexOf("重配") >= 0 || t.indexOf("PDO") >= 0) return "settings"
        if (t.indexOf("水平稳瞄") >= 0) return "horizon"
        if (t.indexOf("偏置进入") >= 0) return "compass"
        if (t.indexOf("摇摆") >= 0) return "wave"
        if (t.indexOf("写入") >= 0) return "save"
        if (t.indexOf("定位") >= 0) return "target"
        if (t.indexOf("断开") >= 0) return "unplug"
        if (t.indexOf("连接") >= 0 || t.indexOf("一键") >= 0) return "plug"
        if (t.indexOf("关于") >= 0) return "info"
        if (t.indexOf("复位") >= 0) return "refresh"
        if (t.indexOf("ms") >= 0 || t.indexOf("秒表") >= 0 || t.indexOf("触发") >= 0) return "clock"
        if (t.indexOf("搜索") >= 0 || t.indexOf("探测") >= 0 || t.indexOf("查询") >= 0 || t.indexOf("寻星") >= 0) return "search"
        if (t.indexOf("添加") >= 0 || t.indexOf("手动") >= 0) return "plug"
        if (t.indexOf("取消") >= 0 || t === "关闭") return "close"
        if (t.indexOf("关闭") >= 0) return "power"
        if (t.indexOf("发送") >= 0) return "send"
        if (t.indexOf("暂停") >= 0) return "pause"
        if (t.indexOf("继续") >= 0 || t.indexOf("开始") >= 0) return "play"
        if (t.indexOf("停止") >= 0) return "stop"
        if (t.indexOf("移除") >= 0 || t.indexOf("删除") >= 0) return "remove"
        if (t.indexOf("清空") >= 0 || t.indexOf("清零") >= 0) return "clear"
        if (t.indexOf("保存") >= 0) return "save"
        if (t.indexOf("选择") >= 0 || t.indexOf("打开文件") >= 0 || t.indexOf("浏览") >= 0) return "folder"
        if (t.indexOf("录波") >= 0 || t.indexOf("记录") >= 0) return "record"
        if (t.indexOf("升级") >= 0 || t.indexOf("YModem") >= 0 || t.indexOf("发送文件") >= 0) return "upload"
        if (t.indexOf("接收") >= 0) return "download"
        if (t.indexOf("计算") >= 0) return "calc"
        if (t.indexOf("转到") >= 0 || t.indexOf("手动") >= 0) return "target"
        if (t.indexOf("读取") >= 0 || t.indexOf("读") >= 0) return "download"
        if (t.indexOf("设置") >= 0 || t.indexOf("设") >= 0) return "upload"
        if (t.indexOf("打开") >= 0) return "power"
        if (t.indexOf("调试") >= 0) return "debug"
        if (t.indexOf("功放") >= 0 || t.indexOf("电压") >= 0 || t.indexOf("10MHz") >= 0) return "volt"
        if (t.indexOf("增益") >= 0) return "wave"
        if (t.indexOf("滤波") >= 0) return "filter"
        if (t.indexOf("位置") >= 0 || t.indexOf("经度") >= 0 || t.indexOf("纬度") >= 0) return "loc"
        if (t.indexOf("端口") >= 0 || t.indexOf("波特") >= 0 || t.indexOf("COM") >= 0) return "serial"
        if (t.indexOf("IP") >= 0 || t.indexOf("网") >= 0 || t.indexOf("UDP") >= 0 || t.indexOf("TCP") >= 0) return "net"
        if (t.indexOf("串口") >= 0) return "serial"
        if (t.indexOf("温湿") >= 0) return "thermo"
        if (t.indexOf("Hex") >= 0 || t.indexOf("hex") >= 0) return "hex"
        if (t.indexOf("频率") >= 0 || t.indexOf("带宽") >= 0) return "freq"
        if (t.indexOf("方位") >= 0 || t.indexOf("俯仰") >= 0 || t.indexOf("航向") >= 0) return "compass"
        if (t.indexOf("星历") >= 0 || t.indexOf("卫星") >= 0 || t.indexOf("轨道") >= 0) return "satellite"
        if (t.indexOf("主题") >= 0) return "theme"
        if (t.indexOf("间隔") >= 0 || t.indexOf("定时") >= 0 || t.indexOf("轮询") >= 0) return "clock"
        if (t.indexOf("协议") >= 0) return "hash"
        if (t.indexOf("配置") >= 0 || t.indexOf("标定") >= 0) return "settings"
        if (t.indexOf("编辑") >= 0) return "edit"
        if (t.indexOf("进入") >= 0 || t.indexOf("登录") >= 0) return "enter"
        return "cmd"
    }

    /** 侧栏菜单选中行底色（浅色需与 panel 拉开对比） */
    function navSelectionFill() {
        return accentDim
    }

    /** 指标/等宽读数：深色用高对比正文色，浅色用主题 value 蓝 */
    function fieldText() {
        return light ? value : text
    }

    function apply(key) { themeId = normalize(key) }
}
