// Lista desplegable (ComboBox, S8) con tamaño táctil y letra ≥ 18 px.
import QtQuick
import QtQuick.Controls

ComboBox {
    id: combo
    implicitHeight: Estilo.botonAlto
    implicitWidth: 260
    font.pixelSize: Estilo.fuenteEtiqueta
    focusPolicy: Qt.NoFocus

    contentItem: Text {
        leftPadding: 16
        rightPadding: 40
        text: combo.displayText
        font: combo.font
        color: combo.enabled ? Estilo.texto : Estilo.texto2
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
    indicator: Text {
        x: combo.width - width - 14
        anchors.verticalCenter: combo.verticalCenter
        text: "▾"
        font.pixelSize: Estilo.fuenteEtiqueta
        color: Estilo.texto2
    }
    background: Rectangle {
        radius: 10
        color: combo.enabled ? Estilo.tarjeta : Estilo.bloqueado
        border.width: 2
        border.color: Estilo.borde
    }
    delegate: ItemDelegate {
        required property var modelData
        required property int index
        width: combo.width
        height: Estilo.botonAlto
        highlighted: combo.highlightedIndex === index
        contentItem: Text {
            text: typeof modelData === "object" && modelData !== null ? (modelData.nombre || "") : modelData
            font.pixelSize: Estilo.fuenteEtiqueta
            color: Estilo.texto
            verticalAlignment: Text.AlignVCenter
        }
    }
}
