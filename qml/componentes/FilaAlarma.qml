// Fila de la lista de alarmas. Se pulsa entera para ver el detalle; solo
// "Reconocer" es un botón propio (acción real).
import QtQuick
import QtQuick.Layouts

FilaPulsable {
    id: fila
    property int alarmaId
    property int gravedad: 1
    property int estado: 0
    property bool activa: true
    property string titulo
    property string subtitulo
    property bool compacta: false      // columna del PC: chip arriba
    signal reconocer()

    colorBorde: activa ? Estilo.colorGravedad(gravedad) : Estilo.borde
    grosorBorde: activa ? 2 : 1
    opacity: activa ? 1 : 0.8
    implicitHeight: Math.max(72, contenidoFila.implicitHeight + 20)

    ChipEstado {
        estado: !fila.activa ? "normal" : (fila.gravedad === 2 ? "alarma" : "aviso")
        texto: !fila.activa ? "Resuelta" : (fila.gravedad === 2 ? "Crítica" : "Aviso")
        Layout.alignment: fila.compacta ? Qt.AlignTop : Qt.AlignVCenter
        Layout.topMargin: fila.compacta ? 10 : 0
    }
    ColumnLayout {
        id: contenidoFila
        Layout.fillWidth: true
        spacing: 2
        Text { Layout.fillWidth: true; text: fila.titulo; wrapMode: Text.WordWrap; font.pixelSize: Estilo.fuenteFila; font.weight: Font.DemiBold; color: Estilo.texto }
        Text {
            Layout.fillWidth: true
            text: fila.subtitulo
            wrapMode: Text.WordWrap
            font.pixelSize: Estilo.fuenteMinima
            color: fila.estado === 0 && fila.activa ? Estilo.critico : Estilo.texto2
        }
    }
    BotonIHM {
        visible: fila.activa && fila.estado === 0 && !fila.compacta
        tipo: "primario"
        text: "Reconocer"
        onClicked: fila.reconocer()
    }
}
