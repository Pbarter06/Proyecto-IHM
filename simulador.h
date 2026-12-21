#ifndef SIMULADOR_H
#define SIMULADOR_H

// Simulador de los 3 invernaderos ----------------------------------------

#include <QObject>
#include <QDateTime>
#include <QTimer>
#include <array>

class Simulador : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QDateTime hora READ hora NOTIFY actualizado)
    Q_PROPERTY(double temperaturaExterior READ temperaturaExterior NOTIFY actualizado)
    Q_PROPERTY(double humedadExterior READ humedadExterior NOTIFY actualizado)
    Q_PROPERTY(double radiacion READ radiacion NOTIFY actualizado)
    Q_PROPERTY(double presionAgua READ presionAgua NOTIFY actualizado)

    // Estado de los fallos provocados (solo para el panel de demostración)
    Q_PROPERTY(bool heladaActiva READ heladaActiva NOTIFY fallosCambiados)
    Q_PROPERTY(bool corteAguaActivo READ corteAguaActivo NOTIFY fallosCambiados)

public:
    static constexpr int NumInvernaderos = 3;
    static constexpr int NumZonas = 2;      // 0 centro, 1 perímetro
    static constexpr int NumSectores = 4;   // sectores de riego 1-4

    explicit Simulador(QObject *parent = nullptr);

    void iniciar(int msPorMinuto = 1000);

    QDateTime hora() const { return m_hora; }
    double temperaturaExterior() const { return m_tExt; }
    double humedadExterior() const { return m_hExt; }
    double radiacion() const { return m_rad; }
    double presionAgua() const { return m_corteAgua ? 0.0 : 3.0; }
    bool heladaActiva() const { return m_helada; }
    bool corteAguaActivo() const { return m_corteAgua; }

    // Lecturas (NaN = sensor sin datos) -----------
    Q_INVOKABLE double temperatura(int inv, int zona) const;
    Q_INVOKABLE double humedad(int inv, int zona) const;
    Q_INVOKABLE double humedadSuelo(int inv, int sector) const;
    Q_INVOKABLE int aperturaVentanas(int inv) const;   // % real
    Q_INVOKABLE bool calefaccionEncendida(int inv) const;
    Q_INVOKABLE bool pantallasDesplegadas(int inv) const;
    Q_INVOKABLE bool bombaEnMarcha(int inv) const; // estado real
    Q_INVOKABLE bool valvulaAbierta(int inv, int sector) const;

    // Órdenes a los actuadores ------------------------------
    Q_INVOKABLE void ordenarVentanas(int inv, int porcentaje);
    Q_INVOKABLE void ordenarCalefaccion(int inv, bool encender);
    Q_INVOKABLE void ordenarPantallas(int inv, bool desplegar);
    Q_INVOKABLE void ordenarBomba(int inv, bool marcha);
    Q_INVOKABLE void ordenarValvula(int inv, int sector, bool abrir);

    // Fallos que se pueden provocar -------------------------
    Q_INVOKABLE void provocarHelada(bool activa);
    Q_INVOKABLE void provocarAveriaBomba(int inv, bool activa);
    Q_INVOKABLE void provocarSensorSinDatos(int inv, int sector, bool activa);
    Q_INVOKABLE void provocarCorteAgua(bool activa);
    Q_INVOKABLE bool averiaBombaActiva(int inv) const;
    Q_INVOKABLE bool sensorSinDatosActivo(int inv, int sector) const;
    Q_INVOKABLE void restablecer();

    // Avanzar 24h para tener un histórico más rápido
    void avanzar(int minutos);

signals:
    void actualizado();
    void fallosCambiados();

private:
    void paso();
    bool valido(int inv) const { return inv >= 0 && inv < NumInvernaderos; }

    struct Invernadero {
        std::array<double, NumZonas> temp {};
        std::array<double, NumZonas> hum {};
        std::array<double, NumSectores> suelo {};
        std::array<bool, NumSectores> valvula {};
        std::array<bool, NumSectores> sensorRoto {};
        double ventanas = 0;  // real
        int ventanasOrden = 0; // pedido
        bool calefaccion = false;
        bool pantallas = false;
        bool bombaOrden = false;
        bool bombaAveriada = false;
        double perdidaCalor = 0;
    };

    std::array<Invernadero, NumInvernaderos> m_inv;
    QDateTime m_hora;
    double m_tExt = 2.0;
    double m_hExt = 90.0;
    double m_rad = 0.0;
    double m_heladaOffset = 0.0;
    bool m_helada = false;
    bool m_corteAgua = false;
    QTimer m_timer;
};

#endif // SIMULADOR_H
