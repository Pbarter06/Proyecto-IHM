#include "alarmafiltro.h"
#include "alarmamodel.h"
#include <QDateTime>

AlarmaFiltro::AlarmaFiltro(QObject *parent) : QSortFilterProxyModel(parent)
{
    setDynamicSortFilter(true);
    sort(0);
    auto avisar = [this] { emit cantidadCambiada(); };
    connect(this, &QAbstractItemModel::rowsInserted, this, avisar);
    connect(this, &QAbstractItemModel::rowsRemoved, this, avisar);
    connect(this, &QAbstractItemModel::modelReset, this, avisar);
    connect(this, &QAbstractItemModel::layoutChanged, this, avisar);
}

void AlarmaFiltro::setInvernadero(int inv)
{
    if (inv == m_invernadero)
        return;
    m_invernadero = inv;
    invalidateFilter();
    emit filtroCambiado();
    emit cantidadCambiada();
}

void AlarmaFiltro::setHistorico(bool h)
{
    if (h == m_historico)
        return;
    m_historico = h;
    invalidate();
    emit filtroCambiado();
    emit cantidadCambiada();
}

bool AlarmaFiltro::filterAcceptsRow(int fila, const QModelIndex &padre) const
{
    const QModelIndex i = sourceModel()->index(fila, 0, padre);
    const int estado = i.data(AlarmaModel::EstadoRole).toInt();
    const int inv = i.data(AlarmaModel::InvernaderoRole).toInt();
    if (!m_historico && estado == AlarmaModel::Resuelta)
        return false;

    return m_invernadero == 0 || inv == 0 || inv == m_invernadero;
}


// Ordenarlas
bool AlarmaFiltro::lessThan(const QModelIndex &izq, const QModelIndex &der) const
{
    const QDateTime hi = izq.data(AlarmaModel::HoraRole).toDateTime();
    const QDateTime hd = der.data(AlarmaModel::HoraRole).toDateTime();
    if (!m_historico) {
        const int gi = izq.data(AlarmaModel::GravedadRole).toInt();
        const int gd = der.data(AlarmaModel::GravedadRole).toInt();
        if (gi != gd)
            return gi > gd;
    } else {
        const bool ai = izq.data(AlarmaModel::ActivaRole).toBool();
        const bool ad = der.data(AlarmaModel::ActivaRole).toBool();
        if (ai != ad)
            return ai;
    }
    return hi > hd;
}
