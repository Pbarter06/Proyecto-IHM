#include "invernaderomodel.h"

InvernaderoModel::InvernaderoModel(QObject *parent) : QAbstractListModel(parent)
{
    m_datos.resize(3);
}

int InvernaderoModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_datos.size();
}

QVariant InvernaderoModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_datos.size())
        return {};
    const ResumenInvernadero &r = m_datos.at(index.row());
    switch (role) {
    case NumeroRole: return index.row() + 1;
    case NombreRole: return r.nombre;
    case CultivoRole: return r.cultivo;
    case TemperaturaRole: return r.temperatura;
    case HumedadRole: return r.humedad;
    case TempPerimetroRole: return r.tempPerimetro;
    case SueloRole: return r.suelo;
    case EstadoZonasRole: return r.estadoZonas;
    case ModoManualRole: return r.modoManual;
    case EstadoRole: return r.estado;
    case MensajeRole: return r.mensaje;
    case AlarmaPrincipalRole: return r.alarmaPrincipal;
    case AvisosRole: return r.avisos;
    }
    return {};
}

QHash<int, QByteArray> InvernaderoModel::roleNames() const
{
    return {
        {NumeroRole, "numero"},
        {NombreRole, "nombre"},
        {CultivoRole, "cultivo"},
        {TemperaturaRole, "temperatura"},
        {HumedadRole, "humedad"},
        {TempPerimetroRole, "tempPerimetro"},
        {SueloRole, "suelo"},
        {EstadoZonasRole, "estadoZonas"},
        {ModoManualRole, "modoManual"},
        {EstadoRole, "estado"},
        {MensajeRole, "mensaje"},
        {AlarmaPrincipalRole, "alarmaPrincipal"},
        {AvisosRole, "avisos"},
    };
}

void InvernaderoModel::actualizar(int fila, const ResumenInvernadero &r)
{
    if (fila < 0 || fila >= m_datos.size())
        return;
    m_datos[fila] = r;
    const QModelIndex i = index(fila);
    emit dataChanged(i, i);
}
