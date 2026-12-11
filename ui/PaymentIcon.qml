import QtQuick
import AutoConfigUi

Canvas {
    id: icon
    required property int method
    property color stroke: Theme.accent
    implicitWidth: 25
    implicitHeight: 25

    onMethodChanged: requestPaint()
    onStrokeChanged: requestPaint()
    onPaint: {
        const pen = getContext("2d")
        pen.clearRect(0, 0, width, height)
        pen.save()
        pen.scale(width / 24, height / 24)
        pen.strokeStyle = stroke
        pen.lineWidth = 1.4
        pen.lineCap = "round"
        pen.lineJoin = "round"
        pen.beginPath()
        if (method === 0) {
            pen.rect(3, 6, 18, 12)
            pen.moveTo(3, 10)
            pen.lineTo(21, 10)
            pen.moveTo(7, 14)
            pen.lineTo(11, 14)
        } else if (method === 1) {
            pen.rect(4, 6, 16, 14)
            pen.moveTo(4, 10)
            pen.lineTo(20, 10)
            pen.moveTo(8, 3)
            pen.lineTo(8, 8)
            pen.moveTo(16, 3)
            pen.lineTo(16, 8)
            pen.moveTo(8, 15)
            pen.lineTo(16, 15)
        } else {
            pen.moveTo(3, 8)
            pen.lineTo(12, 4)
            pen.lineTo(21, 8)
            pen.closePath()
            for (let x = 6; x <= 18; x += 6) {
                pen.moveTo(x, 10)
                pen.lineTo(x, 17)
            }
            pen.moveTo(3, 20)
            pen.lineTo(21, 20)
        }
        pen.stroke()
        pen.restore()
    }
}
