// Colores y tamaños de toda la aplicación 
pragma Singleton
import QtQuick

QtObject {
    // Neutros
    readonly property color fondo:          "#E8EAED" 
    readonly property color tarjeta:        "#FFFFFF"
    readonly property color borde:          "#C4C7CC"
    readonly property color texto:          "#1A1A1A"
    readonly property color texto2:         "#4A4F57"
    readonly property color bloqueado:      "#D5D8DC"

    // Estados (nunca solo color: siempre con icono y texto)
    readonly property color normal:         "#2E7D32"
    readonly property color normalFondo:    "#E8F5E9"
    readonly property color aviso:          "#F2A900"
    readonly property color avisoFondo:     "#FFF4D6"
    readonly property color critico:        "#C62828"
    readonly property color criticoFondo:   "#FDECEA"
    readonly property color sinDatos:       "#9E9E9E"
    readonly property color sinDatosFondo:  "#EEEEEE"
    readonly property color manual:         "#1565C0"
    readonly property color manualFondo:    "#E3EEFB"

    // Humedad del suelo 
    readonly property color sueloSeco:      "#F2F8FA"
    readonly property color sueloHumedo:    "#B9DCE6"

    // Curvas de la gráfica (un color y una leyenda por variable)
    readonly property var coloresSerie: ({
        "tCentro": "#6A1B9A", "tPerimetro": "#00838F", "tExterior": "#795548",
        "hCentro": "#3949AB", "hPerimetro": "#5C6BC0",
        "suelo1": "#2E7D32", "suelo2": "#00897B", "suelo3": "#7CB342", "suelo4": "#558B2F",
        "radiacion": "#EF6C00"
    })

    // Tipografía en píxeles (18 pt, 24 px)
    readonly property int fuenteMinima:   18
    readonly property int fuenteEtiqueta: 20
    readonly property int fuenteFila:     20
    readonly property int fuenteTitulo:   26
    readonly property int fuenteValor:    34
    readonly property int fuenteGrande:   52

    // Métricas táctiles (≥ 48 px; 56 px por el uso con guantes)
    readonly property int botonAlto:      56
    readonly property int botonMinimo:    48
    readonly property int separacion:     8
    readonly property int margen:         16
    readonly property int radio:          12
    readonly property int barraAlto:      64
    readonly property int navegacionAncho: 124

    // Utilidades
    function colorGravedad(g) { return g === 2 ? critico : (g === 1 ? aviso : borde) }
    function fondoGravedad(g) { return g === 2 ? criticoFondo : (g === 1 ? avisoFondo : tarjeta) }
     // Fondo según la humedad del suelo
    function fondoHumedad(v) {
        var t = Math.max(0, Math.min(1, (v - 20) / 30))
        return Qt.rgba(sueloSeco.r + (sueloHumedo.r - sueloSeco.r) * t,
                       sueloSeco.g + (sueloHumedo.g - sueloSeco.g) * t,
                       sueloSeco.b + (sueloHumedo.b - sueloSeco.b) * t, 1)
    }
    // 7.8 -> "7,8"; NaN -> "Sin señal"
    function num(v, decimales) {
        if (v === undefined || v === null || isNaN(v)) return "Sin señal"
        return Number(v).toFixed(decimales === undefined ? 1 : decimales).replace(".", ",")
    }
    function valido(v) { return v !== undefined && v !== null && !isNaN(v) }
}