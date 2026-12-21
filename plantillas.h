#ifndef PLANTILLAS_H
#define PLANTILLAS_H

// Plantillas de riego y clima por cultivo y fase 
// Se guardan en un fichero JSON para que sean reutilizables.

#include <QObject>
#include <QVariantList>
#include <QVariantMap>

class GestorPlantillas : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList plantillas READ plantillas NOTIFY plantillasCambiadas)
    Q_PROPERTY(QVariantList asignaciones READ asignaciones NOTIFY plantillasCambiadas)
    Q_PROPERTY(QStringList cultivos READ cultivos CONSTANT)
    Q_PROPERTY(QStringList fases READ fases CONSTANT)

public:
    explicit GestorPlantillas(const QString &ruta, QObject *parent = nullptr);

    QVariantList plantillas() const { return m_plantillas; }
    QVariantList asignaciones() const;          // índice de plantilla por invernadero
    QStringList cultivos() const { return {"Tomate", "Pimiento"}; }
    QStringList fases() const { return {"Trasplante", "Crecimiento", "Floración", "Engorde y cosecha"}; }

    // Plantilla en uso en el invernadero (1..3)
    Q_INVOKABLE QVariantMap plantillaDe(int invernadero) const;
    Q_INVOKABLE int indiceDe(int invernadero) const;

    // Devuelve {ok: bool, campo: "calefNoche", mensaje: "..."}
    Q_INVOKABLE QVariantMap validar(const QVariantMap &p) const;

    // Guarda los cambios en la plantilla indicada y la aplica al invernadero
    Q_INVOKABLE QVariantMap guardarYAplicar(int invernadero, int indice, const QVariantMap &p);

    // Guarda una copia con otro nombre
    Q_INVOKABLE int guardarComo(const QString &nombre, const QVariantMap &p);

signals:
    void plantillasCambiadas();
    void plantillaAplicada(int invernadero, const QString &nombre);

private:
    void cargar();
    void guardarFichero() const;
    void crearPorDefecto();

    QString m_ruta;
    QVariantList m_plantillas;
    int m_asignacion[3] = {0, 1, 2};
};

#endif // PLANTILLAS_H
