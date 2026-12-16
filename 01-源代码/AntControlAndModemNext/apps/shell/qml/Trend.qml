import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Canvas {
    id: plot
    property int duration: 60
    Connections {
        target: station
        function onSampled() { plot.requestPaint() }
    }
    Connections { target: Theme; function onThemeIdChanged() { plot.requestPaint() } }
    onDurationChanged: requestPaint()
    onPaint: {
        let c=getContext("2d"), w=width-56, h=height-36, a=station.history.slice(-duration)
        if (w<1 || h<1) return
        c.reset()
        c.translate(35,10)
        let low=Infinity, high=-Infinity
        for (let pair of a) for(let x of pair) if(x!=null) { low=Math.min(x,low); high=Math.max(x,high) }
        if (!isFinite(low)) {
            c.strokeStyle=Qt.alpha(Theme.borderHi,.35)
            for (let j=0;j<=4;j++) {
                c.beginPath(); c.moveTo(0,h*j/4); c.lineTo(w,h*j/4); c.stroke()
            }
            return
        }
        let step=Math.max(1,Math.ceil((high-low+1)/4)), base=Math.floor((high+low-4*step)/2)
        if (base+4*step<high) base++
        c.font="12px Consolas"; c.textBaseline="middle"; c.textAlign="right"
        c.fillStyle=Theme.muted; c.lineWidth=1; c.strokeStyle=Qt.alpha(Theme.borderHi,.45)
        for(let j=0;j<=4;j++){
            let y=h*j/4
            c.fillText(String(base+step*(4-j)),-10,y)
            c.beginPath(); c.moveTo(0,y); c.lineTo(w,y); c.stroke()
        }
        c.textAlign="center"
        for(let k=0;k<=5;k++){
            c.fillText(k===5?"0s":"-"+Math.round(duration*(5-k)/5)+"s",w*k/5,h+18)
        }
        for (let m=0;m<2;m++) {
            let ink=m===0?shell.blue:Theme.businessSeries
            let gradient=c.createLinearGradient(0,0,0,h)
            gradient.addColorStop(0,Qt.alpha(ink,.24)); gradient.addColorStop(1,Qt.alpha(ink,.005))
            let open=false, firstX=0, x=0,y=0
            function finish() {
                if (!open) return
                c.lineWidth=2.1; c.strokeStyle=ink; c.stroke()
                c.lineTo(x,h); c.lineTo(firstX,h); c.closePath(); c.fillStyle=gradient; c.fill()
                open=false
            }
            for (let i=0;i<a.length;i++) {
                if (a[i][m]==null) {finish(); continue}
                x=(duration-a.length+i)*w/(duration-1)
                y=h*(1-(a[i][m]-base)/(4*step))
                if (!open) { c.beginPath(); c.moveTo(x,y); firstX=x; open=true }
                else c.lineTo(x,y)
            }
            if (open) {
                finish()
                c.beginPath(); c.arc(x,y,4,0,Math.PI*2); c.fillStyle=ink; c.fill()
            }
        }
    }
}
