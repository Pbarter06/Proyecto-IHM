#include <QCommandLineParser>
#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QScreen>
#include <QStandardPaths>

#include "alarmamodel.h"
#include "simulador.h"
#include "supervisor.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("UPV-IHM");
    app.setApplicationName("InvernaderoIHM");

    QQuickStyle::setStyle("Basic");

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption optPC("pc", "Versión del ordenador de la oficina (1920 × 1080).");
    QCommandLineOption optPanel("panel", "Versión del panel táctil de la caseta (1024 × 600).");
    QCommandLineOption optVel("velocidad", "Milisegundos reales por minuto simulado.", "ms", "1000");
    QCommandLineOption optDemo("demo", "Arranca con el escenario de ejemplo: helada, sensor del sector 4 de Inv 2 sin datos y bomba de Inv 3 averiada.");
    parser.addOptions({optPC, optPanel, optVel, optDemo});
    parser.process(app);

    //Selector de dispositivo
    bool esPC = false;
    if (parser.isSet(optPC))
        esPC = true;
    else if (!parser.isSet(optPanel) && app.primaryScreen())
        esPC = app.primaryScreen()->availableSize().width() >= 1600;

    // Carpeta de datos: histórico y plantillas JSON
    const QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);


    // SIMULACION -----------------------------------------------------
    Simulador simulador;
    Supervisor supervisor(&simulador, esPC, carpeta);
    simulador.avanzar(24 * 60);   // 24 h de histórico
    if (parser.isSet(optDemo)) {
        simulador.provocarHelada(true);
        simulador.provocarSensorSinDatos(1, 3, true);   // Inv 2, sector 4
        simulador.provocarAveriaBomba(2, true);         // Inv 3
    }
    simulador.iniciar(qMax(50, parser.value(optVel).toInt()));

    // Tipos para usar los enum desde QML (Supervisor.Bomba, AlarmaModel.Helada…)
    qmlRegisterUncreatableType<Supervisor>("Invernadero", 1, 0, "Supervisor",
                                           "Se usa el objeto 'supervisor' de main.cpp");
    qmlRegisterUncreatableType<AlarmaModel>("Invernadero", 1, 0, "AlarmaModel",
                                            "Se usa supervisor.alarmas");

    QQmlApplicationEngine engine;
    engine.addImportPath("qrc:/");
    engine.rootContext()->setContextProperty("supervisor", &supervisor);
    engine.rootContext()->setContextProperty("simulador", &simulador);
    engine.rootContext()->setContextProperty("esPC", esPC);

    const QUrl url(QStringLiteral("qrc:/qml/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    engine.load(url);
    return app.exec();
}
