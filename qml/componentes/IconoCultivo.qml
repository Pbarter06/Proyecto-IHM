// Dibujo del cultivo (tomate o pimiento) hecho con Canvas, como IconoNav.
// En gris: el rojo y el verde se reservan para los estados (ISA-101).
import QtQuick

Canvas {
    id: icono
    property string cultivo: ""      // vale "Tomate" o "Tomate · floración"
    property color color: Estilo.texto2
    readonly property bool esTomate: cultivo.toLowerCase().indexOf("tomate") >= 0
    readonly property bool esPimiento: cultivo.toLowerCase().indexOf("pimiento") >= 0
    visible: esTomate || esPimiento
    implicitWidth: 40
    implicitHeight: 40
    onCultivoChanged: requestPaint()
    onColorChanged: requestPaint()

    onPaint: {
        var c = getContext("2d")
        c.reset()
        c.scale(width / 24, height / 24)
        c.strokeStyle = color
        c.lineWidth = 1.6
        c.lineCap = "round"
        c.lineJoin = "round"
        c.beginPath()
        if (esTomate) {
            // Fruto redondo y achatado
            c.moveTo(12, 7.5)
            c.bezierCurveTo(16, 5.5, 21.5, 8, 21.5, 13.5)
            c.bezierCurveTo(21.5, 18.5, 17.5, 21.5, 12, 21.5)
            c.bezierCurveTo(6.5, 21.5, 2.5, 18.5, 2.5, 13.5)
            c.bezierCurveTo(2.5, 8, 8, 5.5, 12, 7.5)
            // Rabito y hojas en estrella
            c.moveTo(12, 7.5); c.lineTo(12.5, 3)
            c.moveTo(12, 7.5); c.lineTo(7.5, 9.5)
            c.moveTo(12, 7.5); c.lineTo(16.5, 9.5)
            c.moveTo(12, 7.5); c.lineTo(12, 11.5)
        } else if (esPimiento) {
            // Fruto alargado con tres lóbulos abajo
            c.moveTo(12, 7.5)
            c.bezierCurveTo(8, 5.5, 4, 7, 4.5, 11.5)
            c.bezierCurveTo(4.8, 15, 5.5, 18, 6.5, 20)
            c.bezierCurveTo(7.5, 22, 9.5, 22, 10, 20.5)
            c.bezierCurveTo(10.8, 22.3, 13.2, 22.3, 14, 20.5)
            c.bezierCurveTo(14.5, 22, 16.5, 22, 17.5, 20)
            c.bezierCurveTo(18.5, 18, 19.2, 15, 19.5, 11.5)
            c.bezierCurveTo(20, 7, 16, 5.5, 12, 7.5)
            // Rabito curvo y surcos
            c.moveTo(12, 7.5); c.bezierCurveTo(12, 5, 12.5, 3.5, 15, 2.5)
            c.moveTo(9.5, 11); c.bezierCurveTo(9.2, 14, 9.5, 16, 10, 18)
            c.moveTo(14.5, 11); c.bezierCurveTo(14.8, 14, 14.5, 16, 14, 18)
        }
        c.stroke()
    }
}