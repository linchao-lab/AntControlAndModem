import QtQuick
import "."

Item {
    id: root
    implicitWidth: 40
    implicitHeight: 40

    Image {
        anchors.fill: parent
        source: Theme.light
                ? "assets/company-logo-on-light.png"
                : "assets/company-logo.png"
        fillMode: Image.PreserveAspectFit
        smooth: true
        mipmap: true
        asynchronous: false
        sourceSize.width: 80
        sourceSize.height: 80
    }
}
