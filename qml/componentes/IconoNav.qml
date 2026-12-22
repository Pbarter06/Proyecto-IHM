// Iconos de la barra de navegación dibujados con Canvas 
import QtQuick

Canvas {
    id: icono
    property string nombre: "panel"     // panel | alarmas | historicos | plantillas | salir
    property color color: Estilo.texto2
    implicitWidth: 28
    implicitHeight: 28
    onColorChanged: requestPaint()
    onNombreChanged: requestPaint()

    onPaint: {
        var c = getContext("2d")
        c.reset()
        c.scale(width / 24, height / 24)
        c.strokeStyle = color
        c.lineWidth = 2
        c.lineCap = "round"
        c.lineJoin = "round"
        c.beginPath()
        if (nombre === "panel") {
            c.moveTo(3, 11); c.lineTo(12, 3); c.lineTo(21, 11); c.lineTo(21, 21)
            c.lineTo(15, 21); c.lineTo(15, 15); c.lineTo(9, 15); c.lineTo(9, 21)
            c.lineTo(3, 21); c.closePath()
        } else if (nombre === "alarmas") {
            c.moveTo(6, 17); c.lineTo(6, 11); c.arc(12, 11, 6, Math.PI, 0, false)
            c.lineTo(18, 17); c.lineTo(20, 19); c.lineTo(4, 19); c.lineTo(6, 17)
            c.moveTo(10, 21); c.lineTo(14, 21)
        } else if (nombre === "historicos") {
            c.moveTo(3, 3); c.lineTo(3, 21); c.lineTo(21, 21)
            c.moveTo(7, 15); c.lineTo(11, 11); c.lineTo(14, 14); c.lineTo(20, 7)
        } else if (nombre === "salir") {
            c.moveTo(10, 3); c.lineTo(4, 3); c.lineTo(4, 21); c.lineTo(10, 21)
            c.moveTo(9, 12); c.lineTo(21, 12)
            c.moveTo(16, 7); c.lineTo(21, 12); c.lineTo(16, 17)
        } else {
            c.roundedRect(4, 3, 16, 18, 2, 2)
            c.moveTo(8, 8); c.lineTo(16, 8); c.moveTo(8, 12); c.lineTo(16, 12)
            c.moveTo(8, 16); c.lineTo(13, 16)
        }
        c.stroke()
    }
}