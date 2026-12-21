#include "plantillas.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTime>

GestorPlantillas::GestorPlantillas(const QString &ruta, QObject *parent)
    : QObject(parent), m_ruta(ruta)
{
    cargar();
}

static QVariantMap riegoSector(const QString &inicio, int duracion, int veces, int minimo)
{
    return {{"inicio", inicio}, {"duracion", duracion}, {"veces", veces}, {"minimo", minimo}};
}

static QVariantMap plantilla(const QString &nombre, const QString &cultivo, const QString &fase,
                             double ventDia, double ventNoche, double calDia, double calNoche,
                             int ventMaxDia, int ventMaxNoche, int sombreo,
                             const QStringList &inicios, int duracion, int veces)
{
    QVariantList riego;
    for (const QString &h : inicios)
        riego.append(riegoSector(h, duracion, veces, 25));
    return {{"nombre", nombre}, {"cultivo", cultivo}, {"fase", fase},
            {"ventilarDia", ventDia}, {"ventilarNoche", ventNoche},
            {"calefDia", calDia}, {"calefNoche", calNoche},
            {"ventanasMaxDia", ventMaxDia}, {"ventanasMaxNoche", ventMaxNoche},
            {"sombreo", sombreo}, {"heladaAviso", 4.5}, {"heladaCritica", 2.3},
            {"riego", riego}};
}

void GestorPlantillas::crearPorDefecto()
{
    m_plantillas = {
        plantilla("Tomate · floración", "Tomate", "Floración", 24, 16, 14, 12, 80, 20, 650,
                  {"08:00", "08:15", "08:30", "08:45"}, 8, 3),
        plantilla("Pimiento · crecimiento", "Pimiento", "Crecimiento", 23, 16, 14, 12, 80, 20, 650,
                  {"08:30", "08:45", "09:00", "09:15"}, 10, 2),
        plantilla("Tomate · engorde", "Tomate", "Engorde y cosecha", 22, 15, 13, 12, 85, 20, 700,
                  {"07:30", "07:45", "08:00", "08:15"}, 6, 4),
    };
}

void GestorPlantillas::cargar()
{
    QFile f(m_ruta);
    if (!f.open(QIODevice::ReadOnly)) {
        crearPorDefecto();
        guardarFichero();
        return;
    }
    const QJsonObject raiz = QJsonDocument::fromJson(f.readAll()).object();
    m_plantillas = raiz.value("plantillas").toArray().toVariantList();
    const QJsonArray asig = raiz.value("asignaciones").toArray();
    for (int i = 0; i < 3 && i < asig.size(); ++i)
        m_asignacion[i] = asig.at(i).toInt();
    if (m_plantillas.isEmpty())
        crearPorDefecto();
}

void GestorPlantillas::guardarFichero() const
{
    QFile f(m_ruta);
    if (!f.open(QIODevice::WriteOnly))
        return;
    QJsonObject raiz;
    raiz["plantillas"] = QJsonArray::fromVariantList(m_plantillas);
    raiz["asignaciones"] = QJsonArray{m_asignacion[0], m_asignacion[1], m_asignacion[2]};
    f.write(QJsonDocument(raiz).toJson());
}

QVariantList GestorPlantillas::asignaciones() const
{
    return {m_asignacion[0], m_asignacion[1], m_asignacion[2]};
}

int GestorPlantillas::indiceDe(int invernadero) const
{
    if (invernadero < 1 || invernadero > 3)
        return -1;
    return qBound(0, m_asignacion[invernadero - 1], int(m_plantillas.size()) - 1);
}

QVariantMap GestorPlantillas::plantillaDe(int invernadero) const
{
    const int i = indiceDe(invernadero);
    return i < 0 ? QVariantMap() : m_plantillas.at(i).toMap();
}

// Validación -----------------------------
static QVariantMap error(const QString &campo, const QString &mensaje)
{
    return {{"ok", false}, {"campo", campo}, {"mensaje", mensaje}};
}

static QString num(double v)
{
    return QString::number(v, 'f', v == int(v) ? 0 : 1).replace('.', ',');
}

