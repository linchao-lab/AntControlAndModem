import QtQuick
import "."

Item {
    id: root
    property string name: "cmd"
    property color color: Theme.accent
    implicitWidth: 16
    implicitHeight: 16

    Canvas {
        id: c
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d")
            var s = Math.min(width, height)
            ctx.reset()
            ctx.clearRect(0, 0, width, height)
            ctx.strokeStyle = root.color
            ctx.fillStyle = root.color
            ctx.lineWidth = Math.max(1.2, s / 12)
            ctx.lineCap = "round"
            ctx.lineJoin = "round"
            ctx.translate((width - s) / 2, (height - s) / 2)
            var n = root.name
            function m(x, y) { ctx.moveTo(x * s, y * s) }
            function l(x, y) { ctx.lineTo(x * s, y * s) }
            function circ(x, y, r, fill) {
                ctx.beginPath()
                ctx.arc(x * s, y * s, r * s, 0, Math.PI * 2)
                if (fill) ctx.fill(); else ctx.stroke()
            }
            if (n === "plug" || n === "unplug") {
                ctx.beginPath(); m(0.32, 0.22); l(0.32, 0.42); m(0.68, 0.22); l(0.68, 0.42); ctx.stroke()
                ctx.beginPath(); m(0.22, 0.42); l(0.78, 0.42); l(0.78, 0.62); l(0.50, 0.82); l(0.22, 0.62); ctx.closePath(); ctx.stroke()
                if (n === "unplug") { ctx.beginPath(); m(0.28, 0.28); l(0.72, 0.72); ctx.stroke() }
            } else if (n === "info") {
                circ(0.5, 0.5, 0.36, false)
                ctx.beginPath(); m(0.5, 0.42); l(0.5, 0.68); ctx.stroke()
                circ(0.5, 0.30, 0.05, true)
            } else if (n === "refresh") {
                ctx.beginPath(); ctx.arc(0.5 * s, 0.5 * s, 0.32 * s, 0.4, Math.PI * 1.6); ctx.stroke()
                ctx.beginPath(); m(0.72, 0.22); l(0.78, 0.42); l(0.58, 0.40); ctx.stroke()
            } else if (n === "search") {
                circ(0.42, 0.42, 0.24, false)
                ctx.beginPath(); m(0.60, 0.60); l(0.82, 0.82); ctx.stroke()
            } else if (n === "send") {
                ctx.beginPath(); m(0.18, 0.50); l(0.82, 0.22); l(0.52, 0.50); l(0.82, 0.78); ctx.closePath(); ctx.stroke()
            } else if (n === "pause") {
                ctx.fillRect(0.28 * s, 0.22 * s, 0.14 * s, 0.56 * s)
                ctx.fillRect(0.58 * s, 0.22 * s, 0.14 * s, 0.56 * s)
            } else if (n === "play") {
                ctx.beginPath(); m(0.32, 0.20); l(0.80, 0.50); l(0.32, 0.80); ctx.closePath(); ctx.fill()
            } else if (n === "stop") {
                ctx.fillRect(0.26 * s, 0.26 * s, 0.48 * s, 0.48 * s)
            } else if (n === "remove") {
                ctx.beginPath(); m(0.38, 0.26); l(0.42, 0.34); l(0.58, 0.34); l(0.62, 0.26); ctx.stroke()
                ctx.beginPath(); m(0.28, 0.34); l(0.72, 0.34); ctx.stroke()
                ctx.strokeRect(0.32 * s, 0.38 * s, 0.36 * s, 0.44 * s)
                ctx.beginPath(); m(0.42, 0.44); l(0.42, 0.74); m(0.50, 0.44); l(0.50, 0.74); m(0.58, 0.44); l(0.58, 0.74); ctx.stroke()
            } else if (n === "clear") {
                circ(0.5, 0.5, 0.36, false)
                ctx.beginPath(); m(0.34, 0.34); l(0.66, 0.66); m(0.66, 0.34); l(0.34, 0.66); ctx.stroke()
            } else if (n === "winmin") {
                ctx.beginPath(); m(0.22, 0.50); l(0.78, 0.50); ctx.stroke()
            } else if (n === "winmax") {
                ctx.strokeRect(0.26 * s, 0.26 * s, 0.48 * s, 0.48 * s)
            } else if (n === "winrestore") {
                ctx.beginPath(); m(0.36, 0.30); l(0.74, 0.30); l(0.74, 0.68); ctx.stroke()
                ctx.strokeRect(0.26 * s, 0.34 * s, 0.40 * s, 0.40 * s)
            } else if (n === "close") {
                ctx.beginPath(); m(0.26, 0.26); l(0.74, 0.74); m(0.74, 0.26); l(0.26, 0.74); ctx.stroke()
            } else if (n === "save") {
                ctx.beginPath(); m(0.22, 0.22); l(0.70, 0.22); l(0.78, 0.32); l(0.78, 0.78); l(0.22, 0.78); ctx.closePath(); ctx.stroke()
                ctx.strokeRect(0.34 * s, 0.22 * s, 0.28 * s, 0.16 * s)
            } else if (n === "folder") {
                ctx.beginPath(); m(0.16, 0.34); l(0.16, 0.78); l(0.84, 0.78); l(0.84, 0.40); l(0.48, 0.40); l(0.40, 0.28); l(0.16, 0.28); ctx.closePath(); ctx.stroke()
            } else if (n === "record") {
                circ(0.5, 0.5, 0.22, true)
                circ(0.5, 0.5, 0.36, false)
            } else if (n === "upload") {
                ctx.beginPath(); m(0.50, 0.72); l(0.50, 0.28); m(0.32, 0.44); l(0.50, 0.24); l(0.68, 0.44); ctx.stroke()
                ctx.beginPath(); m(0.22, 0.78); l(0.78, 0.78); ctx.stroke()
            } else if (n === "download") {
                ctx.beginPath(); m(0.50, 0.22); l(0.50, 0.66); m(0.32, 0.50); l(0.50, 0.70); l(0.68, 0.50); ctx.stroke()
                ctx.beginPath(); m(0.22, 0.78); l(0.78, 0.78); ctx.stroke()
            } else if (n === "calc") {
                ctx.strokeRect(0.22 * s, 0.18 * s, 0.56 * s, 0.64 * s)
                ctx.beginPath(); m(0.34, 0.34); l(0.66, 0.34); m(0.34, 0.50); l(0.66, 0.50); m(0.34, 0.66); l(0.66, 0.66); ctx.stroke()
            } else if (n === "target") {
                circ(0.5, 0.5, 0.34, false); circ(0.5, 0.5, 0.16, false)
                ctx.beginPath(); m(0.5, 0.10); l(0.5, 0.30); m(0.5, 0.70); l(0.5, 0.90); m(0.10, 0.5); l(0.30, 0.5); m(0.70, 0.5); l(0.90, 0.5); ctx.stroke()
            } else if (n === "power") {
                ctx.beginPath(); ctx.arc(0.5 * s, 0.54 * s, 0.28 * s, 1.25, Math.PI * 2 - 1.25); ctx.stroke()
                ctx.beginPath(); m(0.5, 0.18); l(0.5, 0.48); ctx.stroke()
            } else if (n === "debug") {
                circ(0.5, 0.52, 0.22, false)
                ctx.beginPath(); m(0.28, 0.28); l(0.40, 0.40); m(0.72, 0.28); l(0.60, 0.40); m(0.22, 0.52); l(0.38, 0.52); m(0.78, 0.52); l(0.62, 0.52); ctx.stroke()
            } else if (n === "volt") {
                ctx.beginPath(); m(0.58, 0.16); l(0.34, 0.50); l(0.52, 0.50); l(0.40, 0.84); l(0.70, 0.42); l(0.50, 0.42); ctx.closePath(); ctx.fill()
            } else if (n === "wave") {
                ctx.beginPath(); m(0.12, 0.50); ctx.quadraticCurveTo(0.28 * s, 0.18 * s, 0.44 * s, 0.50 * s); ctx.quadraticCurveTo(0.60 * s, 0.82 * s, 0.76 * s, 0.50 * s); ctx.quadraticCurveTo(0.86 * s, 0.32 * s, 0.90 * s, 0.42 * s); ctx.stroke()
            } else if (n === "filter") {
                ctx.beginPath(); m(0.20, 0.22); l(0.80, 0.22); l(0.58, 0.52); l(0.58, 0.78); l(0.42, 0.78); l(0.42, 0.52); ctx.closePath(); ctx.stroke()
            } else if (n === "loc") {
                ctx.beginPath(); m(0.50, 0.84); l(0.22, 0.42); ctx.arc(0.50 * s, 0.38 * s, 0.28 * s, Math.PI * 0.85, Math.PI * 0.15, true); ctx.closePath(); ctx.stroke()
                circ(0.5, 0.36, 0.10, false)
            } else if (n === "serial") {
                ctx.beginPath(); m(0.22, 0.50); l(0.50, 0.50); m(0.50, 0.28); l(0.50, 0.72); m(0.50, 0.28); l(0.78, 0.28); m(0.50, 0.50); l(0.78, 0.50); m(0.50, 0.72); l(0.78, 0.72); ctx.stroke()
            } else if (n === "net") {
                circ(0.5, 0.5, 0.34, false)
                ctx.save()
                ctx.translate(0.5 * s, 0.5 * s)
                ctx.scale(0.52, 1)
                ctx.beginPath()
                ctx.arc(0, 0, 0.34 * s, 0, Math.PI * 2)
                ctx.restore()
                ctx.stroke()
                ctx.beginPath(); m(0.18, 0.50); l(0.82, 0.50); ctx.stroke()
            } else if (n === "thermo") {
                ctx.beginPath(); m(0.50, 0.18); l(0.50, 0.58); ctx.stroke()
                circ(0.5, 0.68, 0.14, true)
                ctx.strokeRect(0.42 * s, 0.16 * s, 0.16 * s, 0.46 * s)
            } else if (n === "hex") {
                ctx.beginPath(); m(0.22, 0.62); l(0.34, 0.30); l(0.46, 0.62); m(0.26, 0.50); l(0.42, 0.50); m(0.56, 0.30); l(0.56, 0.62); m(0.56, 0.30); l(0.78, 0.30); ctx.stroke()
            } else if (n === "freq") {
                ctx.beginPath(); m(0.16, 0.70); l(0.16, 0.30); l(0.40, 0.30); l(0.40, 0.70); l(0.64, 0.70); l(0.64, 0.22); l(0.86, 0.22); ctx.stroke()
            } else if (n === "compass") {
                ctx.beginPath(); m(0.50, 0.14); l(0.58, 0.50); l(0.50, 0.86); l(0.42, 0.50); ctx.closePath(); ctx.stroke()
                ctx.beginPath(); m(0.14, 0.50); l(0.86, 0.50); ctx.stroke()
            } else if (n === "satellite") {
                ctx.strokeRect(0.38 * s, 0.38 * s, 0.24 * s, 0.24 * s)
                ctx.beginPath(); m(0.16, 0.42); l(0.38, 0.46); m(0.62, 0.54); l(0.84, 0.58); m(0.16, 0.58); l(0.38, 0.54); m(0.62, 0.46); l(0.84, 0.42); ctx.stroke()
            } else if (n === "theme") {
                circ(0.5, 0.5, 0.34, false)
                ctx.beginPath(); ctx.arc(0.5 * s, 0.5 * s, 0.34 * s, -Math.PI / 2, Math.PI / 2); ctx.closePath(); ctx.fill()
            } else if (n === "palette") {
                ctx.save()
                ctx.translate(0.48 * s, 0.48 * s)
                ctx.scale(1.08, 0.90)
                ctx.beginPath()
                ctx.arc(0, 0, 0.36 * s, 0, Math.PI * 2)
                ctx.restore()
                ctx.stroke()
                circ(0.28, 0.70, 0.09, false)
                function blob(x, y, col) {
                    ctx.fillStyle = col
                    ctx.beginPath()
                    ctx.arc(x * s, y * s, 0.085 * s, 0, Math.PI * 2)
                    ctx.fill()
                }
                blob(0.38, 0.34, Theme.warn)
                blob(0.60, 0.30, Theme.value)
                blob(0.70, 0.52, Theme.accent)
                blob(0.48, 0.56, Theme.danger)
                ctx.fillStyle = root.color
            } else if (n === "clock") {
                circ(0.5, 0.5, 0.36, false)
                ctx.beginPath(); m(0.50, 0.50); l(0.50, 0.30); m(0.50, 0.50); l(0.68, 0.58); ctx.stroke()
            } else if (n === "hash") {
                ctx.beginPath(); m(0.32, 0.22); l(0.24, 0.78); m(0.70, 0.22); l(0.62, 0.78); m(0.18, 0.38); l(0.82, 0.38); m(0.18, 0.62); l(0.82, 0.62); ctx.stroke()
            } else if (n === "settings") {
                circ(0.5, 0.5, 0.14, false)
                ctx.beginPath()
                for (var i = 0; i < 6; ++i) {
                    var a = i * Math.PI / 3
                    m(0.5 + Math.cos(a) * 0.22, 0.5 + Math.sin(a) * 0.22)
                    l(0.5 + Math.cos(a) * 0.36, 0.5 + Math.sin(a) * 0.36)
                }
                ctx.stroke()
            } else if (n === "antenna") {
                ctx.beginPath(); m(0.50, 0.82); l(0.50, 0.42); m(0.50, 0.42); l(0.22, 0.22); m(0.50, 0.42); l(0.78, 0.22); ctx.stroke()
                circ(0.5, 0.82, 0.08, true)
            } else if (n === "horizon") {
                circ(0.5, 0.5, 0.36, false)
                ctx.beginPath(); m(0.16, 0.50); l(0.84, 0.50); ctx.stroke()
                ctx.beginPath(); ctx.arc(0.5 * s, 0.5 * s, 0.36 * s, 0, Math.PI); ctx.fill()
            } else if (n === "list") {
                ctx.beginPath(); m(0.22, 0.28); l(0.78, 0.28); m(0.22, 0.50); l(0.78, 0.50); m(0.22, 0.72); l(0.78, 0.72); ctx.stroke()
            } else if (n === "terminal") {
                ctx.strokeRect(0.16 * s, 0.22 * s, 0.68 * s, 0.56 * s)
                ctx.beginPath(); m(0.28, 0.40); l(0.42, 0.50); l(0.28, 0.60); m(0.48, 0.64); l(0.70, 0.64); ctx.stroke()
            } else if (n === "chart") {
                ctx.beginPath(); m(0.22, 0.72); l(0.22, 0.28); m(0.22, 0.72); l(0.82, 0.72); m(0.34, 0.58); l(0.34, 0.72); m(0.50, 0.42); l(0.50, 0.72); m(0.66, 0.30); l(0.66, 0.72); ctx.stroke()
            } else if (n === "points") {
                circ(0.28, 0.62, 0.10, true); circ(0.72, 0.32, 0.10, true)
                ctx.beginPath(); m(0.36, 0.56); l(0.64, 0.38); ctx.stroke()
            } else if (n === "product") {
                ctx.strokeRect(0.22 * s, 0.38 * s, 0.56 * s, 0.40 * s)
                ctx.beginPath(); m(0.22, 0.38); l(0.50, 0.18); l(0.78, 0.38); ctx.stroke()
            } else if (n === "lock") {
                ctx.strokeRect(0.28 * s, 0.46 * s, 0.44 * s, 0.34 * s)
                ctx.beginPath(); ctx.arc(0.5 * s, 0.46 * s, 0.16 * s, Math.PI, 0); ctx.stroke()
            } else if (n === "check") {
                ctx.beginPath(); m(0.22, 0.52); l(0.42, 0.72); l(0.80, 0.28); ctx.stroke()
            } else if (n === "chevron") {
                ctx.beginPath(); m(0.26, 0.38); l(0.50, 0.62); l(0.74, 0.38); ctx.stroke()
            } else if (n === "up") {
                ctx.beginPath(); m(0.50, 0.82); l(0.50, 0.22); m(0.28, 0.42); l(0.50, 0.16); l(0.72, 0.42); ctx.stroke()
            } else if (n === "down") {
                ctx.beginPath(); m(0.50, 0.18); l(0.50, 0.78); m(0.28, 0.58); l(0.50, 0.84); l(0.72, 0.58); ctx.stroke()
            } else if (n === "mid") {
                ctx.beginPath(); m(0.16, 0.50); l(0.84, 0.50); m(0.50, 0.32); l(0.50, 0.68); ctx.stroke()
            } else if (n === "extend") {
                ctx.beginPath()
                m(0.50, 0.20); l(0.50, 0.80)
                m(0.30, 0.36); l(0.50, 0.16); l(0.70, 0.36)
                m(0.30, 0.64); l(0.50, 0.84); l(0.70, 0.64)
                ctx.stroke()
            } else if (n === "warn" || n === "alert-triangle") {
                ctx.beginPath()
                m(0.5, 0.16)
                l(0.84, 0.80)
                l(0.16, 0.80)
                ctx.closePath()
                ctx.stroke()
                ctx.beginPath()
                m(0.5, 0.36)
                l(0.5, 0.58)
                ctx.stroke()
                circ(0.5, 0.68, 0.045, true)
            } else if (n === "edit") {
                // 铅笔
                ctx.beginPath()
                m(0.688, 0.146); l(0.812, 0.271); l(0.292, 0.792); l(0.125, 0.833); l(0.167, 0.667)
                ctx.closePath(); ctx.stroke()
                ctx.beginPath(); m(0.50, 0.833); l(0.875, 0.833); ctx.stroke()
            } else if (n === "enter") {
                // 门 + 进入箭头
                ctx.beginPath(); m(0.625, 0.125); l(0.79, 0.125); l(0.79, 0.875); l(0.625, 0.875); ctx.stroke()
                ctx.beginPath(); m(0.417, 0.708); l(0.625, 0.50); l(0.417, 0.292); ctx.stroke()
                ctx.beginPath(); m(0.625, 0.50); l(0.125, 0.50); ctx.stroke()
            } else if (n === "home") {
                ctx.beginPath()
                m(0.5, 0.14)
                l(0.84, 0.40)
                l(0.84, 0.84)
                l(0.16, 0.84)
                l(0.16, 0.40)
                ctx.closePath()
                ctx.stroke()
                ctx.beginPath()
                m(0.40, 0.84)
                l(0.40, 0.56)
                l(0.60, 0.56)
                l(0.60, 0.84)
                ctx.stroke()
            } else if (n === "cmd") {
                ctx.beginPath(); m(0.26, 0.32); l(0.46, 0.50); l(0.26, 0.68); m(0.50, 0.70); l(0.76, 0.70); ctx.stroke()
            } else {
                circ(0.5, 0.5, 0.16, true)
            }
        }
        Connections {
            target: Theme
            function onThemeIdChanged() { c.requestPaint() }
        }
        onWidthChanged: requestPaint()
        onHeightChanged: requestPaint()
        onVisibleChanged: if (visible) requestPaint()
        onAvailableChanged: if (available) Qt.callLater(c.requestPaint)
    }
    onNameChanged: c.requestPaint()
    onColorChanged: c.requestPaint()
}
