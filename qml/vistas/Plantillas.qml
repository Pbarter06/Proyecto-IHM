// Vista 6 en el panel táctil · Plantillas.
//  - Operario: solo consulta (E3 Contenedor 6, evita desconfiguraciones).
//  - Técnico agrónomo: el mismo formulario de Programación que en el PC,
//    con desplazamiento vertical porque no cabe en 600 px.
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    readonly property int rev: { supervisor.revision; return supervisor.revision }

    function textoRiego(p) {
        var r = (p.riego || [])[0]
        if (!r) return ""
        return r.veces + (r.veces === 1 ? " riego" : " riegos") + " de " + r.duracion + " min"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        BarraSuperior { Layout.fillWidth: true; titulo: "Plantillas" }

        // ---- Técnico: edición
        ColumnLayout {
            visible: supervisor.perfilTecnico
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Estilo.margen
            spacing: Estilo.separacion
            RowLayout {
                spacing: Estilo.separacion
                Repeater {
                    model: 3
                    BotonIHM {
                        required property int index
                        text: "Invernadero " + (index + 1)
                        tipo: programacion.numero === index + 1 ? "primario" : "secundario"
                        onClicked: programacion.numero = index + 1
                    }
                }
            }
            Flickable {
                id: desplazable
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                contentHeight: programacion.height
                boundsBehavior: Flickable.StopAtBounds
                ScrollBar.vertical: ScrollBar { policy: ScrollBar.AlwaysOn; width: 12 }
                Programacion {
                    id: programacion
                    width: desplazable.width - 20
                    height: 960
                    numero: 1
                }
            }
        }

        // ---- Operario: solo consulta
        ColumnLayout {
            visible: !supervisor.perfilTecnico
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: Estilo.margen
            spacing: 12

            Text {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: "Solo consulta. Para cambiarlas, salga y entre como técnico agrónomo."
                font.pixelSize: Estilo.fuenteEtiqueta
                font.weight: Font.Medium
                color: Estilo.texto2
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: Estilo.margen
                Repeater {
                    model: 3
                    Rectangle {
                        required property int index
                        readonly property var p: { vista.rev; return supervisor.plantillas.plantillaDe(index + 1) }
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredWidth: 100
                        radius: 14
                        color: Estilo.tarjeta
                        border.color: Estilo.borde
                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 18
                            spacing: 8
                            Text { Layout.fillWidth: true; text: p.nombre; wrapMode: Text.WordWrap; font.pixelSize: 24; font.weight: Font.Bold; color: Estilo.texto }
                            ChipEstado { estado: "normal"; texto: "En uso: Invernadero " + (index + 1) }
                            Repeater {
                                model: [
                                    { l: "Ventilar día / noche", v: Estilo.num(p.ventilarDia, 0) + " / " + Estilo.num(p.ventilarNoche, 0) + " °C" },
                                    { l: "Calefacción día / noche", v: Estilo.num(p.calefDia, 0) + " / " + Estilo.num(p.calefNoche, 0) + " °C" },
                                    { l: "Helada aviso / crítica", v: Estilo.num(p.heladaAviso) + " / " + Estilo.num(p.heladaCritica) + " °C" },
                                    { l: "Riego por sector", v: vista.textoRiego(p) }
                                ]
                                ColumnLayout {
                                    required property var modelData
                                    spacing: 0
                                    Text { text: modelData.l; font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2 }
                                    Text { text: modelData.v; font.pixelSize: 22; font.weight: Font.DemiBold; color: Estilo.texto }
                                }
                            }
                            Item { Layout.fillHeight: true }
                        }
                    }
                }
            }
        }
    }
}
