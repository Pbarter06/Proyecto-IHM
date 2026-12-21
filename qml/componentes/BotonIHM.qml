// Botón táctil común (altura 56 px ≥ 48 px). Tipos: "primario" (azul, acción
// o modo Manual), "secundario", "peligro" (maniobra crítica), "alarma",
// "bloqueado" (sin permiso en este perfil).
import QtQuick
import QtQuick.Controls

Button {
    id: boton
    property string tipo: "secundario"
    property int tamanoTexto: Estilo.fuenteEtiqueta

    readonly property color colorFondo: tipo === "primario" ? Estilo.manual
                                      : tipo === "peligro" ? Estilo.critico
                                      : tipo === "alarma" ? Estilo.criticoFondo
                                      : tipo === "bloqueado" ? Estilo.bloqueado
                                      : Estilo.tarjeta
    readonly property color colorTexto: tipo === "primario" || tipo === "peligro" ? "white"
                                      : tipo === "alarma" ? Estilo.critico
                                      : tipo === "bloqueado" ? Estilo.texto2
                                      : Estilo.texto

    enabled: tipo !== "bloqueado"
    implicitHeight: Estilo.botonAlto
    implicitWidth: Math.max(Estilo.botonAlto, contentItem.implicitWidth + 48)
    font.pixelSize: tamanoTexto
    font.weight: Font.DemiBold
    focusPolicy: Qt.NoFocus

    contentItem: Text {
        text: boton.text
        font: boton.font
        color: boton.colorTexto
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
    background: Rectangle {
        radius: 10
        color: boton.down ? Qt.darker(boton.colorFondo, 1.12) : boton.colorFondo
        border.width: boton.tipo === "secundario" || boton.tipo === "alarma" ? 2 : 0
        border.color: boton.tipo === "alarma" ? Estilo.critico : Estilo.borde
    }
}
