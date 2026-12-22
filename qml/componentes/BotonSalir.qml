// Botón de cerrar sesión: icono de puerta con flecha
import QtQuick
import QtQuick.Controls

BotonIHM {
    id: boton
    implicitWidth: 56
    implicitHeight: 48
    Accessible.name: "Salir"
    ToolTip.visible: hovered
    ToolTip.text: "Salir"
    ToolTip.delay: 400
    onClicked: supervisor.salir()

    contentItem: Item {
        IconoNav {
            anchors.centerIn: parent
            nombre: "salir"
            color: Estilo.texto
        }
    }
}