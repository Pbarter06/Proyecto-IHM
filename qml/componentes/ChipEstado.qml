// Etiqueta de estado: icono con forma + texto (el color nunca va solo).
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: chip
    property string estado: "normal"   // normal | aviso | alarma | sinDatos | manual | auto
    property string texto: ""

    implicitHeight: 34
    implicitWidth: fila.implicitWidth + 24
    radius: height / 2
    color: estado === "normal" ? Estilo.normalFondo
         : estado === "aviso" ? Estilo.avisoFondo
         : estado === "alarma" ? Estilo.critico
         : estado === "sinDatos" ? Estilo.sinDatosFondo
         : estado === "manual" ? Estilo.manualFondo
         : Estilo.tarjeta
    border.width: estado === "manual" || estado === "auto" ? 2 : 0
    border.color: estado === "manual" ? Estilo.manual : Estilo.borde

    RowLayout {
        id: fila
        anchors.centerIn: parent
        spacing: 6
        IconoEstado { estado: chip.estado; invertido: chip.estado === "alarma" }
        Text {
            text: chip.texto
            font.pixelSize: Estilo.fuenteMinima
            font.weight: Font.DemiBold
            color: chip.estado === "normal" ? Estilo.normal
                 : chip.estado === "alarma" ? "white"
                 : chip.estado === "manual" ? Estilo.manual
                 : chip.estado === "aviso" ? Estilo.texto
                 : Estilo.texto2
        }
    }
}
