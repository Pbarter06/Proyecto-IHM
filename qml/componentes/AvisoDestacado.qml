// Franja de aviso/alarma: un único mensaje por problema, con su color.
// Se pulsa para abrir el detalle de la alarma.
import QtQuick
import QtQuick.Layouts

FilaPulsable {
    id: aviso
    property int gravedad: 1
    property string texto: ""
    property bool conChip: true

    colorFondo: Estilo.fondoGravedad(gravedad)
    colorBorde: Estilo.colorGravedad(gravedad)
    grosorBorde: 2
    implicitHeight: Math.max(56, etiqueta.implicitHeight + 20)

    ChipEstado {
        visible: aviso.conChip
        estado: aviso.gravedad === 2 ? "alarma" : "aviso"
        texto: aviso.gravedad === 2 ? "Crítica" : "Aviso"
    }
    Text {
        id: etiqueta
        Layout.fillWidth: true
        text: aviso.texto
        wrapMode: Text.WordWrap
        font.pixelSize: Estilo.fuenteEtiqueta
        font.weight: Font.DemiBold
        color: Estilo.texto
    }
}
