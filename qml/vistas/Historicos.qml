// Vista 5 · Históricos y tendencias (E3 Contenedor 5, E2 CU-03).
// Panel: 2 curvas por defecto y el resto con los selectores.
// PC: se ve junto a Programación (enlace doble 5 ⇉ 6).
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property bool completa: false
    property int numero: 2
    property int minutos: 24 * 60
    property var grupos: ["temperatura"]
    property bool marcadores: true
    signal abrirAlarma(int alarmaId)

    readonly property var definicionGrupos: ({
        "temperatura": completa ? ["tCentro", "tPerimetro", "tExterior"] : ["tCentro", "tPerimetro"],
        "humedad": ["hCentro", "hPerimetro"],
        "suelo": ["suelo1", "suelo2", "suelo3", "suelo4"],
        "radiacion": ["radiacion"]
    })
    readonly property var variables: {
        var r = []
        for (var i = 0; i < grupos.length; ++i) r = r.concat(definicionGrupos[grupos[i]])
        return r
    }
    readonly property var datos: { supervisor.revision; return supervisor.serie(numero, minutos) }

    function alternar(g) {
        var copia = grupos.slice()
        var i = copia.indexOf(g)
        if (i >= 0) { if (copia.length > 1) copia.splice(i, 1) } else copia.push(g)
        grupos = copia
    }

    readonly property var periodos: [ { t: "Ahora", m: 60 }, { t: "24 h", m: 1440 },
                                      { t: "7 días", m: 10080 }, { t: "30 días", m: 43200 } ]
    readonly property var nombresGrupos: [ { k: "temperatura", t: "Temperatura" }, { k: "humedad", t: "Humedad" },
                                           { k: "suelo", t: "Suelo" }, { k: "radiacion", t: "Radiación" } ]

    Component {
        id: botonesPeriodo
        GridLayout {
            columns: vista.completa ? 4 : 2
            rowSpacing: Estilo.separacion
            columnSpacing: Estilo.separacion
            Repeater {
                model: vista.periodos
                BotonIHM {
                    required property var modelData
                    Layout.fillWidth: !vista.completa
                    text: modelData.t
                    tipo: vista.minutos === modelData.m ? "primario" : "secundario"
                    onClicked: vista.minutos = modelData.m
                }
            }
        }
    }
    Component {
        id: botonesVariables
        GridLayout {
            columns: vista.completa ? 5 : 1
            rowSpacing: Estilo.separacion
            columnSpacing: Estilo.separacion
            Repeater {
                model: vista.nombresGrupos
                BotonIHM {
                    required property var modelData
                    readonly property bool activo: vista.grupos.indexOf(modelData.k) >= 0
                    Layout.fillWidth: !vista.completa
                    text: (activo ? "✓ " : "") + modelData.t
                    tipo: activo ? "primario" : "secundario"
                    onClicked: vista.alternar(modelData.k)
                }
            }
            BotonIHM {
                visible: vista.completa
                text: vista.marcadores ? "✓ Eventos" : "Eventos"
                tipo: vista.marcadores ? "primario" : "secundario"
                onClicked: vista.marcadores = !vista.marcadores
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            visible: !vista.completa
            Layout.fillWidth: true
            titulo: "Históricos"
            SelectorIHM {
                model: ["Invernadero 1", "Invernadero 2", "Invernadero 3"]
                currentIndex: vista.numero - 1
                onActivated: (i) => vista.numero = i + 1
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: vista.completa ? 0 : Estilo.margen
            spacing: Estilo.margen

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: vista.completa ? 16 : Estilo.radio
                color: Estilo.tarjeta
                border.color: Estilo.borde

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: vista.completa ? 24 : 12
                    spacing: 12

                    // Cabecera del PC
                    RowLayout {
                        visible: vista.completa
                        Layout.fillWidth: true
                        Text { Layout.fillWidth: true; text: "Históricos"; font.pixelSize: 28; font.weight: Font.Bold; color: Estilo.texto }
                        SelectorIHM {
                            model: ["Invernadero 1", "Invernadero 2", "Invernadero 3"]
                            currentIndex: vista.numero - 1
                            onActivated: (i) => vista.numero = i + 1
                        }
                    }
                    Loader { visible: vista.completa; active: vista.completa; sourceComponent: botonesPeriodo }
                    Loader { visible: vista.completa; active: vista.completa; sourceComponent: botonesVariables }

                    Text {
                        visible: !vista.completa
                        text: "Invernadero " + vista.numero + " · " + vista.periodos.filter(p => p.m === vista.minutos)[0].t
                        font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto
                    }

                    GraficaTendencias {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        datos: vista.datos
                        variables: vista.variables
                        marcadores: vista.marcadores
                        onEventoPulsado: (id) => vista.abrirAlarma(id)
                    }

                    // Leyenda: un color y un nombre por variable
                    Flow {
                        Layout.fillWidth: true
                        spacing: 20
                        Repeater {
                            model: vista.variables
                            Row {
                                required property var modelData
                                spacing: 8
                                Rectangle {
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 28; height: 6; radius: 3
                                    color: Estilo.coloresSerie[modelData]
                                }
                                Text {
                                    text: ({ tCentro: "Zona centro", tPerimetro: "Zona perímetro", tExterior: "Exterior",
                                             hCentro: "Humedad centro", hPerimetro: "Humedad perímetro",
                                             suelo1: "Sector 1", suelo2: "Sector 2", suelo3: "Sector 3", suelo4: "Sector 4",
                                             radiacion: "Radiación (÷10)" })[modelData]
                                    font.pixelSize: Estilo.fuenteMinima
                                    color: Estilo.texto
                                }
                            }
                        }
                    }
                }
            }

            // Opciones del panel táctil (columna derecha)
            ColumnLayout {
                visible: !vista.completa
                Layout.preferredWidth: 250
                    Layout.fillWidth: false
                Layout.fillHeight: true
                spacing: Estilo.separacion
                Text { text: "Periodo"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                Loader { Layout.fillWidth: true; active: !vista.completa; sourceComponent: botonesPeriodo }
                Text { text: "Mostrar"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
                Loader { Layout.fillWidth: true; active: !vista.completa; sourceComponent: botonesVariables }
                Item { Layout.fillHeight: true }
            }
        }
    }
}
