#include "simulador.h"
#include <QtMath>
#include <limits>

// Simulador de los 3 invernaderos ----------------------------------------

Simulador::Simulador(QObject *parent) : QObject(parent)
{
    m_hora = QDateTime(QDate(2026, 12, 14), QTime(7, 25)); //Fecha simulada
    // m_hora = QDateTime(QDate::currentDate().addDays(-1), QTime(7, 25)); //Fecha actual

    const double perdidas[NumInvernaderos] = {0.0, 0.8, 0.4};
    const double suelos[NumInvernaderos][NumSectores] = {
        {34, 32, 30, 33}, {34, 29, 31, 30}, {27, 26, 28, 27}};
    for (int i = 0; i < NumInvernaderos; ++i) {
        Invernadero &v = m_inv[i];
        v.temp = {10.0 - perdidas[i], 9.0 - perdidas[i]};
        v.hum = {78, 82};
        for (int s = 0; s < NumSectores; ++s)
            v.suelo[s] = suelos[i][s];
        v.perdidaCalor = perdidas[i];
    }
    connect(&m_timer, &QTimer::timeout, this, &Simulador::paso);
}

void Simulador::iniciar(int msPorMinuto)
{
    m_timer.start(msPorMinuto);
}

void Simulador::avanzar(int minutos)
{
    for (int k = 0; k < minutos; ++k)
        paso();
}

//Lecturas ------------------------------------------------------------------------
double Simulador::temperatura(int inv, int zona) const
{
    if (!valido(inv) || zona < 0 || zona >= NumZonas)
        return std::numeric_limits<double>::quiet_NaN();
    return m_inv[inv].temp[zona];
}

double Simulador::humedad(int inv, int zona) const
{
    if (!valido(inv) || zona < 0 || zona >= NumZonas)
        return std::numeric_limits<double>::quiet_NaN();
    return m_inv[inv].hum[zona];
}

double Simulador::humedadSuelo(int inv, int sector) const
{
    if (!valido(inv) || sector < 0 || sector >= NumSectores || m_inv[inv].sensorRoto[sector])
        return std::numeric_limits<double>::quiet_NaN();
    return m_inv[inv].suelo[sector];
}

int Simulador::aperturaVentanas(int inv) const
{
    return valido(inv) ? qRound(m_inv[inv].ventanas) : 0;
}

bool Simulador::calefaccionEncendida(int inv) const
{
    return valido(inv) && m_inv[inv].calefaccion;
}

bool Simulador::pantallasDesplegadas(int inv) const
{
    return valido(inv) && m_inv[inv].pantallas;
}

bool Simulador::bombaEnMarcha(int inv) const
{
    return valido(inv) && m_inv[inv].bombaOrden && !m_inv[inv].bombaAveriada;
}

bool Simulador::valvulaAbierta(int inv, int sector) const
{
    return valido(inv) && sector >= 0 && sector < NumSectores && m_inv[inv].valvula[sector];
}

// Órdenes --------------------------------------------------------------
void Simulador::ordenarVentanas(int inv, int porcentaje)
{
    if (valido(inv))
        m_inv[inv].ventanasOrden = qBound(0, porcentaje, 100);
}

void Simulador::ordenarCalefaccion(int inv, bool encender)
{
    if (valido(inv))
        m_inv[inv].calefaccion = encender;
}

void Simulador::ordenarPantallas(int inv, bool desplegar)
{
    if (valido(inv))
        m_inv[inv].pantallas = desplegar;
}

void Simulador::ordenarBomba(int inv, bool marcha)
{
    if (valido(inv))
        m_inv[inv].bombaOrden = marcha;
}

void Simulador::ordenarValvula(int inv, int sector, bool abrir)
{
    if (valido(inv) && sector >= 0 && sector < NumSectores)
        m_inv[inv].valvula[sector] = abrir;
}

// Fallos -----------------------------------------------------------------
void Simulador::provocarHelada(bool activa)
{
    m_helada = activa;
    emit fallosCambiados();
}

void Simulador::provocarAveriaBomba(int inv, bool activa)
{
    if (!valido(inv))
        return;
    m_inv[inv].bombaAveriada = activa;
    emit fallosCambiados();
}

void Simulador::provocarSensorSinDatos(int inv, int sector, bool activa)
{
    if (!valido(inv) || sector < 0 || sector >= NumSectores)
        return;
    m_inv[inv].sensorRoto[sector] = activa;
    emit fallosCambiados();
}

void Simulador::provocarCorteAgua(bool activa)
{
    m_corteAgua = activa;
    emit fallosCambiados();
}

bool Simulador::averiaBombaActiva(int inv) const
{
    return valido(inv) && m_inv[inv].bombaAveriada;
}

bool Simulador::sensorSinDatosActivo(int inv, int sector) const
{
    return valido(inv) && sector >= 0 && sector < NumSectores && m_inv[inv].sensorRoto[sector];
}

void Simulador::restablecer()
{
    m_helada = false;
    m_corteAgua = false;
    for (Invernadero &v : m_inv) {
        v.bombaAveriada = false;
        v.sensorRoto.fill(false);
    }
    emit fallosCambiados();
}

// Un minuto
void Simulador::paso()
{
    m_hora = m_hora.addSecs(60);
    const double h = m_hora.time().hour() + m_hora.time().minute() / 60.0;
    const double minutoDia = m_hora.time().hour() * 60 + m_hora.time().minute();

    // Clima exterior de un día
    m_heladaOffset = m_helada ? qMax(-12.0, m_heladaOffset - 0.4)
                              : qMin(0.0, m_heladaOffset + 0.3);
    m_tExt = 6.5 + 5.5 * qCos(2 * M_PI * (h - 14.0) / 24.0) + m_heladaOffset
             + 0.2 * qSin(minutoDia * 0.13);
    m_rad = (h > 8.0 && h < 17.0) ? 650.0 * qSin(M_PI * (h - 8.0) / 9.0) : 0.0;
    m_hExt = qBound(40.0, 96.0 - (m_tExt - 2.0) * 2.0, 99.0);

    for (int i = 0; i < NumInvernaderos; ++i) {
        Invernadero &v = m_inv[i];

        // Las ventanas se mueven hacia la apertura pedida.
        const double dv = v.ventanasOrden - v.ventanas;
        v.ventanas += qBound(-5.0, dv, 5.0);

        const bool noche = m_rad < 50.0;
        const double objetivoCentro = m_tExt + 3.0 + m_rad * 0.014 - v.ventanas * 0.07
                                      + ((v.pantallas && noche) ? 1.5 : 0.0)
                                      + (v.calefaccion ? 6.0 : 0.0) - v.perdidaCalor;
        const double objetivo[NumZonas] = {
            objetivoCentro, objetivoCentro - 1.2 - (m_helada ? 4.0 : 0.0)};
        for (int z = 0; z < NumZonas; ++z) {
            v.temp[z] += (objetivo[z] - v.temp[z]) * 0.07 + 0.03 * qSin(minutoDia * 0.21 + i + z);
            v.hum[z] = qBound(40.0, 97.0 - (v.temp[z] - 8.0) * 2.0 - v.ventanas * 0.08, 98.0);
        }

        const bool hayAgua = bombaEnMarcha(i) && !m_corteAgua;
        for (int s = 0; s < NumSectores; ++s) {
            v.suelo[s] -= 0.004 + m_rad * 0.00002;
            if (v.valvula[s] && hayAgua)
                v.suelo[s] += 0.6;
            v.suelo[s] = qBound(5.0, v.suelo[s], 60.0);
        }
    }
    emit actualizado();
}
