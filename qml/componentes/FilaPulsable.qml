// Fila que se pulsa entera (TapHandler, S4) y termina en "›".
// Sustituye a los botones "Controlar" / "Ver" de la versión anterior.
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: fila
    default property alias contenido: interior.data
    property color colorBorde: Estilo.borde
    property int grosorBorde: 1
    property bool mostrarFlecha: true
    signal pulsada()

    implicitHeight: Math.max(64, interior.implicitHeight + 16)
    radius: Estilo.radio
    color: tap.pressed ? Qt.darker(colorFondo, 1.06) : colorFondo
    property color colorFondo: Estilo.tarjeta
    border.color: colorBorde
    border.width: grosorBorde

    RowLayout {
        id: interior
        anchors.fill: parent
        anchors.leftMargin: 14
        anchors.rightMargin: fila.mostrarFlecha ? 44 : 14
        spacing: 12
    }
    Chevron {
        visible: fila.mostrarFlecha
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.verticalCenter: parent.verticalCenter
    }
    TapHandler {
        id: tap
        onTapped: fila.pulsada()
    }
}
