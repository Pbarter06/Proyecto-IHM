#ifndef INVERNADEROMODEL_H
#define INVERNADEROMODEL_H

// Resumen de los 3 invernaderos para el Panel principal

#include <QAbstractListModel>
#include <QVariantList>
#include <QVector>

struct ResumenInvernadero {
    QString nombre;
    QString cultivo; 
    double temperatura = 0;    
    double humedad = 0;        
    double tempPerimetro = 0;
    QVariantList suelo;          
    QVariantList estadoZonas;     
    bool modoManual = false; 
    int estado = 0;  // 0 normal, 1 aviso, 2 crítica
    QString mensaje; 
    int alarmaPrincipal = -1; 
    QVariantList avisos;  
};

class InvernaderoModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        NumeroRole = Qt::UserRole + 1,
        NombreRole,
        CultivoRole,
        TemperaturaRole,
        HumedadRole,
        TempPerimetroRole,
        SueloRole,
        EstadoZonasRole,
        ModoManualRole,
        EstadoRole,
        MensajeRole,
        AlarmaPrincipalRole,
        AvisosRole
    };

    explicit InvernaderoModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void actualizar(int fila, const ResumenInvernadero &r);

private:
    QVector<ResumenInvernadero> m_datos;
};

#endif // INVERNADEROMODEL_H
