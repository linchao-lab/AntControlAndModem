import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

Canvas {
    id: dial
    property real azimuth: Number(shell.d.az??0)
    property real elevation: Number(shell.d.el??0)
    property bool valid: shell.onlineA
    onAzimuthChanged: requestPaint()
    onElevationChanged: requestPaint()
    onValidChanged: requestPaint()
    Connections { target: Theme; function onThemeIdChanged() { dial.requestPaint() } }
    onPaint: {
        let c=getContext("2d"), pi=Math.PI, rad=pi/180
        const size=Math.min(width,height)
        const r=Math.min(size*.409,size/2-25)
        if (r<=0) return
        c.reset()
        c.translate(width/2,height/2)
        function arc(radius,color,w,a=0,b=2*pi) {
            c.beginPath(); c.arc(0,0,radius,a,b); c.strokeStyle=color; c.lineWidth=w; c.stroke()
        }
        function line(x,y,X,Y,color,w) {
            c.beginPath(); c.moveTo(x,y); c.lineTo(X,Y); c.strokeStyle=color; c.lineWidth=w; c.stroke()
        }
        c.fillStyle=Theme.input
        c.beginPath(); c.arc(0,0,r,0,2*pi); c.fill()
        for(let i=0;i<12;i++) {
            c.rotate(pi/6)
            line(0,0,0,-r,Qt.alpha(Theme.borderHi,.46),1)
        }
        for(let j=1;j<=3;j++) arc(r*j/3,j===3?Theme.borderHi:Qt.alpha(Theme.borderHi,.65),1)
        for(let t=0;t<120;t++) {
            line(0,-r,0,-r+(t%5===0?8:4),t%5===0?Theme.muted:Theme.borderHi,1.2)
            c.rotate(pi/60)
        }
        c.textAlign="center"; c.textBaseline="middle"
        for(let k=0;k<8;k++) {
            c.font=k%2===0?"bold 14px Consolas":"12px Consolas"
            c.fillStyle=k===0?shell.blue:Theme.muted
            c.fillText(["N","45°","E","135°","S","225°","W","315°"][k],Math.sin(k*pi/4)*(r+15),-Math.cos(k*pi/4)*(r+15))
        }
        c.font="11px Consolas"; c.fillStyle=Theme.muted; c.textAlign="left"
        c.fillText("30°",5,-r*2/3+9); c.fillText("60°",5,-r/3+9)
        if (!valid) return
        c.rotate(azimuth*rad)
        let g=c.createLinearGradient(0,0,0,-r)
        g.addColorStop(0,Qt.alpha(shell.blue,.05)); g.addColorStop(1,Qt.alpha(shell.blue,.35))
        c.beginPath(); c.moveTo(0,0); c.arc(0,0,r,-pi/2-.265,-pi/2+.265); c.closePath()
        c.fillStyle=g; c.fill()
        arc(r,shell.blue,3,-pi/2-.265,-pi/2+.265)
        line(0,0,0,-r,shell.blue,2)
        c.beginPath(); c.moveTo(0,-r-6); c.lineTo(5,-r+5); c.lineTo(-5,-r+5); c.closePath(); c.fillStyle=shell.blue; c.fill()
        arc(3.5,Theme.text,2)
        c.translate(0,-r*Math.max(0,Math.min(1,1-elevation/90)))
        arc(10,Qt.alpha(shell.teal,.35),5)
        c.fillStyle=shell.teal; c.beginPath(); c.arc(0,0,6,0,2*pi); c.fill()
        arc(6,Theme.card,2)
    }
}
