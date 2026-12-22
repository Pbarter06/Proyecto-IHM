// Navegación fija, igual en las dos versiones (consistencia, Nielsen H4).
//  - Panel táctil: vertical, a la izquierda.
//  - PC: horizontal, dentro de la barra superior.
// El contador indica las alarmas activas
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: barra
    property int actual: 0
    property bool horizontal: false
    property var destinos: [
        { texto: "Panel", icono: "panel", indice: 0 },
        { texto: "Alarmas", icono: "alarmas", indice: 1 },
        { texto: "Históricos", icono: "historicos", indice: 2 },
        { texto: "Plantillas", icono: "plantillas", indice: 3 }
    ]
    signal seleccionada(int indice)

    implicitWidth: horizontal ? pestanas.implicitWidth : Estilo.navegacionAncho
    color: Estilo.tarjeta
    // Línea que separa la barra vertical del contenido
    Rectangle { visible: !barra.horizontal; anchors.right: parent.right; width: 1; height: parent.height; color: Estilo.borde }

    GridLayout {
        id: pestanas
        anchors.fill: parent
        anchors.rightMargin: barra.horizontal ? 0 : 1
        columns: barra.horizontal ? barra.destinos.length : 1
        rowSpacing: 0
        columnSpacing: 0
        Repeater {
            model: barra.destinos
            delegate: Rectangle {
                id: pestana
                required property var modelData
                readonly property bool activa: barra.actual === modelData.indice
                Layout.fillWidth: true
                Layout.fillHeight: true
                implicitWidth: contenido.implicitWidth + 48
                color: activa ? Estilo.manualFondo
                     : (tap.pressed || raton.hovered ? Estilo.fondo : "transparent")
                // Marca del destino actual: a la izquierda en el panel, abajo en el PC
                Rectangle {
                    visible: pestana.activa
                    anchors.left: parent.left
                    anchors.bottom: parent.bottom
                    width: barra.horizontal ? parent.width : 4
                    height: barra.horizontal ? 4 : parent.height
                    color: Estilo.manual
                }
                GridLayout {
                    id: contenido
                    anchors.centerIn: parent
                    columns: barra.horizontal ? 3 : 1
                    rowSpacing: 6
                    columnSpacing: 10
                    IconoNav {
                        Layout.alignment: Qt.AlignCenter
                        nombre: pestana.modelData.icono
                        color: pestana.activa ? Estilo.manual : Estilo.texto2
                    }
                    Text {
                        Layout.alignment: Qt.AlignCenter
                        text: pestana.modelData.texto
                        font.pixelSize: Estilo.fuenteEtiqueta
                        font.weight: pestana.activa ? Font.Bold : Font.DemiBold
                        color: pestana.activa ? Estilo.manual : Estilo.texto2
                    }
                    // Contador de alarmas activas
                    Rectangle {
                        id: contador
                        Layout.alignment: Qt.AlignCenter
                        visible: pestana.modelData.indice === 1 && supervisor.alarmas.activas > 0
                        implicitWidth: Math.max(28, numero.implicitWidth + 16)
                        implicitHeight: 28
                        radius: 14
                        color: supervisor.alarmas.criticaSinReconocer ? Estilo.critico
                             : (supervisor.alarmas.activasSinReconocer > 0 ? Estilo.aviso : Estilo.texto2)
                        Text {
                            id: numero
                            anchors.centerIn: parent
                            text: supervisor.alarmas.activas
                            font.pixelSize: Estilo.fuenteMinima
                            font.weight: Font.Bold
                            color: contador.color === Estilo.aviso ? Estilo.texto : "white"
                        }
                        // Parpadea mientras haya una crítica sin reconocer
                        SequentialAnimation on opacity {
                            running: supervisor.alarmas.criticaSinReconocer
                            loops: Animation.Infinite
                            alwaysRunToEnd: true
                            NumberAnimation { to: 0.35; duration: 450 }
                            NumberAnimation { to: 1.0; duration: 450 }
                        }
                    }
                }
                HoverHandler { id: raton; enabled: barra.horizontal }
                TapHandler {
                    id: tap
                    onTapped: barra.seleccionada(pestana.modelData.indice)
                }
            }
        }
    }
}