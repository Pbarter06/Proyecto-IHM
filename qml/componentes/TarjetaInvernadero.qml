// Tarjeta de un invernadero en el Panel principal. Se pulsa entera.
// Lo normal va sin color; solo destaca lo que tiene aviso o alarma (ISA-101).
// completa = true en el PC: añade zonas y humedad del suelo por sector.
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: tarjeta
    property string nombre
    property string cultivo
    property real temperatura: NaN
    property real humedad: NaN
    property real tempPerimetro: NaN
    property var suelo: []
    property var estadoZonas: [0, 0]
    property bool modoManual: false
    property int estado: 0
    property var avisos: [] 
    property bool completa: false
    signal pulsada()

    radius: 14
    color: tap.pressed ? Qt.darker(Estilo.tarjeta, 1.04) : Estilo.tarjeta
    border.width: estado > 0 ? 2 : 1
    border.color: estado > 0 ? Estilo.colorGravedad(estado) : Estilo.borde

    TapHandler { id: tap; onTapped: tarjeta.pulsada() }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: tarjeta.completa ? 24 : 18
        spacing: tarjeta.completa ? 14 : 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            IconoCultivo {
                cultivo: tarjeta.cultivo
                implicitWidth: tarjeta.completa ? 48 : 40
                implicitHeight: implicitWidth
            }
            ColumnLayout {
                spacing: 0
                Layout.fillWidth: true
                Text { text: tarjeta.nombre; font.pixelSize: tarjeta.completa ? 30 : Estilo.fuenteTitulo; font.weight: Font.Bold; color: Estilo.texto }
                Text { text: tarjeta.cultivo; font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2; elide: Text.ElideRight; Layout.fillWidth: true }
            }
            Chevron {}
        }
        ColumnLayout {
            spacing: 0
            Text { text: "Temperatura"; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2 }
            Text {
                text: Estilo.valido(tarjeta.temperatura) ? Estilo.num(tarjeta.temperatura) + " °C" : "Sin señal"
                font.pixelSize: Estilo.valido(tarjeta.temperatura) ? (tarjeta.completa ? 64 : Estilo.fuenteGrande) : Estilo.fuenteValor
                font.weight: Font.Bold
                color: Estilo.valido(tarjeta.temperatura) ? Estilo.texto : Estilo.sinDatos
            }
        }
        RowLayout {
            Layout.fillWidth: true
            Text { text: "Humedad"; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2; Layout.fillWidth: true }
            Text { text: Estilo.valido(tarjeta.humedad) ? Estilo.num(tarjeta.humedad, 0) + " %" : "Sin señal"; font.pixelSize: 28; font.weight: Font.DemiBold; color: Estilo.texto }
        }
        RowLayout {
            Layout.fillWidth: true
            Text { text: "Modo"; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2; Layout.fillWidth: true }
            ChipEstado {
                estado: tarjeta.modoManual ? "manual" : "auto"
                texto: tarjeta.modoManual ? "Manual" : "Automático"
            }
        }

        // ----- Solo en el PC -----
        Text { visible: tarjeta.completa; text: "Zonas"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
        RowLayout {
            visible: tarjeta.completa
            Layout.fillWidth: true
            spacing: 12
            Repeater {
                model: [ { n: "Centro", v: tarjeta.temperatura }, { n: "Perímetro", v: tarjeta.tempPerimetro } ]
                Rectangle {
                    required property var modelData
                    required property int index
                    readonly property int g: tarjeta.estadoZonas[index] || 0
                    Layout.fillWidth: true
                    implicitHeight: 72
                    radius: 10
                    color: g > 0 ? Estilo.fondoGravedad(g) : Estilo.fondo
                    border.width: g > 0 ? 2 : 0
                    border.color: Estilo.colorGravedad(g)
                    Column {
                        anchors.left: parent.left; anchors.leftMargin: 14
                        anchors.verticalCenter: parent.verticalCenter
                        Text { text: modelData.n; font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2 }
                        Text { text: Estilo.num(modelData.v) + " °C"; font.pixelSize: 28; font.weight: Font.Bold; color: Estilo.texto }
                    }
                }
            }
        }
        Text { visible: tarjeta.completa; text: "Humedad del suelo por sector"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto2 }
        RowLayout {
            visible: tarjeta.completa
            Layout.fillWidth: true
            spacing: 10
            Repeater {
                model: tarjeta.completa ? tarjeta.suelo : []
                Rectangle {
                    required property var modelData
                    required property int index
                    readonly property bool ok: Estilo.valido(modelData)
                    Layout.fillWidth: true
                    implicitHeight: 64
                    radius: 10
                    color: ok ? Estilo.fondo : Estilo.sinDatosFondo
                    Column {
                        anchors.centerIn: parent
                        Text { anchors.horizontalCenter: parent.horizontalCenter; text: "Sector " + (index + 1); font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2 }
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: ok ? Estilo.num(modelData, 0) + " %" : "Sin señal"
                            font.pixelSize: ok ? 24 : Estilo.fuenteMinima
                            font.weight: Font.Bold
                            color: ok ? Estilo.texto : Estilo.texto2
                        }
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }

        // Alarmas activas, de más a menos grave
        ColumnLayout {
            visible: tarjeta.estado > 0
            Layout.fillWidth: true
            spacing: 6
            Repeater {
                model: tarjeta.avisos
                Rectangle {
                    id: linea
                    required property var modelData
                    Layout.fillWidth: true
                    implicitHeight: 36
                    radius: 8
                    color: Estilo.fondoGravedad(modelData.gravedad)
                    border.width: 1
                    border.color: Estilo.colorGravedad(modelData.gravedad)
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        spacing: 6
                        IconoEstado { estado: linea.modelData.gravedad === 2 ? "alarma" : "aviso" }
                        Text {
                            Layout.fillWidth: true
                            text: linea.modelData.texto
                            elide: Text.ElideRight
                            font.pixelSize: Estilo.fuenteMinima
                            font.weight: Font.DemiBold
                            color: Estilo.texto
                        }
                        Text {
                            visible: linea.modelData.mas > 0
                            text: "+" + linea.modelData.mas
                            font.pixelSize: Estilo.fuenteMinima
                            font.weight: Font.Bold
                            color: Estilo.texto
                        }
                    }
                }
            }
        }
        Text {
            visible: tarjeta.estado === 0
            text: "Sin incidencias"
            font.pixelSize: Estilo.fuenteEtiqueta
            font.weight: Font.Medium
            color: Estilo.texto2
        }
    }
}
