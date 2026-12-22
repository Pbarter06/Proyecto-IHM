// Entrada de valores sin teclado en pantalla: botones – y +
import QtQuick
import QtQuick.Layouts

RowLayout {
    id: stepper
    property real valor: 0
    property real minimo: 0
    property real maximo: 100
    property real paso: 1
    property int decimales: 0
    property string sufijo: ""
    property bool error: false
    property bool editable: true
    property int tamanoBoton: Estilo.botonAlto
    property int tamanoValor: 22
    property color colorValor: error ? Estilo.critico : Estilo.texto
    property int anchoValor: 110
    signal modificado(real nuevo)

    spacing: 8

    function cambiar(delta) {
        var factor = Math.pow(10, decimales)
        var v = Math.round((valor + delta) * factor) / factor
        v = Math.max(minimo, Math.min(maximo, v))
        if (v !== valor) stepper.modificado(v)
    }

    BotonIHM {
        text: "–"
        tamanoTexto: 26
        implicitWidth: stepper.tamanoBoton
        implicitHeight: stepper.tamanoBoton
        tipo: stepper.editable && stepper.valor > stepper.minimo ? "secundario" : "bloqueado"
        enabled: stepper.editable && stepper.valor > stepper.minimo
        onClicked: stepper.cambiar(-stepper.paso)
        autoRepeat: true
    }
    Rectangle {
        Layout.preferredWidth: stepper.anchoValor
        Layout.fillWidth: true
        implicitHeight: stepper.tamanoBoton
        radius: 8
        color: stepper.error ? Estilo.criticoFondo : "transparent"
        border.width: stepper.error ? 2 : 0
        border.color: Estilo.critico
        Text {
            anchors.centerIn: parent
            text: Estilo.num(stepper.valor, stepper.decimales) + stepper.sufijo
            font.pixelSize: stepper.tamanoValor
            font.weight: Font.Bold
            color: stepper.colorValor
        }
    }
    BotonIHM {
        text: "+"
        tamanoTexto: 26
        implicitWidth: stepper.tamanoBoton
        implicitHeight: stepper.tamanoBoton
        tipo: stepper.editable && stepper.valor < stepper.maximo ? "secundario" : "bloqueado"
        enabled: stepper.editable && stepper.valor < stepper.maximo
        onClicked: stepper.cambiar(stepper.paso)
        autoRepeat: true
    }
}
