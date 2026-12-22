// Programación de riego y clima 
// Editable solo con el perfil técnico (supervisor.perfilTecnico). Formulario con validación
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../componentes"

Rectangle {
    id: vista
    property int numero: 2
    property int indice: supervisor.plantillas.indiceDe(numero)
    property var borrador: ({})
    property bool cambiado: false
    property string horaGuardado: ""
    readonly property var resultado: supervisor.plantillas.validar(borrador)
    readonly property bool editable: supervisor.perfilTecnico

    radius: 16
    color: Estilo.tarjeta
    border.color: Estilo.borde

    function copia(o) { return JSON.parse(JSON.stringify(o)) }
    function cargar() {
        var lista = supervisor.plantillas.plantillas
        if (indice >= 0 && indice < lista.length) borrador = copia(lista[indice])
        cambiado = false
        horaGuardado = ""
    }
    function poner(campo, valor) {
        var b = copia(borrador); b[campo] = valor; borrador = b; cambiado = true
    }
    function ponerRiego(s, campo, valor) {
        var b = copia(borrador); b.riego[s][campo] = valor; borrador = b; cambiado = true
    }
    function error(campo) { return !resultado.ok && resultado.campo === campo }

    onNumeroChanged: { indice = supervisor.plantillas.indiceDe(numero); cargar() }
    onIndiceChanged: cargar()
    Component.onCompleted: cargar()

    // Estados del formulario 
    StateGroup {
        id: estadoForm
        states: [
            State { name: "error"; when: !vista.resultado.ok },
            State { name: "guardado"; when: vista.horaGuardado !== "" && !vista.cambiado },
            State { name: "conCambios"; when: vista.cambiado },
            State { name: "sinCambios"; when: !vista.cambiado }
        ]
    }

    Dialog {
        id: dialogoNombre
        modal: true
        anchors.centerIn: Overlay.overlay
        width: 560
        padding: 24
        background: Rectangle { radius: 16; color: Estilo.tarjeta }
        Overlay.modal: Rectangle { color: "#8C1A1A1A" }
        onOpened: campoNombre.text = vista.borrador.nombre + " (copia)"
        contentItem: ColumnLayout {
            spacing: 16
            Text { text: "Guardar como plantilla nueva"; font.pixelSize: Estilo.fuenteTitulo; font.weight: Font.Bold; color: Estilo.texto }
            TextField {
                id: campoNombre
                Layout.fillWidth: true
                implicitHeight: Estilo.botonAlto
                font.pixelSize: Estilo.fuenteEtiqueta
                placeholderText: "Nombre de la plantilla"
                validator: RegularExpressionValidator { regularExpression: /^[A-Za-zÁÉÍÓÚáéíóúÑñ0-9 ·().,-]{1,40}$/ }
            }
            RowLayout {
                spacing: 16
                BotonIHM { Layout.fillWidth: true; text: "Cancelar"; onClicked: dialogoNombre.close() }
                BotonIHM {
                    Layout.fillWidth: true
                    tipo: campoNombre.text.trim().length > 0 ? "primario" : "bloqueado"
                    text: "Guardar"
                    onClicked: {
                        var i = supervisor.plantillas.guardarComo(campoNombre.text, vista.borrador)
                        dialogoNombre.close()
                        if (i >= 0) { vista.indice = i; vista.cambiado = true }
                    }
                }
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 12

        Text { text: "Programación · Invernadero " + vista.numero; font.pixelSize: 28; font.weight: Font.Bold; color: Estilo.texto }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Text { text: "Plantilla"; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2 }
            SelectorIHM {
                Layout.fillWidth: true
                model: supervisor.plantillas.plantillas
                textRole: "nombre"
                currentIndex: vista.indice
                enabled: vista.editable
                onActivated: (i) => { vista.indice = i; vista.cambiado = (i !== supervisor.plantillas.indiceDe(vista.numero)) }
            }
            SelectorIHM {
                implicitWidth: 170
                model: supervisor.plantillas.cultivos
                currentIndex: model.indexOf(vista.borrador.cultivo || "")
                enabled: vista.editable
                onActivated: (i) => vista.poner("cultivo", model[i])
            }
            SelectorIHM {
                implicitWidth: 230
                model: supervisor.plantillas.fases
                currentIndex: model.indexOf(vista.borrador.fase || "")
                enabled: vista.editable
                onActivated: (i) => vista.poner("fase", model[i])
            }
        }

        // Consignas de clima --------------------------
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: tablaClima.implicitHeight + 2
            radius: 12
            color: "transparent"
            border.color: Estilo.borde
            ColumnLayout {
                id: tablaClima
                anchors.left: parent.left; anchors.right: parent.right
                anchors.margins: 1
                spacing: 0
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 40
                    color: Estilo.fondo
                    radius: 12
                    RowLayout {
                        anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14
                        Text { Layout.preferredWidth: 230; text: "Clima"; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto2 }
                        Text { Layout.fillWidth: true; Layout.preferredWidth: 1; horizontalAlignment: Text.AlignHCenter; text: "Día"; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto2 }
                        Text { Layout.fillWidth: true; Layout.preferredWidth: 1; horizontalAlignment: Text.AlignHCenter; text: "Noche"; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto2 }
                    }
                }
                Repeater {
                    model: [
                        { t: "Ventilar a partir de (°C)", c: "ventilar", min: 10, max: 35, paso: 0.5, dec: 1 },
                        { t: "Calefacción (°C)", c: "calef", min: 5, max: 25, paso: 0.5, dec: 1 },
                        { t: "Ventanas, máximo (%)", c: "ventanasMax", min: 0, max: 100, paso: 5, dec: 0 }
                    ]
                    RowLayout {
                        required property var modelData
                        readonly property var configuracion: modelData
                        Layout.fillWidth: true
                        Layout.leftMargin: 14; Layout.rightMargin: 14
                        Layout.topMargin: 4; Layout.bottomMargin: 4
                        Text { Layout.preferredWidth: 230; text: modelData.t; wrapMode: Text.WordWrap; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.Medium; color: Estilo.texto }
                        Repeater {
                            model: ["Dia", "Noche"]
                            Stepper {
                                required property var modelData
                                readonly property string campo: configuracion.c + modelData
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                tamanoBoton: 48; tamanoValor: 20; anchoValor: 80
                                valor: vista.borrador[campo] || 0
                                minimo: configuracion.min; maximo: configuracion.max
                                paso: configuracion.paso; decimales: configuracion.dec
                                editable: vista.editable
                                error: vista.error(campo)
                                onModificado: (v) => vista.poner(campo, v)
                            }
                        }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Layout.leftMargin: 14; Layout.rightMargin: 14
                    Layout.topMargin: 4; Layout.bottomMargin: 4
                    Text { Layout.preferredWidth: 230; text: "Sombreo desde (W/m²)"; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.Medium; color: Estilo.texto }
                    Stepper {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1   // mismo ancho que la columna Noche
                        tamanoBoton: 48; tamanoValor: 20; anchoValor: 80
                        valor: vista.borrador.sombreo || 0; minimo: 200; maximo: 1000; paso: 50
                        editable: vista.editable; error: vista.error("sombreo")
                        onModificado: (v) => vista.poner("sombreo", v)
                    }
                    Text { Layout.fillWidth: true; Layout.preferredWidth: 1; text: "—"; horizontalAlignment: Text.AlignHCenter; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2 }
                }
                RowLayout {
                    Layout.fillWidth: true
                    Layout.leftMargin: 14; Layout.rightMargin: 14
                    Layout.topMargin: 4; Layout.bottomMargin: 6
                    Text { Layout.preferredWidth: 230; text: "Helada: aviso / crítica (°C)"; wrapMode: Text.WordWrap; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.Medium; color: Estilo.texto }
                    Stepper {
                        Layout.preferredWidth: 1
                        Layout.fillWidth: true
                        tamanoBoton: 48; tamanoValor: 20; anchoValor: 80
                        valor: vista.borrador.heladaAviso || 0; minimo: 0; maximo: 10; paso: 0.1; decimales: 1
                        editable: vista.editable; error: vista.error("heladaAviso")
                        onModificado: (v) => vista.poner("heladaAviso", v)
                    }
                    Stepper {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        tamanoBoton: 48; tamanoValor: 20; anchoValor: 80
                        valor: vista.borrador.heladaCritica || 0; minimo: -2; maximo: 10; paso: 0.1; decimales: 1
                        editable: vista.editable; error: vista.error("heladaCritica")
                        onModificado: (v) => vista.poner("heladaCritica", v)
                    }
                }
            }
        }

        // Error de validación con causa y solución 
        Rectangle {
            visible: estadoForm.state === "error"
            Layout.fillWidth: true
            implicitHeight: textoError.implicitHeight + 20
            radius: 10
            color: Estilo.criticoFondo
            border.width: 2
            border.color: Estilo.critico
            RowLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10
                ChipEstado { estado: "alarma"; texto: "No se puede guardar" }
                Text {
                    id: textoError
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: vista.resultado.mensaje || ""
                    font.pixelSize: Estilo.fuenteMinima
                    font.weight: Font.Medium
                    color: Estilo.texto
                }
            }
        }

        // Riego por sector ------------------------------------------
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: tablaRiego.implicitHeight + 2
            radius: 12
            color: "transparent"
            border.color: Estilo.borde
            ColumnLayout {
                id: tablaRiego
                anchors.left: parent.left; anchors.right: parent.right
                anchors.margins: 1
                spacing: 0
                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 40
                    color: Estilo.fondo
                    radius: 12
                    RowLayout {
                        anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14
                        spacing: 10
                        Repeater {
                            model: [ ["Riego", 100], ["Inicio", 110], ["Duración (min)", 0], ["Veces/día", 0], ["Mínimo suelo", 0] ]
                            Text {
                                required property var modelData
                                Layout.preferredWidth: modelData[1] > 0 ? modelData[1] : 1
                                Layout.fillWidth: modelData[1] === 0
                                horizontalAlignment: modelData[0] === "Riego" ? Text.AlignLeft : Text.AlignHCenter
                                text: modelData[0]; font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto2
                            }
                        }
                    }
                }
                Repeater {
                    model: 4
                    RowLayout {
                        id: filaRiego
                        required property int index
                        readonly property var r: (vista.borrador.riego || [])[index] || ({})
                        Layout.fillWidth: true
                        Layout.leftMargin: 14; Layout.rightMargin: 14
                        Layout.topMargin: 3; Layout.bottomMargin: 3
                        spacing: 10
                        Text { Layout.preferredWidth: 100; text: "Sector " + (filaRiego.index + 1); font.pixelSize: Estilo.fuenteMinima; font.weight: Font.DemiBold; color: Estilo.texto }
                        TextField {
                            Layout.preferredWidth: 110
                            implicitHeight: 48
                            text: filaRiego.r.inicio || ""
                            font.pixelSize: Estilo.fuenteEtiqueta
                            horizontalAlignment: TextInput.AlignHCenter
                            enabled: vista.editable
                            inputMethodHints: Qt.ImhTime
                            validator: RegularExpressionValidator { regularExpression: /^([01]?\d|2[0-3]):[0-5]\d$/ }
                            background: Rectangle {
                                radius: 8
                                color: vista.error("riego." + filaRiego.index + ".inicio") ? Estilo.criticoFondo : Estilo.tarjeta
                                border.width: 2
                                border.color: vista.error("riego." + filaRiego.index + ".inicio") ? Estilo.critico : Estilo.borde
                            }
                            onEditingFinished: if (acceptableInput && text !== filaRiego.r.inicio) vista.ponerRiego(filaRiego.index, "inicio", text.length === 4 ? "0" + text : text)
                        }
                        Repeater {
                            model: [ { c: "duracion", min: 1, max: 60, paso: 1, s: "" },
                                     { c: "veces", min: 1, max: 6, paso: 1, s: "" },
                                     { c: "minimo", min: 10, max: 60, paso: 1, s: " %" } ]
                            Stepper {
                                required property var modelData
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                tamanoBoton: 48; tamanoValor: 20; anchoValor: 50
                                valor: filaRiego.r[modelData.c] || 0
                                minimo: modelData.min; maximo: modelData.max; paso: modelData.paso
                                sufijo: modelData.s
                                editable: vista.editable
                                error: vista.error("riego." + filaRiego.index + "." + modelData.c)
                                onModificado: (v) => vista.ponerRiego(filaRiego.index, modelData.c, v)
                            }
                        }
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }

        Text {
            visible: estadoForm.state === "guardado"
            text: "Guardado y aplicado al Invernadero " + vista.numero + " a las " + vista.horaGuardado + "."
            font.pixelSize: Estilo.fuenteMinima
            color: Estilo.normal
        }
        Text {
            visible: !vista.editable
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: "Solo consulta. Para cambiar la programación, salga y entre como técnico agrónomo."
            font.pixelSize: Estilo.fuenteMinima
            font.weight: Font.DemiBold
            color: Estilo.texto2
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            BotonIHM {
                Layout.fillWidth: true
                text: "Descartar cambios"
                tipo: vista.cambiado ? "secundario" : "bloqueado"
                onClicked: { vista.indice = supervisor.plantillas.indiceDe(vista.numero); vista.cargar() }
            }
            BotonIHM {
                Layout.fillWidth: true
                text: "Guardar como plantilla"
                tipo: vista.editable && vista.resultado.ok ? "secundario" : "bloqueado"
                onClicked: dialogoNombre.open()
            }
            BotonIHM {
                Layout.fillWidth: true
                text: "Guardar y aplicar"
                tipo: vista.editable && vista.cambiado && vista.resultado.ok ? "primario" : "bloqueado"
                onClicked: {
                    var r = supervisor.plantillas.guardarYAplicar(vista.numero, vista.indice, vista.borrador)
                    if (r.ok) { vista.cambiado = false; vista.horaGuardado = supervisor.horaTexto }
                }
            }
        }
    }
}
