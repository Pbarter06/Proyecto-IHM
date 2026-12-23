# Supervisión de invernaderos · IHM (Opción A)

Proyecto de la asignatura Interfaz Humano-Máquina (IHM), Universitat Politècnica de València.

## Participantes

- Paula Barona Terol
- Finn Alai Perea Oltman
- Ainhoa López Gómez

## Descripción del proyecto

Aplicación para supervisar y controlar 3 invernaderos automatizados que contienen los siguientes cultivos: tomate y pimiento. Muestra de un
vistazo el clima, la humedad del suelo y el estado de los equipos, avisa de las alarmas y explica qué
hacer en cada una para su resolución. También permite manejar los equipos a mano, consultar históricos y programar el
clima y el riego con plantillas de cultivo predeterminadas.

Está pensada para dos perfiles: el **operario**, que trabaja en la caseta con un panel táctil, y el
**técnico agrónomo**, que analiza los datos y ajusta las plantillas.

Está hecha con **Qt 6 · Qt Quick (QML) + lógica en C++**, a partir del «_Prototipo Final_» desarrollado en Figma.

Tiene dos versiones de la misma interfaz:

| Versión | Pantalla | Navegación |
|---|---|---|
| Panel táctil de la caseta | 1024 × 600 | Barra fija a la izquierda: Panel · Alarmas · Históricos · Plantillas |
| Ordenador de la oficina | 1920 × 1080 | Barra arriba: Panel · Alarmas · Históricos y programación |

Las dos barras son el mismo componente (`BarraNavegacion.qml`), en vertical o en horizontal: mismos iconos,
destino actual en azul claro y contador con las alarmas activas. Así la navegación es igual en las dos
versiones y no se confunde con los botones (consistencia, Nielsen H4).

## Requisitos

- Qt 6.4 o posterior con los módulos **Qt Quick, Qt Quick Controls 2, Qt SQL (driver SQLite) y Qt Multimedia**.
- Compilador C++17 (MinGW o MSVC en Windows, GCC/Clang en Linux y macOS).

## Compilar y ejecutar

**Con Qt Creator:** abrir `InvernaderoIHM.pro`, elegir el kit de Qt 6 y pulsar *Ejecutar*.
Si aparece «No executable specified», cerrar Qt Creator, borrar las carpetas `.qtcreator` y `build`, y volver a
abrir el proyecto: esa configuración es de otro ordenador.

**Desde terminal:**

```bash
mkdir -p build && cd build
qmake6 ../InvernaderoIHM.pro     # o qmake, según la instalación
make                             # mingw32-make / nmake en Windows
./InvernaderoIHM --panel         # versión panel 1024 × 600
./InvernaderoIHM --pc            # versión oficina 1920 × 1080
```

Opciones (en Qt Creator: *Proyectos → Ejecutar → Argumentos de la línea de comandos*):

| Opción | Qué hace |
|---|---|
| `--panel` / `--pc` | Fuerza la versión. Sin ninguna, se elige sola según el ancho de pantalla (≥ 1600 px → PC). |
| `--velocidad <ms>` | Milisegundos reales por minuto simulado (por defecto 1000). Con 100 todo va 10 veces más rápido. |
| `--demo` | Arranca con el escenario de ejemplo: helada, sensor del sector 4 del Inv 2 sin datos y bomba del Inv 3 averiada. |

## Acceso por perfil

Al abrir la aplicación, y tras pulsar el icono de salir (una puerta con una flecha), se elige el perfil:

| Perfil | Cómo entrar | Qué puede hacer |
|---|---|---|
| Operario | Un toque, sin código | Supervisar, reconocer alarmas y control manual. Plantillas solo en consulta. |
| Técnico agrónomo | Código de 4 cifras: **1234** | Todo lo anterior y además editar, guardar y aplicar plantillas (en el panel y en el PC). |

En el PC, el código se escribe con el teclado del ordenador; en el panel, con el teclado en pantalla.

Es una identificación sencilla para separar los dos perfiles. El código está en `supervisor.cpp`
(`CodigoTecnico`). Si hay alarmas activas, la pantalla de acceso lo avisa. Cada entrada y salida
queda registrada como evento, y al reconocer una alarma se guarda el perfil y el lugar
(p. ej. «Operario (caseta)»).

La pantalla de acceso es la única con imagen de fondo. La imagen lleva un velo que la suaviza y el
texto va sobre un recuadro liso, para mantener el contraste. Las pantallas de supervisión usan un
fondo neutro. Mientras nadie ha entrado, el resto de la interfaz no recibe toques.

## Panel principal y detalle de invernadero

