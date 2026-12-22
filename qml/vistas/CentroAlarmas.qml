//Centro de alarmas. Lista ordenada (críticas primero, luego avisos, por hora) 
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    signal abrirAlarma(int alarmaId)
    readonly property var filtro: supervisor.alarmasCentro

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            Layout.fillWidth: true
            titulo: "Alarmas"
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Estilo.margen
            spacing: 10

            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.separacion
                Repeater {
                    model: ["Todos", "Invernadero 1", "Invernadero 2", "Invernadero 3"]
                    BotonIHM {
                        required property var modelData
                        required property int index
                        text: modelData
                        Layout.preferredWidth: implicitWidth - 16
                        tipo: vista.filtro.invernadero === index ? "primario" : "secundario"
                        onClicked: vista.filtro.invernadero = index
                    }
                }
                Item { Layout.fillWidth: true }
                BotonIHM {
                    text: "Historial"
                    Layout.preferredWidth: implicitWidth - 16
                    tipo: vista.filtro.historico ? "primario" : "secundario"
                    onClicked: vista.filtro.historico = !vista.filtro.historico
                }
            }

            Text {
                visible: vista.filtro.cantidad === 0
                text: vista.filtro.historico ? "No hay alarmas registradas." : "No hay alarmas activas. Todo funciona con normalidad."
                font.pixelSize: Estilo.fuenteEtiqueta
                color: Estilo.texto2
            }

            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                spacing: 10
                model: vista.filtro
                delegate: FilaAlarma {
                    width: ListView.view.width
                    alarmaId: model.alarmaId
                    gravedad: model.gravedad
                    estado: model.estado
                    activa: model.activa
                    titulo: model.tipo === 0 ? model.titulo + ": " + model.valor : model.titulo
                    subtitulo: model.ubicacion + " · " + model.horaTexto + " · " + model.estadoTexto
                    onPulsada: vista.abrirAlarma(model.alarmaId)
                    onReconocer: supervisor.reconocer(model.alarmaId)
                }
            }

            Text {
                visible: !vista.filtro.historico
                text: "Las alarmas resueltas pasan a «Historial»."
                font.pixelSize: Estilo.fuenteMinima
                color: Estilo.texto2
            }
        }
    }
}