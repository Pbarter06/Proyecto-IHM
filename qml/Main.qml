// Ventana principal. Navegación con StackView 
//  - Panel táctil (1024 × 600): barra de navegación fija a la izquierda con 4 destinos.
//  - PC (1920 × 1080): barra superior; Históricos y Programación en paralelo.
// Las vistas solo emiten señales; aquí se decide a dónde se navega.
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "componentes"
import "vistas"

ApplicationWindow {
    id: ventana
    width: esPC ? 1920 : 1024
    height: esPC ? 1080 : 600
    minimumWidth: 1024
    minimumHeight: 600
    visible: true
    title: "Supervisión de invernaderos"
    color: Estilo.fondo
    font.pixelSize: Estilo.fuenteMinima

    property int pestana: 0     // 0 Panel, 1 Alarmas, 2 Históricos, 3 Plantillas

    // Navegación ----------------------------------------------------------------
    function irA(indice) {
        pestana = indice
        var c = [compPanel, compAlarmas, compHistoricos, compPlantillas][indice]
        pila.replace(null, c, {}, StackView.Immediate)
    }
    function abrirInvernadero(n) { pila.push(compDetalle, { numero: n }) }
    function abrirControl(n, act, textoVolver) {
        pila.push(compControl, { numero: n, actuador: act, textoVolver: textoVolver })
    }
    function abrirAlarma(id) {
        if (id < 0) return
        pila.push(compDetalleAlarma, { alarmaId: id,
                                       textoVolver: pestana === 1 ? "Alarmas" : "Volver" })
    }
    function volver() { if (pila.depth > 1) pila.pop() }
    
    //Reducción de tamaño en proporción 
    readonly property real escala: esPC ? Math.min(1, width / 1920, height / 1000) : 1

    ColumnLayout {
        width: parent.width / ventana.escala
        height: parent.height / ventana.escala
        scale: ventana.escala
        transformOrigin: Item.TopLeft
        spacing: 0
        enabled: supervisor.usuario !== "" 

        // Barra superior del PC
        Rectangle {
            visible: esPC
            Layout.fillWidth: true
            implicitHeight: 76
            color: Estilo.tarjeta
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Estilo.borde }
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 24
                anchors.rightMargin: 24
                spacing: 12
                Text { text: "Invernaderos"; font.pixelSize: 28; font.weight: Font.Bold; color: Estilo.texto }
                Item { implicitWidth: 12 }
                // La misma barra que en el panel, en horizontal
                BarraNavegacion {
                    horizontal: true
                    Layout.fillHeight: true
                    Layout.bottomMargin: 1
                    actual: ventana.pestana
                    destinos: [
                        { texto: "Panel", icono: "panel", indice: 0 },
                        { texto: "Alarmas", icono: "alarmas", indice: 1 },
                        { texto: "Históricos y programación", icono: "historicos", indice: 2 }
                    ]
                    onSeleccionada: (indice) => ventana.irA(indice)
                }
                Item { Layout.fillWidth: true }
                Text { text: supervisor.usuario; font.pixelSize: Estilo.fuenteEtiqueta; font.weight: Font.DemiBold; color: Estilo.texto }
                BotonSalir {}
                Item { implicitWidth: 12 }
                Text { text: supervisor.exteriorTexto; font.pixelSize: Estilo.fuenteEtiqueta; color: Estilo.texto2 }
                Text { text: supervisor.horaTexto; font.pixelSize: 22; font.weight: Font.DemiBold; color: Estilo.texto2 }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // Navegación del panel táctil, a la izquierda
            BarraNavegacion {
                visible: !esPC
                Layout.fillHeight: true
                actual: ventana.pestana
                onSeleccionada: (indice) => ventana.irA(indice)
            }

            StackView {
                id: pila
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                initialItem: compPanel
            }
        }
    }

    // Acceso por perfil ------------------------------------------------------
    PantallaAcceso {
        anchors.fill: parent
        z: 5
        visible: supervisor.usuario === ""
    }
    Connections {
        target: supervisor
        function onSesionCambiada() { ventana.irA(0) }
    }

    // Vistas ---------------------------------------
    Component {
        id: compPanel
        PanelPrincipal {
            completa: esPC
            onAbrirInvernadero: (n) => ventana.abrirInvernadero(n)
            onAbrirAlarma: (id) => ventana.abrirAlarma(id)
        }
    }
    Component {
        id: compAlarmas
        CentroAlarmas { onAbrirAlarma: (id) => ventana.abrirAlarma(id) }
    }
    Component {
        id: compHistoricos
        Loader {
            property int numero: 2
            sourceComponent: esPC ? compHistProgPC : compHistPanel
            Component {
                id: compHistPanel
                Historicos {
                    numero: parent ? parent.numero : 2
                    onAbrirAlarma: (id) => ventana.abrirAlarma(id)
                }
            }
            Component {
                id: compHistProgPC
                HistoricosProgramacion {
                    numero: parent ? parent.numero : 2
                    onAbrirAlarma: (id) => ventana.abrirAlarma(id)
                }
            }
        }
    }
    Component {
        id: compPlantillas
        Plantillas {}
    }
    Component {
        id: compDetalle
        DetalleInvernadero {
            textoVolver: "Panel"
            onVolver: ventana.volver()
            onAbrirControl: (act) => ventana.abrirControl(numero, act, "Invernadero " + numero)
            onAbrirAlarma: (id) => ventana.abrirAlarma(id)
        }
    }
    Component {
        id: compControl
        ControlManual { onVolver: ventana.volver() }
    }
    Component {
        id: compDetalleAlarma
        DetalleAlarma {
            onVolver: ventana.volver()
            onAbrirControl: (n, act) => ventana.abrirControl(n, act, "Alarma")
        }
    }

    // Simulador ------------------------------------------------------------------------------
    property int revFallos: 0
    Connections {
        target: simulador
        function onFallosCambiados() { ventana.revFallos++ }
    }
    function aviso(texto) { textoAvisoSim.text = "Simulador: " + texto; avisoSim.opacity = 1; temporizadorAviso.restart() }

    Shortcut {
        sequence: "F1"
        onActivated: { simulador.provocarHelada(!simulador.heladaActiva); ventana.aviso(simulador.heladaActiva ? "helada provocada" : "helada quitada") }
    }
    Shortcut {
        sequence: "F2"
        onActivated: {
            var a = !simulador.averiaBombaActiva(2)
            simulador.provocarAveriaBomba(2, a)
            ventana.aviso(a ? "bomba del Invernadero 3 averiada (salta al ordenar la marcha)" : "bomba del Invernadero 3 reparada")
        }
    }
    Shortcut {
        sequence: "F3"
        onActivated: {
            var a = !simulador.sensorSinDatosActivo(1, 3)
            simulador.provocarSensorSinDatos(1, 3, a)
            ventana.aviso(a ? "sensor de suelo del sector 4 (Invernadero 2) sin datos" : "sensor del sector 4 recuperado")
        }
    }
    Shortcut {
        sequence: "F4"
        onActivated: { simulador.provocarCorteAgua(!simulador.corteAguaActivo); ventana.aviso(simulador.corteAguaActivo ? "corte de agua" : "vuelve el agua") }
    }
    Shortcut {
        sequence: "F12"
        onActivated: { simulador.restablecer(); ventana.aviso("todos los fallos quitados") }
    }
    Shortcut { sequence: "F9"; onActivated: panelSimulador.open() }

    Rectangle {
        id: avisoSim
        opacity: 0
        visible: opacity > 0
        z: 10
        anchors.horizontalCenter: parent.horizontalCenter
        y: 80
        width: textoAvisoSim.implicitWidth + 32
        height: 48
        radius: 24
        color: Estilo.texto
        Text { id: textoAvisoSim; anchors.centerIn: parent; color: "white"; font.pixelSize: Estilo.fuenteMinima }
        Behavior on opacity { NumberAnimation { duration: 250 } }
        Timer { id: temporizadorAviso; interval: 3000; onTriggered: avisoSim.opacity = 0 }
    }

    Drawer {
        id: panelSimulador
        edge: Qt.RightEdge
        width: 420
        height: ventana.height
        background: Rectangle { color: Estilo.tarjeta }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 12
            Text { text: "Simulador de fallos"; font.pixelSize: Estilo.fuenteTitulo; font.weight: Font.Bold; color: Estilo.texto }
            Text { Layout.fillWidth: true; wrapMode: Text.WordWrap; text: "Solo para la demostración. Atajos: F1 helada, F2 bomba, F3 sensor, F4 agua, F12 quitar todo."; font.pixelSize: Estilo.fuenteMinima; color: Estilo.texto2 }
            Repeater {
                model: [ { t: "Helada", f: function(v) { simulador.provocarHelada(v) }, e: function() { return simulador.heladaActiva } },
                         { t: "Bomba del Invernadero 3 averiada", f: function(v) { simulador.provocarAveriaBomba(2, v) }, e: function() { return simulador.averiaBombaActiva(2) } },
                         { t: "Sensor del sector 4 (Inv. 2) sin datos", f: function(v) { simulador.provocarSensorSinDatos(1, 3, v) }, e: function() { return simulador.sensorSinDatosActivo(1, 3) } },
                         { t: "Corte de agua", f: function(v) { simulador.provocarCorteAgua(v) }, e: function() { return simulador.corteAguaActivo } } ]
                Switch {
                    required property var modelData
                    Layout.fillWidth: true
                    implicitHeight: Estilo.botonAlto
                    text: modelData.t
                    font.pixelSize: Estilo.fuenteMinima
                    checked: { ventana.revFallos; return modelData.e() }
                    onToggled: modelData.f(checked)
                }
            }
            BotonIHM { Layout.fillWidth: true; text: "Quitar todos los fallos"; onClicked: simulador.restablecer() }
            Item { Layout.fillHeight: true }
        }
    }
}