QVariantMap GestorPlantillas::validar(const QVariantMap &p) const
{
    if (p.value("nombre").toString().trimmed().isEmpty())
        return error("nombre", "Escriba un nombre para la plantilla.");

    const char *momentos[2] = {"Dia", "Noche"};
    const char *textos[2] = {"de día", "de noche"};
    for (int k = 0; k < 2; ++k) {
        const QString m = momentos[k];
        const double vent = p.value("ventilar" + m).toDouble();
        const double cal = p.value("calef" + m).toDouble();
        const int vmax = p.value("ventanasMax" + m).toInt();
        if (vent < 10 || vent > 35)
            return error("ventilar" + m, QString("La temperatura de ventilación %1 debe estar entre 10 y 35 °C.").arg(textos[k]));
        if (cal < 5 || cal > 25)
            return error("calef" + m, QString("La calefacción %1 debe estar entre 5 y 25 °C.").arg(textos[k]));
        if (cal >= vent)
            return error("calef" + m,
                         QString("La calefacción %1 (%2 °C) supera la ventilación (%3 °C).")
                             .arg(textos[k], num(cal), num(vent)));
        if (vmax < 0 || vmax > 100)
            return error("ventanasMax" + m, "La apertura máxima de las ventanas va de 0 a 100 %.");
    }
    const int sombreo = p.value("sombreo").toInt();
    if (sombreo < 200 || sombreo > 1000)
        return error("sombreo", "El sombreo debe empezar entre 200 y 1000 W/m².");

    const double aviso = p.value("heladaAviso").toDouble();
    const double critica = p.value("heladaCritica").toDouble();
    if (critica >= aviso)
        return error("heladaCritica", "La temperatura crítica de helada debe ser menor que la de aviso.");
    if (aviso < 0 || aviso > 10 || critica < -2)
        return error("heladaAviso", "Los umbrales de helada deben estar entre −2 y 10 °C.");

    static const QRegularExpression hora("^([01]\\d|2[0-3]):[0-5]\\d$");
    const QVariantList riego = p.value("riego").toList();
    if (riego.size() != 4)
        return error("riego", "Faltan datos de riego de algún sector.");
    for (int s = 0; s < riego.size(); ++s) {
        const QVariantMap r = riego.at(s).toMap();
        const QString base = QString("riego.%1.").arg(s);
        const QString sector = QString("sector %1").arg(s + 1);
        if (!hora.match(r.value("inicio").toString()).hasMatch())
            return error(base + "inicio", QString("Escriba la hora de inicio del %1 como 08:30.").arg(sector));
        const int dur = r.value("duracion").toInt();
        const int veces = r.value("veces").toInt();
        if (dur < 1 || dur > 60)
            return error(base + "duracion", QString("La duración del %1 debe estar entre 1 y 60 min.").arg(sector));
        if (veces < 1 || veces > 6)
            return error(base + "veces", QString("El %1 puede regar de 1 a 6 veces al día.").arg(sector));
        if (dur * veces > 180)
            return error(base + "duracion", QString("El %1 regaría más de 3 horas al día.").arg(sector));
        const int minimo = r.value("minimo").toInt();
        if (minimo < 10 || minimo > 60)
            return error(base + "minimo", QString("La humedad mínima del %1 debe estar entre 10 y 60 %.").arg(sector));
    }
    return {{"ok", true}, {"campo", ""}, {"mensaje", ""}};
}

QVariantMap GestorPlantillas::guardarYAplicar(int invernadero, int indice, const QVariantMap &p)
{
    const QVariantMap r = validar(p);
    if (!r.value("ok").toBool() || indice < 0 || indice >= m_plantillas.size()
        || invernadero < 1 || invernadero > 3)
        return r;
    m_plantillas[indice] = p;
    m_asignacion[invernadero - 1] = indice;
    guardarFichero();
    emit plantillasCambiadas();
    emit plantillaAplicada(invernadero, p.value("nombre").toString());
    return r;
}

int GestorPlantillas::guardarComo(const QString &nombre, const QVariantMap &p)
{
    QVariantMap copia = p;
    copia["nombre"] = nombre.trimmed();
    if (!validar(copia).value("ok").toBool())
        return -1;
    m_plantillas.append(copia);
    guardarFichero();
    emit plantillasCambiadas();
    return m_plantillas.size() - 1;
}
