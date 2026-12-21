#ifndef SUPERVISOR_H
#define SUPERVISOR_H

// Lógica de la aplicación (capa entre el simulador y la interfaz QML).

#include <QObject>
#include <QDateTime>
#include <QHash>
#include <QSoundEffect>
#include <QVariantMap>
#include <QVector>
#include <array>

#include "alarmafiltro.h"
#include "alarmamodel.h"
#include "invernaderomodel.h"
#include "plantillas.h"

class Simulador;

class Supervisor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(InvernaderoModel *invernaderos READ invernaderos CONSTANT)
    Q_PROPERTY(AlarmaModel *alarmas READ alarmas CONSTANT)
    Q_PROPERTY(AlarmaFiltro *alarmasCentro READ alarmasCentro CONSTANT)
    Q_PROPERTY(AlarmaFiltro *alarmasActivas READ alarmasActivas CONSTANT)
    Q_PROPERTY(GestorPlantillas *plantillas READ plantillas CONSTANT)
    Q_PROPERTY(QString horaTexto READ horaTexto NOTIFY actualizado)
    Q_PROPERTY(QString exteriorTexto READ exteriorTexto NOTIFY actualizado)
    Q_PROPERTY(int revision READ revision NOTIFY actualizado)
    // Sesión 
    Q_PROPERTY(QString usuario READ usuario NOTIFY sesionCambiada)
    Q_PROPERTY(bool perfilTecnico READ perfilTecnico NOTIFY sesionCambiada)
    Q_PROPERTY(bool silenciado READ silenciado NOTIFY sonidoCambiado)

public:
    enum Actuador { Ventanas = 0, Calefaccion, Pantallas, Bomba, NumActuadores };
    Q_ENUM(Actuador)

    Supervisor(Simulador *sim, bool esPC, const QString &carpetaDatos,
               QObject *parent = nullptr);

    InvernaderoModel *invernaderos() { return &m_invernaderos; }
    AlarmaModel *alarmas() { return &m_alarmas; }
    AlarmaFiltro *alarmasCentro() { return &m_filtroCentro; }
    AlarmaFiltro *alarmasActivas() { return &m_filtroActivas; }
    GestorPlantillas *plantillas() { return &m_plantillas; }
    QString horaTexto() const;
    QString exteriorTexto() const;
    int revision() const { return m_revision; }
    QString usuario() const { return m_usuario; }
    bool perfilTecnico() const { return m_perfilTecnico; }
    bool silenciado() const { return !m_sonido.isPlaying(); }

    // Datos para las vistas (invernadero de 1 a 3) -----------------------
    Q_INVOKABLE QVariantMap datos(int inv) const;
    Q_INVOKABLE QVariantMap actuador(int inv, int act) const;
    Q_INVOKABLE QVariantMap alarma(int id) const;
    // Serie para la gráfica: últimos "minutos" del invernadero
    Q_INVOKABLE QVariantMap serie(int inv, int minutos) const;

    //Acciones del usuario -----------------------------------------------------
    Q_INVOKABLE void setModoManual(int inv, int act, bool manual);
    // Devuelve "" si la orden se envía, o el motivo por el que no se envía
    Q_INVOKABLE QString enviarOrden(int inv, int act, int valor);
    // ¿La orden necesita confirmación? {critica, titulo, texto, aceptar}
    Q_INVOKABLE QVariantMap confirmacion(int inv, int act, int valor) const;
    Q_INVOKABLE bool reconocer(int id);

    // Identificación--------------------------------------------------------------
    Q_INVOKABLE QString entrar(bool tecnico, const QString &codigo = QString());
    Q_INVOKABLE void salir();

    void procesar();

signals:
    void actualizado();
    void sonidoCambiado();
    void alarmaNueva(int id, int gravedad);
    void sesionCambiada();

private:
    struct Muestra {
        qint64 minuto;
        float tCentro, tPerimetro, tExterior, hCentro, hPerimetro, radiacion;
        std::array<float, 4> suelo;
    };
    struct Estado {
        std::array<bool, NumActuadores> manual {};
        std::array<int, NumActuadores> orden {};
        std::array<bool, 4> regando {};
        int minutosBombaSinArrancar = 0;
    };

    void controlAutomatico(int i);
    void detectarAlarmas();
    void detectar(const QString &clave, bool activa, bool critica, const Alarma &plantilla,
                  const QString &tituloCritica = QString(),
                  const QString &descripcionCritica = QString());
    void guardarMuestra();
    void actualizarResumenes();
    static QString textoCorto(const Alarma &a);
    static QVariantList avisosTarjeta(const QVector<Alarma> &activas, int maximo);
    void actualizarSonido();
    void enviarAlSimulador(int i, int act);
    bool esDeDia() const;
    double consigna(int inv, const char *campo) const;   // día / noche
    static QString nombreActuador(int act);
    static QString fmt(double v, int decimales = 1);

    Simulador *m_sim;
    bool m_esPC;
    bool m_perfilTecnico = false;
    QString m_usuario;
    InvernaderoModel m_invernaderos;
    AlarmaModel m_alarmas;
    AlarmaFiltro m_filtroCentro;
    AlarmaFiltro m_filtroActivas;
    GestorPlantillas m_plantillas;
    std::array<Estado, 3> m_estado;
    std::array<QVector<Muestra>, 3> m_historial;
    QHash<QString, int> m_activas;
    QSoundEffect m_sonido;
    int m_revision = 0;
};

#endif // SUPERVISOR_H
