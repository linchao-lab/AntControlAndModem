import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "."

ColumnLayout {
    spacing: 12
    RowLayout {
        id: topRow
        readonly property real firstHeight: Math.max(calibration.implicitHeight, reference.implicitHeight)
        Layout.maximumHeight: implicitHeight + 32
        spacing: 12
        PanelGroup {
            Form {
                id: calibration
                embedded: true
                Layout.preferredHeight: topRow.firstHeight
                title: "天线标定"; icon: "antenna"; action: "cal"; protectedOp: true; readable: true
                readonly property bool singlePitch: shell.d.calCount===6
                fields: singlePitch ?
                    [["方位","cal0"],["俯仰","cal1"],["横滚 1","cal3"],["极化 1","cal4"],["横滚 2","cal5"],["极化 2","cal6"]] :
                    [["方位","cal0"],["俯仰 1","cal1"],["俯仰 2","cal2"],["横滚 1","cal3"],["极化 1","cal4"],["横滚 2","cal5"],["极化 2","cal6"]]
            }
            SectionDivider {}
            Form {
                secondary: true
                title: "惯导标定"; icon: "compass"; action: "imu"; protectedOp: true; readable: true
                fields: [["航向","imu0"],["俯仰","imu1"],["横滚","imu2"]]
            }
        }
        PanelGroup {
            Form {
                id: reference
                embedded: true
                Layout.preferredHeight: topRow.firstHeight
                units: ["MHz","°"]
                title: "参考星"; icon: "satellite"; action: "ref"; protectedOp: true; readable: true
                fields: [["卫星信标","ref0"],["卫星经度","ref1"],["极化方式","ref2",["水平","垂直","左旋","右旋"]],["符号率","ref3"],["模式","ref4",["信标","检波","DVB"]]]
            }
            SectionDivider {}
            Form {
                secondary: true
                title: "滤波设置"; icon: "filter"; action: "filter"; readable: true
                fields: [["方位","filter0"],["俯仰","filter1"],["横滚","filter2"],["极化","filter3"]]
            }
        }
    }
    PanelGroup {
        Layout.maximumHeight: implicitHeight + 16
        RowLayout {
            spacing: 0
            Form {
                embedded: true; cols: 1
                title: "设备信息"; icon: "info"; action: "identity"; protectedOp: true; readable: true
                fields: [["序列号","identity0"],["型号","identity1"]]
            }
            SectionDivider { vertical: true }
            Form {
                embedded: true; cols: 1
                title: "寻星门限"; icon: "wave"; action: "threshold"; readable: true
                fields: [["门限值","threshold0"]]
            }
            SectionDivider { vertical: true }
            Form {
                embedded: true; cols: 1; units: ["°","°"]
                title: "本地位置"; icon: "loc"; action: "location"
                fields: [["经度","lon"],["纬度","lat"]]
            }
        }
    }
    Item { Layout.fillHeight: true }
}
