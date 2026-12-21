// Confirmación de maniobras críticas (S7: Dialog modal). Explica las
// consecuencias antes de actuar (E1 §4.2, Nielsen H5).
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialogo
    property string titulo: ""
    property string texto: ""
    property string textoAceptar: "Aceptar"
    signal confirmado()

    modal: true
    anchors.centerIn: Overlay.overlay
    width: Math.min(640, parent ? parent.width - 64 : 640)
    padding: 24
    closePolicy: Popup.CloseOnEscape

    Overlay.modal: Rectangle { color: "#8C1A1A1A" }
    background: Rectangle { radius: 16; color: Estilo.tarjeta }

    contentItem: ColumnLayout {
        spacing: 16
        Text {
            Layout.fillWidth: true
            text: dialogo.titulo
            wrapMode: Text.WordWrap
            font.pixelSize: Estilo.fuenteTitulo
            font.weight: Font.Bold
            color: Estilo.texto
        }
        Text {
            Layout.fillWidth: true
            text: dialogo.texto
            wrapMode: Text.WordWrap
            font.pixelSize: Estilo.fuenteEtiqueta
            color: Estilo.texto2
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: 16
            BotonIHM {
                Layout.fillWidth: true
                text: "Cancelar"
                onClicked: dialogo.close()
            }
            BotonIHM {
                Layout.fillWidth: true
                tipo: "peligro"
                text: dialogo.textoAceptar
                onClicked: { dialogo.close(); dialogo.confirmado() }
            }
        }
    }
}
