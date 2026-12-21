// Barra superior: "‹ Volver", título y hora (y lo que se añada a la derecha).
import QtQuick
import QtQuick.Layouts

Rectangle {
    id: barra
    property string titulo: ""
    property string textoVolver: ""          // vacío = sin botón Volver
    default property alias derecha: zonaDerecha.data
    signal volver()

    implicitHeight: Estilo.barraAlto
    color: Estilo.tarjeta
    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Estilo.borde }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: Estilo.margen
        anchors.rightMargin: Estilo.margen
        spacing: 12
        BotonIHM {
            visible: barra.textoVolver !== ""
            text: "‹ " + barra.textoVolver
            implicitHeight: 48
            onClicked: barra.volver()
        }
        Text {
            Layout.fillWidth: true
            text: barra.titulo
            font.pixelSize: Estilo.fuenteTitulo
            font.weight: Font.Bold
            color: Estilo.texto
            elide: Text.ElideRight
        }
        RowLayout { id: zonaDerecha; spacing: 12 }
        // Perfil con el que se ha entrado; tocarlo cierra la sesión.
        // En el panel solo aparece en las vistas principales (las 4 pestañas).
        BotonIHM {
            visible: !esPC && barra.textoVolver === "" && supervisor.usuario !== ""
            implicitHeight: 48
            text: supervisor.usuario + " · Salir"
            onClicked: supervisor.salir()
        }
        Text {
            text: supervisor.horaTexto
            font.pixelSize: 22
            font.weight: Font.DemiBold
            color: Estilo.texto2
        }
    }
}