Cada invernadero tiene una tarjeta con su cultivo, temperatura, humedad, modo y alarmas activas.
En el PC se añaden las zonas, la humedad del suelo por sector y una columna con todas las alarmas.

- **Cultivo:** un dibujo de tomate o de pimiento que cambia con la plantilla aplicada. Va en gris
  porque el color se reserva para los estados.
- **Alarmas de la tarjeta:** ordenadas de más a menos grave y, a igual gravedad, de más a menos reciente.

| Situación | Qué se muestra |
|---|---|
| Caben todas (hasta 3 en el panel y 5 en el PC) | Una línea por alarma |
| No caben todas | Una línea por categoría con su cuenta, p. ej. «Sector 1 sin señal +2» |
| Tampoco caben las categorías | Las más graves y una última línea, p. ej. «Otras alarmas +4» |

En el **detalle de invernadero** hay tres columnas: clima, humedad del suelo y equipos.

- **Zonas y sectores:** las zonas de clima (centro y perímetro) son dos tarjetas separadas y los 4 sectores de
  riego van juntos en un único recuadro, para que no se confundan (Gestalt, región común).
- **Humedad del suelo:** el fondo de cada sector es un azul más intenso cuanta más humedad hay, del 20 % al 50 %.
  El porcentaje está siempre escrito, para no depender solo del color. El gris queda solo para «Sin señal».
  Es un azul distinto del que marca el modo Manual.
- **Equipos:** cada fila abre el control manual de ese equipo. Si está en Manual, se destaca en azul.

## Teclas para la demostración

| Tecla | Fallo simulado |
|---|---|
| F1 | Helada (activa / desactiva) |
| F2 | Avería de la bomba del Invernadero 3 (salta cuando el sistema la manda arrancar) |
| F3 | Sensor de suelo del sector 4 del Invernadero 2 sin datos |
| F4 | Corte de agua general |
| F12 | Restablecer todo |
| F9 | Panel lateral con interruptores para los mismos fallos |

## Estructura

```
InvernaderoIHM.pro          proyecto qmake
qml.qrc                     recursos (QML, sonido, imagen)
main.cpp                    arranque, opciones y exposición de objetos a QML
simulador.h/.cpp            simulador SUSTITUTO (ver más abajo)
supervisor.h/.cpp           lógica: control automático, alarmas, órdenes, históricos
alarmamodel.h/.cpp          QAbstractListModel de alarmas + registro SQLite
alarmafiltro.h/.cpp         QSortFilterProxyModel (filtro por invernadero / histórico)
invernaderomodel.h/.cpp     QAbstractListModel con el resumen y los avisos de cada invernadero
plantillas.h/.cpp           plantillas de cultivo (JSON) y su validación
qml/Main.qml                ventana, navegación (StackView) y atajos de demo
qml/componentes/            Estilo (Singleton) y componentes reutilizables
qml/vistas/                 pantalla de acceso y las vistas 0–6 del diseño conceptual
imagenes/fondo_acceso.jpg   imagen de fondo de la pantalla de acceso
sonidos/alarma.wav          aviso sonoro de alarma crítica sin reconocer
```

Vistas: Pantalla de acceso · 0 Panel principal · 1 Detalle de invernadero · 2 Control manual (con diálogo de
confirmación) · 3 Centro de alarmas · 4 Detalle de alarma · 5 Históricos · 6 Programación /
Plantillas. En el PC, Históricos y Programación se ven a la vez, una al lado de la otra.

## Relación con las prácticas

| Práctica | Dónde se usa |
|---|---|
| S1 QML básico + lógica en C++ | `setContextProperty("supervisor", …)`, `main.cpp`; `Image` con recurso `.qrc` en `PantallaAcceso.qml` |
| S2 Layouts, State, Transition | Todas las vistas con `RowLayout` / `ColumnLayout` / `GridLayout`; estados y transiciones en `Programacion.qml` |
| S3 Q_PROPERTY / NOTIFY, Q_INVOKABLE, Connections | `Supervisor`, `Simulador`; `Connections` en `Main.qml` |
| S4 Teclado y handlers | `Shortcut` F1–F12, `TapHandler` en filas, tarjetas y barra de navegación, `HoverHandler` en la barra del PC |
| S5 QAbstractListModel + ListView | `AlarmaModel`, `InvernaderoModel` |
| S6 QSortFilterProxyModel | `AlarmaFiltro` (Todos / Inv 1–3 / Historial) |
| S7 StackView, Dialog, Drawer | Navegación, `DialogoConfirmacion`, panel F9 |
| S8 Formularios, validadores, StateGroup, Singleton | `Programacion.qml` (validadores, `StateGroup`), `PantallaAcceso.qml` (código con validador), `Estilo.qml` |

