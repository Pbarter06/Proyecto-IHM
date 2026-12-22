//Detalle de alarma y protocolo de actuación 
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property int alarmaId: -1
    property string textoVolver: "Alarmas"
    readonly property var a: { supervisor.revision; return supervisor.alarma(alarmaId) }
    readonly property bool activa: a.estado !== 2
    // En la ficha el estado empieza la frase: "resuelta 07:40" -> "Resuelta 07:40"
    readonly property string estadoFicha: {
        var t = a.estadoTexto || ""
        return t.charAt(0).toUpperCase() + t.slice(1)
    }
    readonly property var tipos: ["Helada o frío", "Fallo de equipo", "Corte de agua", "Sensor sin datos"]
    readonly property var acciones: ({ "ventanas": 0, "calefaccion": 1, "pantallas": 2, "bomba": 3 })
    signal volver()
    signal abrirControl(int numero, int actuador)

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            Layout.fillWidth: true
            titulo: vista.a.titulo || ""
            textoVolver: vista.textoVolver
            onVolver: vista.volver()
            ChipEstado {
                estado: !vista.activa ? "normal" : (vista.a.gravedad === 2 ? "alarma" : "aviso")
                texto: !vista.activa ? "Resuelta" : (vista.a.gravedad === 2 ? "Crítica" : "Aviso")
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Estilo.margen
            spacing: 12

            // Descripción
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 72
                Layout.maximumHeight: 72
                radius: 10
                color: vista.activa ? Estilo.fondoGravedad(vista.a.gravedad) : Estilo.fondo
                border.width: 2
                border.color: vista.activa ? Estilo.colorGravedad(vista.a.gravedad) : Estilo.borde
                Text {
                    id: descripcion
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.margins: 10
                    wrapMode: Text.WordWrap
                    text: vista.a.descripcion || ""
                    maximumLineCount: 2
                    elide: Text.ElideRight
                    font.pixelSize: Estilo.fuenteEtiqueta
                    font.weight: Font.DemiBold
                    color: Estilo.texto
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: Estilo.margen

                // Datos
                Rectangle {
                    Layout.preferredWidth: 380
                    Layout.fillWidth: false
                    Layout.fillHeight: true
                    radius: Estilo.radio
                    color: Estilo.tarjeta
                    border.color: Estilo.borde
                    Flickable {
                        anchors.fill: parent
                        anchors.margins: 14
                        contentHeight: datos.implicitHeight
                        clip: true
                        ColumnLayout {
                            id: datos
                            width: parent.width
                            spacing: esPC ? 6 : 2
                            Repeater {
                                model: [
                                    { l: "Tipo", v: vista.tipos[vista.a.tipo] || "" },
                                    { l: "Lugar", v: vista.a.ubicacion || "" },
                                    { l: "Equipo o variable", v: vista.a.equipo || "" },
                                    { l: "Valor", v: vista.a.valor || "" },
                                    { l: "Fecha y hora", v: vista.a.fechaHora || "" },
                                    { l: "Estado", v: vista.estadoFicha
                                                      + (vista.a.reconocidaPor ? " por " + vista.a.reconocidaPor : "") }
                                ]
                                ColumnLayout {
                                    required property var modelData
                                    required property int index
                                    Layout.fillWidth: true
                                    spacing: 0
                                    Text { text: modelData.l; font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2 }
                                    Text {
                                        Layout.fillWidth: true
                                        text: modelData.v
                                        wrapMode: Text.WordWrap
                                        font.pixelSize: Estilo.fuenteEtiqueta
                                        font.weight: Font.DemiBold
                                        color: index === 5 && vista.a.estado === 0 ? Estilo.critico : Estilo.texto
                                    }
                                }
                            }
                        }
                    }
                }

                // Protocolo
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: Estilo.radio
                    color: Estilo.tarjeta
                    border.color: Estilo.borde
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 14
                        spacing: esPC ? 10 : 6
                        Text { text: "Qué hacer"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                        Repeater {
                            model: vista.a.pasos || []
                            Item {
                                id: paso
                                required property var modelData
                                required property int index
                                Layout.fillWidth: true
                                Layout.preferredHeight: Math.max(40, textoPaso.contentHeight + 8,
                                                                 botonPaso.visible ? botonPaso.implicitHeight : 0)
                                Rectangle {
                                    id: numeroPaso
                                    anchors.left: parent.left
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 36; height: 36; radius: 18
                                    color: Estilo.manual
                                    Text { anchors.centerIn: parent; text: paso.index + 1; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.Bold; color: "white" }
                                }
                                Text {
                                    id: textoPaso
                                    anchors.left: numeroPaso.right
                                    anchors.leftMargin: 10
                                    anchors.right: botonPaso.visible ? botonPaso.left : parent.right
                                    anchors.rightMargin: botonPaso.visible ? 10 : 0
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: paso.modelData.texto
                                    wrapMode: Text.WordWrap
                                    font.pixelSize: Estilo.fuenteEtiqueta
                                    color: Estilo.texto
                                }
                                // Acceso directo al control del protocolo (el usuario decide)
                                BotonIHM {
                                    id: botonPaso
                                    anchors.right: parent.right
                                    anchors.verticalCenter: parent.verticalCenter
                                    visible: paso.modelData.accion !== "" && vista.a.invernadero > 0 && vista.activa
                                    text: "Ir al control"
                                    onClicked: vista.abrirControl(vista.a.invernadero, vista.acciones[paso.modelData.accion])
                                }
                            }
                        }
                        Item { Layout.fillHeight: true }
                        Text {
                            visible: esPC
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            text: "Reconocer silencia el sonido y guarda quién y cuándo. La alarma sigue visible hasta que se resuelva."
                            font.pixelSize: Estilo.fuenteMinima
                            color: Estilo.texto2
                        }
                        BotonIHM {
                            Layout.fillWidth: true
                            tipo: vista.a.estado === 0 ? "primario" : "bloqueado"
                            text: vista.a.estado === 0 ? "Reconocer alarma"
                                 : (vista.a.estado === 1 ? "Alarma reconocida" : "Alarma resuelta")
                            onClicked: supervisor.reconocer(vista.alarmaId)
                        }
                    }
                }
            }
        }
    }
}