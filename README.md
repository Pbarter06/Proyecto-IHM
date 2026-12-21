# Supervisión de invernaderos · IHM (Tema A)

Aplicación de supervisión de 3 invernaderos automatizados (tomate y pimiento), hecha con
**Qt 6 · Qt Quick (QML) + lógica en C++**, siguiendo el «Prototipo Final» de Figma.

Tiene dos versiones de la misma interfaz:

| Versión | Pantalla | Navegación |
|---|---|---|
| Panel táctil de la caseta | 1024 × 600 | Barra fija abajo: Panel · Alarmas · Históricos · Plantillas |
| Ordenador de la oficina | 1920 × 1080 | Barra arriba: Panel · Históricos y programación · Alarmas |

## Requisitos

- Qt 6.4 o posterior con los módulos **Qt Quick, Qt Quick Controls 2, Qt SQL (driver SQLite) y Qt Multimedia**.
- Compilador C++17 (MinGW o MSVC en Windows, GCC/Clang en Linux y macOS).

## Compilar y ejecutar

**Con Qt Creator (como en las prácticas):** abrir `InvernaderoIHM.pro`, elegir el kit de Qt 6 y pulsar *Ejecutar*.

**Desde terminal:**

```bash
mkdir build && cd build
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

Al abrir la aplicación (y tras pulsar «Salir») se elige el perfil:

| Perfil | Cómo entra | Qué puede hacer |
|---|---|---|
| Operario | Un toque, sin código | Supervisar, reconocer alarmas y control manual. Plantillas solo en consulta. |
| Técnico agrónomo | Código de 4 cifras: **1234** | Todo lo anterior y además editar, guardar y aplicar plantillas (en el panel y en el PC). |

Es una identificación sencilla para separar los dos perfiles de la Entrega 1 y la restricción de la
Entrega 3 (Contenedor 6), no un sistema de seguridad. El código está en `supervisor.cpp`
(`CodigoTecnico`). Si hay alarmas activas, la pantalla de acceso lo avisa. Cada entrada y salida
queda registrada como evento, y al reconocer una alarma se guarda el perfil y el lugar
(p. ej. «Operario (caseta)»).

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
qml.qrc                     recursos (QML, sonido)
main.cpp                    arranque, opciones y exposición de objetos a QML
simulador.h/.cpp            simulador SUSTITUTO (ver más abajo)
supervisor.h/.cpp           lógica: control automático, alarmas, órdenes, históricos
alarmamodel.h/.cpp          QAbstractListModel de alarmas + registro SQLite
alarmafiltro.h/.cpp         QSortFilterProxyModel (filtro por invernadero / histórico)
invernaderomodel.h/.cpp     QAbstractListModel con el resumen de cada invernadero
plantillas.h/.cpp           plantillas de cultivo (JSON) y su validación
qml/Main.qml                ventana, navegación (StackView) y atajos de demo
qml/componentes/            Estilo (Singleton) y componentes reutilizables
qml/vistas/                 pantalla de acceso y las vistas 0–6 del diseño conceptual
sonidos/alarma.wav          aviso sonoro de alarma crítica sin reconocer
```

Vistas: Pantalla de acceso · 0 Panel principal · 1 Detalle de invernadero · 2 Control manual (con diálogo de
confirmación) · 3 Centro de alarmas · 4 Detalle de alarma · 5 Históricos · 6 Programación /
Plantillas. En el PC, Históricos y Programación se ven a la vez, una al lado de la otra.

## Relación con las prácticas

| Práctica | Dónde se usa |
|---|---|
| S1 QML básico + lógica en C++ | `setContextProperty("supervisor", …)`, `main.cpp` |
| S2 Layouts, State, Transition | Todas las vistas con `RowLayout` / `ColumnLayout` / `GridLayout`; estados y transiciones en `Programacion.qml` |
| S3 Q_PROPERTY / NOTIFY, Q_INVOKABLE, Connections | `Supervisor`, `Simulador`; `Connections` en `Main.qml` |
| S4 Teclado y handlers | `Shortcut` F1–F12, `TapHandler` en filas y tarjetas |
| S5 QAbstractListModel + ListView | `AlarmaModel`, `InvernaderoModel` |
| S6 QSortFilterProxyModel | `AlarmaFiltro` (Todos / Inv 1–3 / Histórico) |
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

## Uso de IA

El código se generó con ayuda de Claude (Anthropic) a partir del prototipo de Figma del grupo,
y el grupo lo revisó y probó. Los iconos se dibujan en QML (Canvas) y no usan recursos de terceros.
