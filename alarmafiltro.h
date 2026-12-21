#ifndef ALARMAFILTRO_H
#define ALARMAFILTRO_H

// Filtro y orden de la lista de alarmas. En el histórico, por hora.

#include <QSortFilterProxyModel>

class AlarmaFiltro : public QSortFilterProxyModel
{
    Q_OBJECT
    Q_PROPERTY(int invernadero READ invernadero WRITE setInvernadero NOTIFY filtroCambiado)
    Q_PROPERTY(bool historico READ historico WRITE setHistorico NOTIFY filtroCambiado)
    Q_PROPERTY(int cantidad READ cantidad NOTIFY cantidadCambiada)

public:
    explicit AlarmaFiltro(QObject *parent = nullptr);

    int invernadero() const { return m_invernadero; }
    void setInvernadero(int inv);  // 0 = todos
    bool historico() const { return m_historico; }
    void setHistorico(bool h);  // true = también las resueltas
    int cantidad() const { return rowCount(); }

signals:
    void filtroCambiado();
    void cantidadCambiada();

protected:
    bool filterAcceptsRow(int fila, const QModelIndex &padre) const override;
    bool lessThan(const QModelIndex &izq, const QModelIndex &der) const override;

private:
    int m_invernadero = 0;
    bool m_historico = false;
};

#endif // ALARMAFILTRO_H
