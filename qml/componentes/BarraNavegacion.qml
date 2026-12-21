// Navegación fija del panel táctil: 4 destinos siempre en el mismo sitio
// (consistencia, Nielsen H4). El contador rojo indica alarmas activas.
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: barra
    property int actual: 0
    signal seleccionada(int indice)

    readonly property var destinos: [
        { texto: "Panel", icono: "panel" },
        { texto: "Alarmas", icono: "alarmas" },
        { texto: "Históricos", icono: "historicos" },
        { texto: "Plantillas", icono: "plantillas" }
    ]

    implicitHeight: Estilo.navegacionAlto
    color: Estilo.tarjeta
    Rectangle { anchors.top: parent.top; width: parent.width; height: 1; color: Estilo.borde }

    RowLayout {
        anchors.fill: parent
        spacing: 0
        Repeater {
            model: barra.destinos
            delegate: Rectangle {
                id: pestana
                required property var modelData
                required property int index
                readonly property bool activa: barra.actual === index
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: activa ? Estilo.manualFondo : (tap.pressed ? Estilo.fondo : "transparent")
                Rectangle {
                    visible: pestana.activa
                    anchors.top: parent.top
                    width: parent.width; height: 4
                    color: Estilo.manual
                }
                RowLayout {
                    anchors.centerIn: parent
                    spacing: 10
                    IconoNav {
                        nombre: pestana.modelData.icono
                        color: pestana.activa ? Estilo.manual : Estilo.texto2
                    }
                    Text {
                        text: pestana.modelData.texto
                        font.pixelSize: Estilo.fuenteEtiqueta
                        font.weight: pestana.activa ? Font.Bold : Font.DemiBold
                        color: pestana.activa ? Estilo.manual : Estilo.texto2
                    }
                    // Contador de alarmas activas
                    Rectangle {
                        id: contador
                        visible: pestana.index === 1 && supervisor.alarmas.activas > 0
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
                TapHandler {
                    id: tap
                    onTapped: barra.seleccionada(pestana.index)
                }
            }
        }
    }
}
