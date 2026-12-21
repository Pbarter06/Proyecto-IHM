#ifndef ALARMAMODEL_H
#define ALARMAMODEL_H

// Modelo de alarmas: Guarda el histórico de alarmas y eventos en SQLite. El histórico se conserva al reiniciar la aplicación.

#include <QAbstractListModel>
#include <QDateTime>
#include <QSqlDatabase>
#include <QVariantList>
#include <QVector>

struct Alarma {
    int id = 0;
    QString clave;            // tipo + lugar
    int invernadero = 0;      // 0 - toda la instalación
    int tipo = 0;
    int gravedad = 1;         // 1 - aviso, 2 - crítica
    QString titulo;
    QString ubicacion;
    QString equipo;           // variable o equipo afectado
    QString valor;
    QString descripcion;
    QDateTime hora;
    int estado = 0;
    QString reconocidaPor;
    QDateTime horaReconocida;
    QDateTime horaResolucion;
};

class AlarmaModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int activasSinReconocer READ activasSinReconocer NOTIFY resumenCambiado)
    Q_PROPERTY(int activas READ activas NOTIFY resumenCambiado)
    Q_PROPERTY(bool criticaSinReconocer READ criticaSinReconocer NOTIFY resumenCambiado)

public:
    enum Tipo { Helada = 0, FalloBomba, CorteAgua, SensorSinDatos };
    Q_ENUM(Tipo)
    enum Estado { SinReconocer = 0, Reconocida, Resuelta };
    Q_ENUM(Estado)

    enum Roles {
        IdRole = Qt::UserRole + 1,
        InvernaderoRole,
        TipoRole,
        GravedadRole,
        TituloRole,
        UbicacionRole,
        EquipoRole,
        ValorRole,
        DescripcionRole,
        HoraRole,
        HoraTextoRole,
        EstadoRole,
        EstadoTextoRole,
        ActivaRole
    };

    explicit AlarmaModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Base de datos
    bool abrirBaseDatos(const QString &ruta);
    void registrarEvento(const QDateTime &hora, int invernadero, const QString &texto);

    // Ciclo de vida: generación, reconocimiento, resolución
    int crear(Alarma a); 
    void escalarACritica(int id, const QString &titulo, const QString &valor,
                         const QString &descripcion);
    void actualizarValor(int id, const QString &valor);
    bool reconocer(int id, const QString &quien, const QDateTime &hora);
    void resolver(int id, const QDateTime &hora);

    const Alarma *buscar(int id) const;
    QVariantMap comoMapa(int id) const;
    QVector<Alarma> activasDe(int invernadero) const;   
    QVector<Alarma> todas() const { return m_alarmas; }

    void setHoy(const QDate &hoy) { m_hoy = hoy; }

    int activasSinReconocer() const;
    int activas() const;
    bool criticaSinReconocer() const;

    static QString estadoTexto(int estado);
    static QVariantList pasos(int tipo); 

signals:
    void resumenCambiado();
    void alarmaCambiada(int id);

private:
    int fila(int id) const;
    void notificar(int id);
    void guardar(const Alarma &a, bool nueva);
    void cargarHistorico();

    QVector<Alarma> m_alarmas;
    int m_siguienteId = 1;
    QDate m_hoy;
    QSqlDatabase m_bd;
};

#endif // ALARMAMODEL_H
