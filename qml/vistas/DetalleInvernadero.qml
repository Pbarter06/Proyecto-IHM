//Detalle de un invernadero por zonas y sectores
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property int numero: 1
    property string textoVolver: "Panel"
    readonly property var d: { supervisor.revision; return supervisor.datos(numero) }
    signal volver()
    signal abrirControl(int actuador)
    signal abrirAlarma(int alarmaId)

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            Layout.fillWidth: true
            titulo: vista.d.nombre + " · " + vista.d.cultivo
            textoVolver: vista.textoVolver
            onVolver: vista.volver()
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Estilo.margen
            spacing: 12

            AvisoDestacado {
                visible: vista.d.estado > 0
                Layout.fillWidth: true
                conChip: false
                gravedad: vista.d.estado
                texto: vista.d.mensaje || ""
                onPulsada: vista.abrirAlarma(vista.d.alarmaPrincipal)
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: Estilo.margen

                //Clima por zona -------------------
                ColumnLayout {
                    Layout.preferredWidth: esPC ? 300 : 230
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: Estilo.separacion
                    Text { text: "Clima"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                    Repeater {
                        model: [ { n: "Zona centro", t: vista.d.tCentro, h: vista.d.hCentro },
                                 { n: "Zona perímetro", t: vista.d.tPerimetro, h: vista.d.hPerimetro } ]
                        Rectangle {
                            required property var modelData
                            required property int index
                            readonly property int g: (vista.d.estadoZonas || [0, 0])[index] || 0
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            radius: Estilo.radio
                            color: g > 0 ? Estilo.fondoGravedad(g) : Estilo.tarjeta
                            border.width: g > 0 ? 2 : 1
                            border.color: g > 0 ? Estilo.colorGravedad(g) : Estilo.borde
                            Column {
                                anchors.left: parent.left; anchors.leftMargin: 14
                                anchors.top: parent.top; anchors.topMargin: esPC ? 18 : 12
                                spacing: 0
                                Text { text: modelData.n; font.pixelSize: esPC ? 26 : Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                                Text {
                                    text: Estilo.valido(modelData.t) ? Estilo.num(modelData.t) + " °C" : "Sin señal"
                                    font.pixelSize: esPC ? 64 : 40; font.weight: Font.Bold
                                    color: Estilo.valido(modelData.t) ? Estilo.texto : Estilo.sinDatos
                                }
                                Text { text: "Humedad " + Estilo.num(modelData.h, 0) + " %"; font.pixelSize: esPC ? 26 : Estilo.fuenteEtiqueta; color: Estilo.texto2 }
                            }
                        }
                    }
                }

                //Humedad del suelo -----------------------------------------
                ColumnLayout {
                    Layout.preferredWidth: esPC ? 360 : 280
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: Estilo.separacion
                    Text { text: "Humedad del suelo"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }

                    //Sectores
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        radius: Estilo.radio
                        color: Estilo.tarjeta
                        border.color: Estilo.borde
                        GridLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            columns: 2
                            rowSpacing: Estilo.separacion
                            columnSpacing: Estilo.separacion
                            Repeater {
                                model: vista.d.suelo || []
                                Rectangle {
                                    required property var modelData
                                    required property int index
                                    readonly property bool ok: Estilo.valido(modelData)
                                    readonly property bool bajo: ok && modelData < ((vista.d.sueloMinimo || [])[index] || 0)
                                    readonly property bool regando: (vista.d.regando || [])[index] === true
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    Layout.preferredWidth: 1
                                    radius: 8
                                    color: ok ? Estilo.fondoHumedad(modelData) : Estilo.sinDatosFondo
                                    border.width: ok ? 0 : 1
                                    border.color: Estilo.sinDatos
                                    Text {
                                        anchors.left: parent.left; anchors.leftMargin: esPC ? 14 : 12
                                        anchors.top: parent.top; anchors.topMargin: esPC ? 18 : 10
                                        text: "Sector " + (index + 1)
                                        font.pixelSize: esPC ? 24 : Estilo.fuenteMinima
                                        color: Estilo.texto2
                                    }
                                    Column {
                                        anchors.centerIn: parent
                                        spacing: 2
                                        Text {
                                            anchors.horizontalCenter: parent.horizontalCenter
                                            visible: ok
                                            text: Estilo.num(modelData, 0) + " %"
                                            font.pixelSize: esPC ? 44 : 28; font.weight: Font.Bold
                                            color: Estilo.texto
                                        }
                                        IconoEstado { anchors.horizontalCenter: parent.horizontalCenter; visible: !ok; estado: "sinDatos" }
                                        Text { anchors.horizontalCenter: parent.horizontalCenter; visible: !ok; text: "Sin señal"; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto2 }
                                        Text {
                                            anchors.horizontalCenter: parent.horizontalCenter
                                            visible: ok && (regando || bajo)
                                            text: regando ? "Regando" : "Bajo mínimo"
                                            font.pixelSize: Estilo.fuenteMinima
                                            color: Estilo.texto2
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // Equipos ----------------------------------------------------------------------
                ColumnLayout {
                    Layout.preferredWidth: esPC ? 360 : 450
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: Estilo.separacion
                    Text { text: "Equipos"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                    Repeater {
                        model: vista.d.actuadores || []
                        FilaPulsable {
                            required property var modelData
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            // En Manual el equipo controlado destaca
                            colorFondo: modelData.manual ? Estilo.manualFondo : Estilo.tarjeta
                            colorBorde: modelData.manual ? Estilo.manual : Estilo.borde
                            grosorBorde: modelData.manual ? 2 : 1
                            onPulsada: vista.abrirControl(modelData.actuador)
                            ColumnLayout {
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignTop
                                Layout.topMargin: esPC ? 18 : 12
                                spacing: 0
                                Text { text: modelData.nombre; font.pixelSize: esPC ? 26 : Estilo.fuenteFila; font.weight: Font.DemiBold; color: Estilo.texto }
                                Text {
                                    Layout.fillWidth: true
                                    text: modelData.resumen
                                    elide: Text.ElideRight
                                    font.pixelSize: esPC ? 22 : Estilo.fuenteMinima
                                    color: modelData.actuador === 3 && modelData.orden === 1 && modelData.real === 0
                                           ? Estilo.critico : Estilo.texto2
                                }
                            }
                            ChipEstado {
                                visible: modelData.manual
                                estado: "manual"
                                texto: "Manual"
                            }
                            Text {
                                visible: !modelData.manual
                                text: "Auto"
                                font.pixelSize: Estilo.fuenteMinima
                                font.weight: Font.Medium
                                color: Estilo.texto2
                            }
                        }
                    }
                }
            }
        }
    }
}