## Datos que se guardan

En la carpeta de datos de la aplicación (`QStandardPaths::AppDataLocation`):

- `historico.sqlite`: alarmas (cuándo saltan, quién las reconoce y cuándo se resuelven) y eventos (entradas y salidas, cambios de modo, órdenes manuales, plantillas aplicadas).
- `plantillas.json`: plantillas de cultivo y qué plantilla usa cada invernadero.

## Simulador

El enunciado indica que el profesor entrega una clase C++ con el simulador. Como no la
teníamos, `simulador.h/.cpp` es un **sustituto** con la misma idea (propiedades, señales y
métodos para provocar fallos). Para usar el oficial: añadir sus ficheros al `.pro`, crear el
objeto en `main.cpp` en lugar de `Simulador` y adaptar las llamadas de `supervisor.cpp`
(lecturas `temperatura()`, `humedadSuelo()`… y órdenes `ordenar…()`), que están
concentradas en `Supervisor::procesar()` y `Supervisor::enviarAlSimulador()`.

**Fecha simulada:** la simulación empieza siempre el 14/12/2026 a las 07:25. Al arrancar se calculan
24 h de golpe para tener histórico, así que la aplicación se abre el 15/12/2026 a las 07:25. Para usar
la fecha del ordenador, hay que cambiar la línea de `m_hora` en el constructor de `simulador.cpp` por
la alternativa que está comentada justo debajo.


## Anexo. Fuentes consultadas, herramientas IA y recursos.

### Fuentes Consultadas

La fuente principal del proyecto han sido las entrevistas que se han realizado al inicio del proyecto a estudiantes de Ingeniería Agrónoma (ETSIAMN-UPV) y a usuarios habituales que gestionan invernaderos. A partir de las entrevistas solicitadas se obtuvieron las necesidades base del proyecto: avisar de una helada para la prevención de daños a los cultivos, distinción entre diferentes zonas del invernadero (zona perímetro y zona céntrica), manejo de la configuración de los equipos (modo _Manual_ o modo _Automático_) y guardar las configuraciones por cultivo y fase. 

Asimismo, la información obtenida se completó a través de las siguientes fuentes también citadas en las memorias respectivas:

**Información de los cultivos e invernaderos**

- Heirloom: [Planificación de cultivos de invernadero para tu granja](https://heirloom.ag/es/blog/planificacion-de-cultivos-en-invernadero-para-tu-granja)
- [Manual básico para el manejo de invernaderos (PDF)](https://drco-mag.yolasite.com/resources/MANUALBASICOPARAELMANEJODEINVERNADEROS.pdf)
- ICL: [Guía completa del ciclo del tomate](https://icl-growingsolutions.com/latam/agriculture/knowledge-hub/guia-completo-sobre-o-ciclo-do-tomate/)
- Haifa Group: [Planta de tomate: guía de cultivo](https://www.haifa-group.com/es/gu%C3%ADa-del-cultivo-tomate)

**Aplicaciones comerciales analizadas**

- [Priva Connext](https://www.priva.com/es/horticultura/soluciones/climatizadores/priva-connext)
- [Ridder HortiMaX-Go!](https://ridder.com/es/hortimax-go)
- [Progrés Agrónic Web](https://www.progres.es/es/agronic-web)

**Información para el diseño y evaluación de las interfaces**

- Nielsen Norman Group: [10 heurísticas de usabilidad](https://www.nngroup.com/articles/ten-usability-heuristics/)
- Nielsen Norman Group: [Principio de proximidad (Gestalt)](https://www.nngroup.com/articles/gestalt-proximity/)
- MeasuringU: [Escala de usabilidad SUS](https://measuringu.com/10-things-sus/)

### Recursos gráficos

- **Iconos y dibujos de los cultivos:** dibujados en QML con Canvas (`IconoNav`, `IconoEstado`, `IconoCultivo`).
- **Imagen de fondo** (`imagenes/fondo_acceso.jpg`, 1920 × 1080): ilustración generada con Claude (Anthropic).

Ninguno usa recursos de terceros.

### Herramientas IA

El código se generó con ayuda de Claude (Anthropic) a partir del prototipo de Figma del grupo,
y el grupo lo revisó y probó. También se usó para la imagen de fondo de la pantalla de acceso, los
dibujos de los cultivos, la agrupación de alarmas en las tarjetas, los retoques de la interfaz (barra de
navegación, vista de detalle e icono de salir) y este README.
