// Vista 2 · Control manual de un actuador (E3 Contenedor 2).
//  - Cambio Automático / Manual con indicador azul permanente.
//  - Consigna pedida y estado real confirmado por el equipo, por separado
//    (feedback de Norman).
//  - Las maniobras críticas piden confirmación (Dialog, S7).
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property int numero: 1
    property int actuador: 0
    property string textoVolver: "Invernadero " + numero
    readonly property var a: { supervisor.revision; return supervisor.actuador(numero, actuador) }
    readonly property bool porcentaje: a.tipoControl === "porcentaje"
    property int pedido: 0
    property string mensaje: ""
    signal volver()

    Component.onCompleted: pedido = a.orden

    function enviar() {
        var c = supervisor.confirmacion(numero, actuador, pedido)
        if (c.critica) {
            dialogo.titulo = c.titulo
            dialogo.texto = c.texto
            dialogo.textoAceptar = c.aceptar
            dialogo.open()
        } else {
            enviarSinConfirmar()
        }
    }
    function enviarSinConfirmar() {
        mensaje = supervisor.enviarOrden(numero, actuador, pedido)
    }

    DialogoConfirmacion {
        id: dialogo
        onConfirmado: vista.enviarSinConfirmar()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            Layout.fillWidth: true
            titulo: vista.a.nombre + " · Invernadero " + vista.numero
            textoVolver: vista.textoVolver
            onVolver: vista.volver()
            ChipEstado {
                estado: vista.a.manual ? "manual" : "auto"
                texto: vista.a.manual ? "Manual" : "Automático"
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.leftMargin: 120
            Layout.rightMargin: 120
            Layout.topMargin: Estilo.margen
            Layout.bottomMargin: Estilo.margen
            spacing: 14

            // Selector de modo
            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.separacion
                BotonIHM {
                    Layout.fillWidth: true
                    text: "Automático"
                    tipo: vista.a.manual ? "secundario" : "primario"
                    onClicked: { supervisor.setModoManual(vista.numero, vista.actuador, false); vista.mensaje = "" }
                }
                BotonIHM {
                    Layout.fillWidth: true
                    text: "Manual"
                    tipo: vista.a.manual ? "primario" : "secundario"
                    onClicked: {
                        vista.pedido = vista.a.orden
                        supervisor.setModoManual(vista.numero, vista.actuador, true)
                        vista.mensaje = ""
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: textoModo.implicitHeight + 20
                radius: 10
                color: vista.a.manual ? Estilo.manualFondo : Estilo.fondo
                Text {
                    id: textoModo
                    anchors.fill: parent
                    anchors.margins: 10
                    wrapMode: Text.WordWrap
                    font.pixelSize: Estilo.fuenteEtiqueta
                    font.weight: Font.Medium
                    color: vista.a.manual ? Estilo.manual : Estilo.texto2
                    text: vista.a.manual
                          ? "En Manual el sistema no mueve este equipo. Vuelva a Automático al terminar."
                          : "En Automático el sistema lo maneja según la plantilla. Pase a Manual para dar órdenes."
                }
            }

            // Control
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: columnaControl.implicitHeight + 28
                radius: 14
                color: Estilo.tarjeta
                border.color: Estilo.borde
                ColumnLayout {
                    id: columnaControl
                    anchors.centerIn: parent
                    width: parent.width - 40
                    spacing: 10
                    Text {
                        Layout.alignment: Qt.AlignHCenter
                        text: vista.porcentaje ? "Apertura de las ventanas" : "Orden"
                        font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2
                    }
                    Stepper {
                        visible: vista.porcentaje
                        Layout.alignment: Qt.AlignHCenter
                        Layout.preferredWidth: 420
                        valor: vista.pedido
                        minimo: 0; maximo: 100; paso: 5
                        sufijo: " %"
                        tamanoBoton: 80
                        tamanoValor: 56
                        colorValor: vista.a.manual ? Estilo.manual : Estilo.texto2
                        editable: vista.a.manual
                        onModificado: (nuevo) => vista.pedido = nuevo
                    }
                    RowLayout {
                        visible: !vista.porcentaje
                        Layout.fillWidth: true
                        spacing: 16
                        BotonIHM {
                            Layout.fillWidth: true
                            implicitHeight: 72
                            text: vista.a.textoOff || ""
                            tipo: !vista.a.manual ? "bloqueado" : (vista.pedido === 0 ? "primario" : "secundario")
                            onClicked: vista.pedido = 0
                        }
                        BotonIHM {
                            Layout.fillWidth: true
                            implicitHeight: 72
                            text: vista.a.textoOn || ""
                            tipo: !vista.a.manual ? "bloqueado" : (vista.pedido === 1 ? "primario" : "secundario")
                            onClicked: vista.pedido = 1
                        }
                    }
                    RowLayout {
                        Layout.alignment: Qt.AlignHCenter
                        spacing: 8
                        Text { text: "Estado real del equipo:"; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2 }
                        Text { text: vista.a.realTexto || ""; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.Bold; color: Estilo.texto }
                        Text {
                            visible: !vista.a.confirmado
                            text: "(orden enviada, esperando al equipo)"
                            font.pixelSize: Estilo.fuenteMinima; color: Estilo.manual
                        }
                    }
                }
            }

            Text {
                visible: vista.mensaje !== ""
                text: vista.mensaje
                font.pixelSize: Estilo.fuenteEtiqueta
                color: Estilo.critico
            }

            BotonIHM {
                Layout.fillWidth: true
                tipo: vista.a.manual && vista.pedido !== vista.a.orden ? "primario" : "bloqueado"
                text: vista.a.manual ? "Enviar orden" : "Pase a Manual para enviar órdenes"
                onClicked: vista.enviar()
            }
            Item { Layout.fillHeight: true }
        }
    }
}
