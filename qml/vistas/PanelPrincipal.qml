// Vista 0 · Panel principal: estado de los 3 invernaderos de un vistazo
// (E3 Contenedor 0). En el PC añade zonas, sectores y la columna de alarmas
// activas (enlace doble Panel ⇉ Centro de alarmas).
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property bool completa: false            // true en el PC
    signal abrirInvernadero(int numero)
    signal abrirAlarma(int alarmaId)

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        BarraSuperior {
            visible: !vista.completa
            Layout.fillWidth: true
            titulo: "Panel principal"
            Text {
                text: supervisor.exteriorTexto
                font.pixelSize: Estilo.fuenteEtiqueta
                font.weight: Font.Medium
                color: Estilo.texto2
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: vista.completa ? 24 : Estilo.margen
            spacing: vista.completa ? 24 : Estilo.margen

            // Una tarjeta por invernadero (modelo C++, S5)
            Repeater {
                model: supervisor.invernaderos
                delegate: TarjetaInvernadero {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.preferredWidth: 100
                    completa: vista.completa
                    nombre: model.nombre
                    cultivo: model.cultivo
                    temperatura: model.temperatura
                    humedad: model.humedad
                    tempPerimetro: model.tempPerimetro
                    suelo: model.suelo
                    estadoZonas: model.estadoZonas
                    modoManual: model.modoManual
                    estado: model.estado
                    mensaje: model.mensaje
                    onPulsada: vista.abrirInvernadero(model.numero)
                }
            }

            // Columna de alarmas activas (solo PC)
            Rectangle {
                visible: vista.completa
                Layout.preferredWidth: 470
                    Layout.fillWidth: false
                Layout.fillHeight: true
                radius: 16
                color: Estilo.tarjeta
                border.color: Estilo.borde
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 12
                    Text { text: "Alarmas activas"; font.pixelSize: Estilo.fuenteTitulo; font.weight: Font.Bold; color: Estilo.texto }
                    Text {
                        visible: supervisor.alarmasActivas.cantidad === 0
                        text: "No hay alarmas activas."
                        font.pixelSize: Estilo.fuenteEtiqueta
                        color: Estilo.texto2
                    }
                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 12
                        model: supervisor.alarmasActivas
                        delegate: FilaAlarma {
                            width: ListView.view.width
                            compacta: true
                            alarmaId: model.alarmaId
                            gravedad: model.gravedad
                            estado: model.estado
                            activa: model.activa
                            titulo: model.tipo === 0 ? model.titulo + ": " + model.valor : model.titulo
                            subtitulo: model.ubicacion + " · " + model.horaTexto + " · " + model.estadoTexto
                            onPulsada: vista.abrirAlarma(model.alarmaId)
                        }
                    }
                }
            }
        }
    }
}
