// Icono de estado con FORMA distinta por estado (para daltonismo, Tema 2):
// círculo = normal, triángulo = aviso, octógono = crítica,
// cuadrado tachado = sin señal, círculo azul con mano = Manual, "A" = Automático.
import QtQuick

Canvas {
    id: icono
    property string estado: "normal"   // normal | aviso | alarma | sinDatos | manual | auto
    property bool invertido: false     // blanco sobre rojo (chip de alarma)
    implicitWidth: 22
    implicitHeight: 22
    onEstadoChanged: requestPaint()
    onInvertidoChanged: requestPaint()

    onPaint: {
        var c = getContext("2d")
        var s = width / 20
        c.reset()
        c.scale(s, s)
        c.lineCap = "round"
        c.lineJoin = "round"
        if (estado === "normal") {
            c.fillStyle = Estilo.normal
            c.beginPath(); c.arc(10, 10, 8, 0, 2 * Math.PI); c.fill()
            c.strokeStyle = "white"; c.lineWidth = 2.2
            c.beginPath(); c.moveTo(6, 10.5); c.lineTo(8.6, 13.1); c.lineTo(14, 7.6); c.stroke()
        } else if (estado === "aviso") {
            c.fillStyle = Estilo.aviso
            c.beginPath(); c.moveTo(10, 1.5); c.lineTo(19, 18); c.lineTo(1, 18); c.closePath(); c.fill()
            c.fillStyle = Estilo.texto
            c.fillRect(9, 7, 2, 6); c.fillRect(9, 14.3, 2, 2)
        } else if (estado === "alarma") {
            c.fillStyle = invertido ? "white" : Estilo.critico
            c.beginPath()
            c.moveTo(6.3, 1); c.lineTo(13.7, 1); c.lineTo(19, 6.3); c.lineTo(19, 13.7)
            c.lineTo(13.7, 19); c.lineTo(6.3, 19); c.lineTo(1, 13.7); c.lineTo(1, 6.3)
            c.closePath(); c.fill()
            c.fillStyle = invertido ? Estilo.critico : "white"
            c.fillRect(9, 5, 2, 7); c.fillRect(9, 13.5, 2, 2)
        } else if (estado === "sinDatos") {
            c.fillStyle = Estilo.sinDatos
            c.beginPath(); c.roundedRect(1, 1, 18, 18, 4, 4); c.fill()
            c.strokeStyle = "white"; c.lineWidth = 2.2
            c.beginPath(); c.moveTo(5, 15); c.lineTo(15, 5); c.stroke()
        } else if (estado === "manual") {
            c.fillStyle = Estilo.manual
            c.beginPath(); c.arc(10, 10, 9, 0, 2 * Math.PI); c.fill()
            c.fillStyle = "white"
            c.font = "bold 11px sans-serif"
            c.textAlign = "center"; c.textBaseline = "middle"
            c.fillText("M", 10, 10.5)
        } else {
            c.strokeStyle = Estilo.texto2; c.lineWidth = 2
            c.beginPath(); c.arc(10, 10, 8, 0, 2 * Math.PI); c.stroke()
            c.fillStyle = Estilo.texto2
            c.font = "bold 10px sans-serif"
            c.textAlign = "center"; c.textBaseline = "middle"
            c.fillText("A", 10, 10.5)
        }
    }
}
