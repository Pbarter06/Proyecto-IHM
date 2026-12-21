// Gráfica de tendencias dibujada con Canvas (sin módulos extra).
//  - Eje izquierdo: °C. Eje derecho: % (humedad, suelo; radiación ÷10).
//  - Los tramos "Sin señal" (NaN) cortan la curva: no se interpolan.
//  - Marcadores de alarmas: al tocarlos se abre el detalle (E2 CU-03).
//  - Al pasar el cursor / tocar, se ve el valor exacto y la hora.
import QtQuick

Item {
    id: grafica
    property var datos: ({})            // resultado de supervisor.serie()
    property var variables: []          // claves visibles, p. ej. ["tCentro", "tPerimetro"]
    property bool marcadores: true
    property int fuente: Estilo.fuenteMinima
    signal eventoPulsado(int alarmaId)

    readonly property int margenIzq: 64
    readonly property int margenDer: 64
    readonly property int margenSup: 18
    readonly property int margenInf: 36
    property int indiceCursor: -1

    function esTemperatura(k) { return k.charAt(0) === "t" }
    function hayDerecho() {
        for (var i = 0; i < variables.length; ++i) if (!esTemperatura(variables[i])) return true
        return false
    }
    function hayIzquierdo() {
        for (var i = 0; i < variables.length; ++i) if (esTemperatura(variables[i])) return true
        return false
    }
    // Rango del eje de temperatura ajustado a los datos (múltiplos de 5)
    function rangoT() {
        var mn = 1e9, mx = -1e9
        for (var i = 0; i < variables.length; ++i) {
            var k = variables[i]
            if (!esTemperatura(k) || !datos[k]) continue
            var s = datos[k]
            for (var j = 0; j < s.length; ++j) if (!isNaN(s[j])) { mn = Math.min(mn, s[j]); mx = Math.max(mx, s[j]) }
        }
        if (mn > mx) return [0, 30]
        return [Math.floor((mn - 1) / 5) * 5, Math.max(Math.ceil((mx + 1) / 5) * 5, Math.floor((mn - 1) / 5) * 5 + 10)]
    }
    function xPx(f) { return margenIzq + f * (width - margenIzq - margenDer) }
    function yT(v, r) { return margenSup + (1 - (v - r[0]) / (r[1] - r[0])) * (height - margenSup - margenInf) }
    function yP(v) { return margenSup + (1 - v / 100) * (height - margenSup - margenInf) }

    onDatosChanged: lienzo.requestPaint()
    onVariablesChanged: lienzo.requestPaint()
    onMarcadoresChanged: lienzo.requestPaint()
    onWidthChanged: lienzo.requestPaint()
    onHeightChanged: lienzo.requestPaint()

    Canvas {
        id: lienzo
        anchors.fill: parent
        onPaint: {
            var c = getContext("2d")
            c.reset()
            var r = grafica.rangoT()
            var izq = grafica.hayIzquierdo(), der = grafica.hayDerecho()
            c.font = grafica.fuente + "px sans-serif"
            c.textBaseline = "middle"
            // Rejilla y ejes
            for (var k = 0; k <= 4; ++k) {
                var y = grafica.margenSup + k / 4 * (height - grafica.margenSup - grafica.margenInf)
                c.strokeStyle = "#D5D8DC"; c.lineWidth = 1
                c.beginPath(); c.moveTo(grafica.margenIzq, y); c.lineTo(width - grafica.margenDer, y); c.stroke()
                c.fillStyle = Estilo.texto2
                if (izq) {
                    c.textAlign = "right"
                    c.fillText(Math.round(r[1] - k / 4 * (r[1] - r[0])) + " °C", grafica.margenIzq - 8, y)
                }
                if (der) {
                    c.textAlign = "left"
                    c.fillText((100 - k * 25) + " %", width - grafica.margenDer + 8, y)
                }
            }
            // Marcas de tiempo
            var marcas = grafica.datos.marcas || []
            c.textBaseline = "top"
            for (var m = 0; m < marcas.length; ++m) {
                var xm = grafica.xPx(m / 4)
                c.textAlign = m === 0 ? "left" : (m === marcas.length - 1 ? "right" : "center")
                c.fillText(marcas[m], xm, height - grafica.margenInf + 8)
            }
            // Marcadores de eventos (alarmas)
            var ev = grafica.datos.eventos || []
            if (grafica.marcadores) {
                for (var e = 0; e < ev.length; ++e) {
                    var xe = grafica.xPx(ev[e].x)
                    var col = ev[e].gravedad === 2 ? Estilo.critico : Estilo.aviso
                    c.strokeStyle = col; c.lineWidth = 2
                    c.setLineDash([6, 4])
                    c.beginPath(); c.moveTo(xe, grafica.margenSup); c.lineTo(xe, height - grafica.margenInf); c.stroke()
                    c.setLineDash([])
                    c.fillStyle = col
                    c.beginPath(); c.moveTo(xe - 9, grafica.margenSup - 4); c.lineTo(xe + 9, grafica.margenSup - 4)
                    c.lineTo(xe, grafica.margenSup + 10); c.closePath(); c.fill()
                }
            }
            // Curvas: un trazo por tramo con datos; NaN corta la línea
            var xs = grafica.datos.x || []
            for (var v = 0; v < grafica.variables.length; ++v) {
                var clave = grafica.variables[v]
                var serie = grafica.datos[clave]
                if (!serie) continue
                c.strokeStyle = Estilo.coloresSerie[clave]
                c.lineWidth = 3
                c.setLineDash(clave === "tExterior" || clave === "radiacion" ? [8, 5] : [])
                c.beginPath()
                var dentro = false
                for (var j = 0; j < serie.length; ++j) {
                    var val = serie[j]
                    if (isNaN(val)) { dentro = false; continue }
                    var px = grafica.xPx(xs[j])
                    var py = grafica.esTemperatura(clave) ? grafica.yT(val, r) : grafica.yP(val)
                    if (!dentro) { c.moveTo(px, py); dentro = true } else c.lineTo(px, py)
                }
                c.stroke()
                c.setLineDash([])
            }
            // Cursor
            if (grafica.indiceCursor >= 0 && grafica.indiceCursor < xs.length) {
                var xc = grafica.xPx(xs[grafica.indiceCursor])
                c.strokeStyle = Estilo.texto2; c.lineWidth = 1
                c.beginPath(); c.moveTo(xc, grafica.margenSup); c.lineTo(xc, height - grafica.margenInf); c.stroke()
            }
        }
    }

    // Texto de la hora del punto bajo el cursor
    function horaDe(f) {
        if (!datos.fin) return ""
        var fin = new Date(datos.fin)
        var t = new Date(fin.getTime() - (1 - f) * datos.minutos * 60000)
        return datos.minutos > 2880 ? Qt.formatDateTime(t, "dd/MM HH:mm") : Qt.formatDateTime(t, "HH:mm")
    }
    function nombreDe(k) {
        return ({ tCentro: "Temp. centro", tPerimetro: "Temp. perímetro", tExterior: "Temp. exterior",
                  hCentro: "Humedad centro", hPerimetro: "Humedad perímetro", radiacion: "Radiación",
                  suelo1: "Suelo sector 1", suelo2: "Suelo sector 2", suelo3: "Suelo sector 3",
                  suelo4: "Suelo sector 4" })[k]
    }
    function valorDe(k, v) {
        if (isNaN(v)) return "Sin señal"
        if (esTemperatura(k)) return Estilo.num(v, 1) + " °C"
        if (k === "radiacion") return Math.round(v * 10) + " W/m²"
        return Estilo.num(v, 0) + " %"
    }

    Rectangle {
        id: tooltip
        visible: grafica.indiceCursor >= 0 && grafica.variables.length > 0
        color: Estilo.texto
        radius: 8
        width: columna.implicitWidth + 20
        height: columna.implicitHeight + 14
        z: 2
        x: {
            var xs = grafica.datos.x || []
            if (grafica.indiceCursor < 0 || grafica.indiceCursor >= xs.length) return 0
            var px = grafica.xPx(xs[grafica.indiceCursor])
            return px + 14 + width > grafica.width ? px - 14 - width : px + 14
        }
        y: grafica.margenSup + 8
        Column {
            id: columna
            anchors.centerIn: parent
            spacing: 2
            Text {
                text: grafica.horaDe(((grafica.datos.x || [])[grafica.indiceCursor]) || 0)
                color: "white"; font.pixelSize: grafica.fuente; font.weight: Font.Bold
            }
            Repeater {
                model: grafica.indiceCursor >= 0 ? grafica.variables : []
                Text {
                    required property var modelData
                    text: grafica.nombreDe(modelData) + ": "
                          + grafica.valorDe(modelData, (grafica.datos[modelData] || [])[grafica.indiceCursor])
                    color: "white"; font.pixelSize: grafica.fuente
                }
            }
        }
    }

    function indiceMasCercano(px) {
        var xs = datos.x || []
        var mejor = -1, d = 1e9
        for (var i = 0; i < xs.length; ++i) {
            var di = Math.abs(xPx(xs[i]) - px)
            if (di < d) { d = di; mejor = i }
        }
        return mejor
    }
    function eventoCercano(px) {
        var ev = datos.eventos || []
        for (var e = 0; e < ev.length; ++e)
            if (Math.abs(xPx(ev[e].x) - px) < 24) return ev[e].id
        return -1
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        onPositionChanged: (raton) => { grafica.indiceCursor = grafica.indiceMasCercano(raton.x); lienzo.requestPaint() }
        onExited: { grafica.indiceCursor = -1; lienzo.requestPaint() }
        onClicked: (raton) => {
            var id = grafica.marcadores ? grafica.eventoCercano(raton.x) : -1
            if (id >= 0) grafica.eventoPulsado(id)
            else { grafica.indiceCursor = grafica.indiceMasCercano(raton.x); lienzo.requestPaint() }
        }
    }
}
