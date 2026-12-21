// PC · Históricos y Programación a la vez (enlace doble 5 ⇉ 6, E3 §2):
// el técnico ve el efecto de las consignas sobre las curvas del mismo
// invernadero.
import QtQuick
import QtQuick.Layouts
import "../componentes"

Item {
    id: vista
    property int numero: 2
    signal abrirAlarma(int alarmaId)

    RowLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 24
        Historicos {
            id: historicos
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1040
            completa: true
            numero: vista.numero
            onNumeroChanged: vista.numero = numero
            onAbrirAlarma: (id) => vista.abrirAlarma(id)
        }
        Programacion {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 800
            numero: vista.numero
        }
    }
}
