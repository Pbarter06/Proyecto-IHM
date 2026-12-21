// Pantalla de acceso
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../componentes"

Rectangle {
    id: vista
    color: Estilo.fondo

    property bool eligiendoTecnico: false
    FontMetrics { id: fontMetrics; font.pixelSize: Estilo.fuenteMinima }
    property string mensajeError: ""

    function entrarTecnico() {
        var r = supervisor.entrar(true, campoCodigo.text)
        mensajeError = r
        campoCodigo.text = ""
        if (r === "") eligiendoTecnico = false
        else if (esPC) campoCodigo.forceActiveFocus()
    }
    function teclear(t) {
        mensajeError = ""
        if (t === "borrar") campoCodigo.text = campoCodigo.text.slice(0, -1)
        else if (campoCodigo.text.length < 4) campoCodigo.text += t
    }

    // Volver a esta pantalla 
    onVisibleChanged: { eligiendoTecnico = false; mensajeError = ""; campoCodigo.text = "" }

    // Absorbe los toques para que no lleguen a la vista de debajo
    MouseArea { anchors.fill: parent }

    // Imagen de fondo
    Image {
        anchors.fill: parent
        source: "qrc:/imagenes/fondo_acceso.jpg"
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
    }
    Rectangle { anchors.fill: parent; color: Estilo.fondo; opacity: 0.35 }

    // Panel liso: el texto nunca queda directamente sobre la imagen
    Rectangle {
        anchors.fill: contenido
        anchors.margins: -24
        radius: Estilo.radio
        color: Estilo.fondo
        border.color: Estilo.borde
    }

    ColumnLayout {
        id: contenido
        anchors.centerIn: parent
        width: Math.min(parent.width - 2 * Estilo.margen - 48, 900)
        spacing: 12

        Text {
            text: "Supervisión de invernaderos"
            font.pixelSize: 30; font.weight: Font.Bold; color: Estilo.texto
        }
        Text {
            text: "¿Quién va a usar la aplicación?"
            font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2
        }

        // Aviso: las alarmas no se esconden detrás del acceso
        Rectangle {
            visible: supervisor.alarmas.activas > 0
            Layout.fillWidth: true
            implicitHeight: 48
            radius: 10
            color: supervisor.alarmas.criticaSinReconocer ? Estilo.criticoFondo : Estilo.avisoFondo
            border.width: 2
            border.color: supervisor.alarmas.criticaSinReconocer ? Estilo.critico : Estilo.aviso
            Text {
                anchors.verticalCenter: parent.verticalCenter
                x: 14
                text: supervisor.alarmas.activas + (supervisor.alarmas.activas === 1 ? " alarma activa" : " alarmas activas")
                      + ". Entre para verlas."
                font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Estilo.margen

            // Perfiles
            ColumnLayout {
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.alignment: Qt.AlignTop
                spacing: 12
                Repeater {
                    model: [
                        { tecnico: false, t: "Operario", d: "Supervisar, reconocer alarmas y control manual." },
                        { tecnico: true,  t: "Técnico agrónomo", d: "Además, cambiar plantillas. Pide código." }
                    ]
                    Rectangle {
                        id: tarjeta
                        required property var modelData
                        readonly property bool marcada: modelData.tecnico && vista.eligiendoTecnico
                        Layout.fillWidth: true
                        implicitHeight: 104
                        radius: Estilo.radio
                        color: pulsar.pressed ? Estilo.manualFondo : Estilo.tarjeta
                        border.width: 2
                        border.color: marcada ? Estilo.manual : Estilo.borde
                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 16
                            spacing: 4
                            Text { text: tarjeta.modelData.t; font.pixelSize: 24; font.weight: Font.Bold; color: Estilo.texto }
                            Text {
                                Layout.fillWidth: true
                                text: tarjeta.modelData.d
                                wrapMode: Text.WordWrap
                                font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2
                            }
                        }
                        Chevron { anchors.right: parent.right; anchors.rightMargin: 16; anchors.verticalCenter: parent.verticalCenter }
                        TapHandler {
                            id: pulsar
                            onTapped: {
                                vista.mensajeError = ""
                                if (tarjeta.modelData.tecnico) {
                                    vista.eligiendoTecnico = true
                                    if (esPC) campoCodigo.forceActiveFocus()  
                                }
                                else { vista.eligiendoTecnico = false; supervisor.entrar(false) }
                            }
                        }
                    }
                }
            }

            // Código del técnico
            Rectangle {
                visible: vista.eligiendoTecnico
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                implicitHeight: zonaCodigo.implicitHeight + 32
                radius: Estilo.radio
                color: Estilo.tarjeta
                border.color: Estilo.borde
                ColumnLayout {
                    id: zonaCodigo
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 8
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        Text { text: "Código"; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto }
                        TextField {
                            id: campoCodigo
                            Layout.fillWidth: true
                            implicitHeight: Estilo.botonMinimo
                            echoMode: TextInput.Password
                            inputMethodHints: Qt.ImhDigitsOnly
                            validator: RegularExpressionValidator { regularExpression: /[0-9]{0,4}/ }
                            font.pixelSize: 24
                            horizontalAlignment: Text.AlignHCenter
                            placeholderText: "4 cifras"
                            onTextEdited: vista.mensajeError = ""
                            onAccepted: if (text.length === 4) vista.entrarTecnico()
                        }
                    }
                    // Teclado numérico para el panel táctil
                    GridLayout {
                        Layout.fillWidth: true
                        columns: esPC ? 1 : 3
                        rowSpacing: 8
                        columnSpacing: 8
                        Repeater {
                            model: esPC ? ["Entrar"]
                                        : ["1", "2", "3", "4", "5", "6", "7", "8", "9", "borrar", "0", "Entrar"]
                            BotonIHM {
                                required property string modelData
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                implicitHeight: Estilo.botonMinimo
                                text: modelData === "borrar" ? "⌫" : modelData
                                tipo: modelData !== "Entrar" ? "secundario"
                                      : (campoCodigo.text.length === 4 ? "primario" : "bloqueado")
                                onClicked: modelData === "Entrar" ? vista.entrarTecnico() : vista.teclear(modelData)
                            }
                        }
                    }
                    // Siempre ocupa su sitio (2 líneas) para que nada se mueva
                    Text {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 2 * fontMetrics.height
                        wrapMode: Text.WordWrap
                        verticalAlignment: Text.AlignTop
                        text: vista.mensajeError !== "" ? vista.mensajeError
                              : (esPC ? "Escriba las 4 cifras y pulse Intro." : "")
                        font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold
                        color: vista.mensajeError !== "" ? Estilo.critico : Estilo.texto2
                    }
                }
            }
        }
    }
}
