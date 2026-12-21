#include "supervisor.h"
#include "simulador.h"

#include <QTime>
#include <QUrl>
#include <QtMath>
#include <algorithm>
#include <limits>

static const double NaN = std::numeric_limits<double>::quiet_NaN();
static const int MaxMuestras = 30 * 24 * 60;

// Código del técnico agrónomo ---------------------------------
static const QString CodigoTecnico = QStringLiteral("1234");

Supervisor::Supervisor(Simulador *sim, bool esPC, const QString &carpetaDatos,
                       QObject *parent)
    : QObject(parent),
      m_sim(sim),
      m_esPC(esPC),
      m_plantillas(carpetaDatos + "/plantillas.json")
{
    m_alarmas.abrirBaseDatos(carpetaDatos + "/historico.sqlite");
    m_filtroCentro.setSourceModel(&m_alarmas);
    m_filtroActivas.setSourceModel(&m_alarmas);

    // Señal acústica de las alarmas críticas 
    m_sonido.setSource(QUrl("qrc:/sonidos/alarma.wav"));
    m_sonido.setLoopCount(QSoundEffect::Infinite);
    m_sonido.setVolume(0.8);

    connect(m_sim, &Simulador::actualizado, this, &Supervisor::procesar);
    connect(&m_alarmas, &AlarmaModel::resumenCambiado, this, &Supervisor::actualizarSonido);
    connect(&m_plantillas, &GestorPlantillas::plantillaAplicada, this,
            [this](int inv, const QString &nombre) {
                m_alarmas.registrarEvento(m_sim->hora(), inv,
                                          "Plantilla aplicada: " + nombre);
                controlAutomatico(inv - 1);
                actualizarResumenes();
                ++m_revision;
                emit actualizado();
            });
}

// Textos
QString Supervisor::fmt(double v, int decimales)
{
    if (qIsNaN(v))
        return QStringLiteral("Sin señal");
    return QString::number(v, 'f', decimales).replace('.', ',');
}

QString Supervisor::nombreActuador(int act)
{
    switch (act) {
    case Ventanas: return QStringLiteral("Ventanas cenitales");
    case Calefaccion: return QStringLiteral("Calefacción");
    case Pantallas: return QStringLiteral("Pantallas térmicas");
    case Bomba: return QStringLiteral("Bomba de riego");
    }
    return {};
}

QString Supervisor::horaTexto() const
{
    return m_sim->hora().toString("HH:mm");
}

QString Supervisor::exteriorTexto() const
{
    return QStringLiteral("Exterior %1 °C · %2 % · %3 W/m²")
        .arg(fmt(m_sim->temperaturaExterior()), fmt(m_sim->humedadExterior(), 0),
             fmt(m_sim->radiacion(), 0));
}

bool Supervisor::esDeDia() const
{
    return m_sim->radiacion() > 0.0;
}

double Supervisor::consigna(int inv, const char *campo) const
{
    const QVariantMap p = m_plantillas.plantillaDe(inv + 1);
    return p.value(QString(campo) + (esDeDia() ? "Dia" : "Noche")).toDouble();
}

// Ciclo general
void Supervisor::procesar()
{
    m_alarmas.setHoy(m_sim->hora().date());
    for (int i = 0; i < 3; ++i)
        controlAutomatico(i);
    detectarAlarmas();
    guardarMuestra();
    actualizarResumenes();
    ++m_revision;
    emit actualizado();
}

void Supervisor::enviarAlSimulador(int i, int act)
{
    const int v = m_estado[i].orden[act];
    switch (act) {
    case Ventanas: m_sim->ordenarVentanas(i, v); break;
    case Calefaccion: m_sim->ordenarCalefaccion(i, v != 0); break;
    case Pantallas: m_sim->ordenarPantallas(i, v != 0); break;
    case Bomba: m_sim->ordenarBomba(i, v != 0); break;
    }
}

// Control automático según la plantilla
void Supervisor::controlAutomatico(int i)
{
    if (i < 0 || i > 2)
        return;
    Estado &e = m_estado[i];
    const QVariantMap p = m_plantillas.plantillaDe(i + 1);
    const double tC = m_sim->temperatura(i, 0);
    const double tP = m_sim->temperatura(i, 1);
    double tMin = qIsNaN(tC) ? tP : (qIsNaN(tP) ? tC : qMin(tC, tP));
    const bool frio = !qIsNaN(tMin) && tMin <= p.value("heladaAviso").toDouble();

    if (!e.manual[Ventanas]) {
        const double ventilar = consigna(i, "ventilar");
        const int maximo = int(consigna(i, "ventanasMax"));
        int o = 0;
        if (!frio && !qIsNaN(tC) && tC > ventilar)
            o = qMin(maximo, qRound((tC - ventilar) * 20.0 / 5.0) * 5);
        e.orden[Ventanas] = o;
        enviarAlSimulador(i, Ventanas);
    }
    if (!e.manual[Calefaccion]) {
        const double c = consigna(i, "calef");
        bool on = e.orden[Calefaccion] != 0;
        if (frio)
            on = true;
        else if (!qIsNaN(tC))
            on = tC < c - 0.5 ? true : (tC > c + 1.0 ? false : on);
        e.orden[Calefaccion] = on;
        enviarAlSimulador(i, Calefaccion);
    }
    if (!e.manual[Pantallas]) {
        e.orden[Pantallas] = !esDeDia() || frio
                             || m_sim->radiacion() > p.value("sombreo").toDouble();
        enviarAlSimulador(i, Pantallas);
    }

    // Riego
    const QTime ahora = m_sim->hora().time();
    const int minutoDia = ahora.hour() * 60 + ahora.minute();
    const QVariantList riego = p.value("riego").toList();
    bool algunaValvula = false;
    for (int s = 0; s < 4 && s < riego.size(); ++s) {
        const QVariantMap r = riego.at(s).toMap();
        const QTime ini = QTime::fromString(r.value("inicio").toString(), "HH:mm");
        const int veces = qMax(1, r.value("veces").toInt());
        const int dur = r.value("duracion").toInt();
        const int minimo = r.value("minimo").toInt();
        bool programado = false;
        if (ini.isValid()) {
            const int base = ini.hour() * 60 + ini.minute();
            for (int k = 0; k < veces; ++k) {
                const int inicio = (base + k * (1440 / veces)) % 1440;
                if ((minutoDia - inicio + 1440) % 1440 < dur)
                    programado = true;
            }
        }
        const double hs = m_sim->humedadSuelo(i, s);
        bool abrir = false;
        if (qIsNaN(hs)) {
            e.regando[s] = false;
        } else {
            if (hs < minimo)
                e.regando[s] = true;
            else if (hs >= minimo + 5)
                e.regando[s] = false;
            abrir = programado || e.regando[s];
        }
        m_sim->ordenarValvula(i, s, abrir);
        algunaValvula = algunaValvula || abrir;
    }
    if (!e.manual[Bomba]) {
        e.orden[Bomba] = algunaValvula;
        enviarAlSimulador(i, Bomba);
    }
}

// Alarmas
void Supervisor::detectar(const QString &clave, bool activa, bool critica, const Alarma &plantilla,
                          const QString &tituloCritica, const QString &descripcionCritica)
{
    auto it = m_activas.find(clave);
    if (it == m_activas.end()) {
        if (!activa)
            return;
        Alarma a = plantilla;
        a.clave = clave;
        a.hora = m_sim->hora();
        a.gravedad = critica ? 2 : plantilla.gravedad;
        if (critica && !tituloCritica.isEmpty()) {
            a.titulo = tituloCritica;
            a.descripcion = descripcionCritica;
        }
        const int id = m_alarmas.crear(a);
        m_activas.insert(clave, id);
        emit alarmaNueva(id, a.gravedad);
        return;
    }
    const int id = it.value();
    if (!activa) {
        m_alarmas.resolver(id, m_sim->hora());
        m_activas.erase(it);
        return;
    }
    m_alarmas.actualizarValor(id, plantilla.valor);
    if (critica)
        m_alarmas.escalarACritica(id, tituloCritica.isEmpty() ? plantilla.titulo : tituloCritica,
                                  plantilla.valor,
                                  descripcionCritica.isEmpty() ? plantilla.descripcion
                                                               : descripcionCritica);
}

void Supervisor::detectarAlarmas()
{
    for (int i = 0; i < 3; ++i) {
        const int inv = i + 1;
        const QString nombre = QStringLiteral("Invernadero %1").arg(inv);
        const QVariantMap p = m_plantillas.plantillaDe(inv);
        const double aviso = p.value("heladaAviso").toDouble();
        const double critica = p.value("heladaCritica").toDouble();

        // Frío y helada por zona 
        for (int z = 0; z < 2; ++z) {
            const double t = m_sim->temperatura(i, z);
            const QString zona = z == 0 ? "zona centro" : "zona perímetro";

            Alarma s;
            s.invernadero = inv;
            s.tipo = AlarmaModel::SensorSinDatos;
            s.gravedad = 1;
            s.titulo = "Sensor de temperatura sin datos";
            s.ubicacion = nombre + " · " + zona;
            s.equipo = "Temperatura interior";
            s.valor = "Sin señal";
            s.descripcion = "El sensor de temperatura no envía datos. Se muestra «Sin señal» "
                            "y no se usa su última lectura.";
            detectar(QString("sensor-t-%1-%2").arg(i).arg(z), qIsNaN(t), false, s);
            if (qIsNaN(t))
                continue;

            const QString clave = QString("helada-%1-%2").arg(i).arg(z);
            const bool existe = m_activas.contains(clave);
            Alarma a;
            a.invernadero = inv;
            a.tipo = AlarmaModel::Helada;
            a.gravedad = 1;
            a.titulo = "Frío en la " + zona;
            a.ubicacion = nombre + " · " + zona;
            a.equipo = "Temperatura interior";
            a.valor = fmt(t) + " °C";
            a.descripcion = QString("La temperatura baja hacia el riesgo de helada (aviso a %1 °C). "
                                    "Prepare la protección del cultivo.").arg(fmt(aviso));
            detectar(clave, existe ? t <= aviso + 0.5 : t <= aviso, t <= critica, a,
                     "Helada en la " + zona,
                     QString("La temperatura está por debajo de %1 °C: el cultivo se puede "
                             "dañar. Actúe ya.").arg(fmt(critica)));
        }

        // Sensores de humedad del suelo
        for (int sct = 0; sct < 4; ++sct) {
            const double hs = m_sim->humedadSuelo(i, sct);
            Alarma s;
            s.invernadero = inv;
            s.tipo = AlarmaModel::SensorSinDatos;
            s.gravedad = 1;
            s.titulo = "Sensor de suelo sin datos";
            s.ubicacion = QString("%1 · sector %2").arg(nombre).arg(sct + 1);
            s.equipo = QString("Humedad del suelo, sector %1").arg(sct + 1);
            s.valor = "Sin señal";
            s.descripcion = "El sensor de humedad del suelo no envía datos. "
                            "El riego automático de este sector queda en pausa.";
            detectar(QString("sensor-s-%1-%2").arg(i).arg(sct), qIsNaN(hs), false, s);
        }

        // Fallo de bomba: se ha ordenado la marcha y no arranca
        Estado &e = m_estado[i];
        const bool ordenada = e.orden[Bomba] != 0;
        const bool enMarcha = m_sim->bombaEnMarcha(i);
        e.minutosBombaSinArrancar = (ordenada && !enMarcha) ? e.minutosBombaSinArrancar + 1 : 0;
        const QString claveBomba = QString("bomba-%1").arg(i);

        // Se mantiene hasta que la bomba vuelve a funcionar cuando se le ordena
        const bool falloBomba = m_activas.contains(claveBomba) ? !(ordenada && enMarcha)
                                                               : e.minutosBombaSinArrancar >= 2;
        Alarma b;
        b.invernadero = inv;
        b.tipo = AlarmaModel::FalloBomba;
        b.gravedad = 2;
        b.titulo = "Fallo de la bomba de riego";
        b.ubicacion = nombre + " · sectores 1–4";
        b.equipo = "Bomba de riego";
        b.valor = ordenada ? "Parada (orden: en marcha)" : "Parada";
        b.descripcion = "La bomba no arranca aunque el sistema la ha mandado poner en marcha. "
                        "Los 4 sectores no reciben agua.";
        detectar(claveBomba, falloBomba, true, b);
    }

    // Corte de agua: afecta a toda la instalación
    Alarma c;
    c.invernadero = 0;
    c.tipo = AlarmaModel::CorteAgua;
    c.gravedad = 2;
    c.titulo = "Corte de agua";
    c.ubicacion = "Toda la instalación";
    c.equipo = "Red de riego";
    c.valor = fmt(m_sim->presionAgua()) + " bar";
    c.descripcion = "No llega agua a la red de riego. Ningún sector puede regar hasta que vuelva.";
    detectar("agua", m_sim->presionAgua() < 0.5, true, c);
}

void Supervisor::actualizarSonido()
{
    const bool debeSonar = m_alarmas.criticaSinReconocer();
    if (debeSonar && !m_sonido.isPlaying())
        m_sonido.play();
    else if (!debeSonar && m_sonido.isPlaying())
        m_sonido.stop();
    emit sonidoCambiado();
}

bool Supervisor::reconocer(int id)
{
    const QString quien = (m_usuario.isEmpty() ? QStringLiteral("Operario") : m_usuario)
                          + (m_esPC ? " (oficina)" : " (caseta)");
    const Alarma *a = m_alarmas.buscar(id);
    if (!a || !m_alarmas.reconocer(id, quien, m_sim->hora()))
        return false;
    m_alarmas.registrarEvento(m_sim->hora(), a->invernadero, "Alarma reconocida: " + a->titulo);
    actualizarResumenes();
    ++m_revision;
    emit actualizado();
    return true;
}

QVariantMap Supervisor::alarma(int id) const
{
    QVariantMap m = m_alarmas.comoMapa(id);
    if (!m.isEmpty()) {
        const int inv = m.value("invernadero").toInt();
        m.insert("lugarCorto", inv == 0 ? QStringLiteral("Toda la instalación")
                                        : QStringLiteral("Invernadero %1").arg(inv));
    }
    return m;
}


// Texto de una alarma en una sola línea
QString Supervisor::textoCorto(const Alarma &a)
{
    QString lugar = a.ubicacion.section(" · ", 1);   // "zona centro", "sector 4"…
    lugar.remove("zona ");
    switch (a.tipo) {
    case AlarmaModel::Helada:
        return (a.gravedad == 2 ? "Helada " : "Frío ") + lugar;
    case AlarmaModel::SensorSinDatos:
        return lugar.left(1).toUpper() + lugar.mid(1) + " sin señal";
    case AlarmaModel::FalloBomba:
        return QStringLiteral("Fallo de la bomba");
    }
    return a.titulo;
}

// Líneas de la tarjeta para alarmas
QVariantList Supervisor::avisosTarjeta(const QVector<Alarma> &activas, int maximo)
{
    struct Linea { Alarma alarma; int mas; };
    QVector<Linea> lineas;
    const bool agrupar = activas.size() > maximo;
    for (const Alarma &a : activas) {
        auto it = lineas.end();
        if (agrupar)
            it = std::find_if(lineas.begin(), lineas.end(), [&a](const Linea &l) {
                return l.alarma.tipo == a.tipo && l.alarma.gravedad == a.gravedad;
            });
        if (it != lineas.end())
            ++it->mas;
        else
            lineas.append({a, 0});
    }

    const int visibles = lineas.size() > maximo ? maximo - 1 : int(lineas.size());
    QVariantList r;
    for (int k = 0; k < visibles; ++k) {
        const Linea &l = lineas.at(k);
        r.append(QVariantMap{{"texto", textoCorto(l.alarma)},
                             {"gravedad", l.alarma.gravedad}, {"mas", l.mas}});
    }
    if (visibles < lineas.size()) {
        int resto = 0;
        for (int k = visibles; k < lineas.size(); ++k)
            resto += 1 + lineas.at(k).mas;
        r.append(QVariantMap{{"texto", QStringLiteral("Otras alarmas")},
                             {"gravedad", lineas.at(visibles).alarma.gravedad}, {"mas", resto}});
    }
    return r;
}

// Resúmenes y datos
void Supervisor::actualizarResumenes()
{
    for (int i = 0; i < 3; ++i) {
        const int inv = i + 1;
        const QVariantMap p = m_plantillas.plantillaDe(inv);
        ResumenInvernadero r;
        r.nombre = QStringLiteral("Invernadero %1").arg(inv);
        r.cultivo = p.value("cultivo").toString() + " · " + p.value("fase").toString().toLower();
        r.temperatura = m_sim->temperatura(i, 0);
        r.humedad = m_sim->humedad(i, 0);
        r.tempPerimetro = m_sim->temperatura(i, 1);
        for (int s = 0; s < 4; ++s)
            r.suelo.append(m_sim->humedadSuelo(i, s));
        for (int z = 0; z < 2; ++z) {
            const auto it = m_activas.constFind(QString("helada-%1-%2").arg(i).arg(z));
            const Alarma *a = it == m_activas.constEnd() ? nullptr : m_alarmas.buscar(it.value());
            r.estadoZonas.append(a ? a->gravedad : 0);
        }
        for (bool m : m_estado[i].manual)
            r.modoManual = r.modoManual || m;

        QVector<Alarma> activas = m_alarmas.activasDe(inv);
        std::sort(activas.begin(), activas.end(), [](const Alarma &a, const Alarma &b) {
            if (a.gravedad != b.gravedad)
                return a.gravedad > b.gravedad;
            return a.hora != b.hora ? a.hora > b.hora : a.id < b.id;
        });
        r.avisos = avisosTarjeta(activas, m_esPC ? 5 : 3);
        if (!activas.isEmpty()) {
            const Alarma &a = activas.first();
            r.estado = a.gravedad;
            r.alarmaPrincipal = a.id;
            r.mensaje = a.tipo == AlarmaModel::Helada ? a.titulo + ": " + a.valor : a.titulo;
            const int resto = activas.size() - 1;
            if (resto == 1)
                r.mensaje += " y 1 alarma más";
            else if (resto > 1)
                r.mensaje += QStringLiteral(" y %1 alarmas más").arg(resto);
        }
        m_invernaderos.actualizar(i, r);
    }
}

QVariantMap Supervisor::actuador(int inv, int act) const
{
    const int i = inv - 1;
    if (i < 0 || i > 2 || act < 0 || act >= NumActuadores)
        return {};
    const Estado &e = m_estado[i];
    QVariantMap m;
    m["actuador"] = act;
    m["nombre"] = nombreActuador(act);
    m["manual"] = e.manual[act];
    m["orden"] = e.orden[act];
    QString resumen, real;
    int valorReal = 0;
    switch (act) {
    case Ventanas: {
        valorReal = m_sim->aperturaVentanas(i);
        const bool moviendo = valorReal != e.orden[act];
        real = QString::number(valorReal) + " %";
        if (moviendo)
            real += valorReal < e.orden[act] ? " · abriendo" : " · cerrando";
        resumen = valorReal == 0 && !moviendo ? "Cerradas · 0 %"
                  : moviendo ? (valorReal < e.orden[act] ? "Abriendo · " : "Cerrando · ") + QString::number(valorReal) + " %"
                             : "Abiertas · " + QString::number(valorReal) + " %";
        m["tipoControl"] = "porcentaje";
        break;
    }
    case Calefaccion:
        valorReal = m_sim->calefaccionEncendida(i);
        real = valorReal ? "Encendida" : "Apagada";
        resumen = valorReal ? "Encendida · " + fmt(consigna(i, "calef"), 0) + " °C" : "Apagada";
        m["tipoControl"] = "onoff";
        m["textoOn"] = "Encender";
        m["textoOff"] = "Apagar";
        break;
    case Pantallas:
        valorReal = m_sim->pantallasDesplegadas(i);
        real = valorReal ? "Desplegadas" : "Recogidas";
        resumen = real;
        m["tipoControl"] = "onoff";
        m["textoOn"] = "Desplegar";
        m["textoOff"] = "Recoger";
        break;
    case Bomba:
        valorReal = m_sim->bombaEnMarcha(i);
        real = valorReal ? "En marcha" : "Parada";
        resumen = (e.orden[act] && !valorReal) ? "Parada (orden: en marcha)" : real;
        m["tipoControl"] = "onoff";
        m["textoOn"] = "Poner en marcha";
        m["textoOff"] = "Parar";
        break;
    }
    m["real"] = valorReal;
    m["realTexto"] = real;
    m["resumen"] = resumen;
    m["confirmado"] = valorReal == e.orden[act];
    return m;
}

QVariantMap Supervisor::datos(int inv) const
{
    const int i = inv - 1;
    if (i < 0 || i > 2)
        return {};
    const QVariantMap p = m_plantillas.plantillaDe(inv);
    QVariantMap m;
    m["numero"] = inv;
    m["nombre"] = QStringLiteral("Invernadero %1").arg(inv);
    m["cultivo"] = p.value("cultivo");
    m["fase"] = p.value("fase");
    m["plantilla"] = p.value("nombre");
    m["tCentro"] = m_sim->temperatura(i, 0);
    m["tPerimetro"] = m_sim->temperatura(i, 1);
    m["hCentro"] = m_sim->humedad(i, 0);
    m["hPerimetro"] = m_sim->humedad(i, 1);
    QVariantList suelo, minimos, regando;
    const QVariantList riego = p.value("riego").toList();
    for (int s = 0; s < 4; ++s) {
        suelo.append(m_sim->humedadSuelo(i, s));
        minimos.append(riego.value(s).toMap().value("minimo"));
        regando.append(m_sim->valvulaAbierta(i, s) && m_sim->bombaEnMarcha(i)
                       && m_sim->presionAgua() > 0.5);
    }
    m["suelo"] = suelo;
    m["sueloMinimo"] = minimos;
    m["regando"] = regando;
    QVariantList acts;
    for (int a = 0; a < NumActuadores; ++a)
        acts.append(actuador(inv, a));
    m["actuadores"] = acts;

    // Estado y alarma principal desde el modelo de resumen
    const QModelIndex idx = m_invernaderos.index(i);
    m["estado"] = idx.data(InvernaderoModel::EstadoRole);
    m["mensaje"] = idx.data(InvernaderoModel::MensajeRole);
    m["alarmaPrincipal"] = idx.data(InvernaderoModel::AlarmaPrincipalRole);
    m["estadoZonas"] = idx.data(InvernaderoModel::EstadoZonasRole);
    m["modoManual"] = idx.data(InvernaderoModel::ModoManualRole);
    return m;
}

// Modos y órdenes
void Supervisor::setModoManual(int inv, int act, bool manual)
{
    const int i = inv - 1;
    if (i < 0 || i > 2 || act < 0 || act >= NumActuadores || m_estado[i].manual[act] == manual)
        return;
    m_estado[i].manual[act] = manual;
    m_alarmas.registrarEvento(m_sim->hora(), inv,
                              nombreActuador(act) + (manual ? " pasa a Manual" : " vuelve a Automático"));
    if (!manual)
        controlAutomatico(i);
    actualizarResumenes();
    ++m_revision;
    emit actualizado();
}

QString Supervisor::enviarOrden(int inv, int act, int valor)
{
    const int i = inv - 1;
    if (i < 0 || i > 2 || act < 0 || act >= NumActuadores)
        return QStringLiteral("Equipo no disponible.");
    // El sistema comprueba el modo antes de aceptar una orden 
    if (!m_estado[i].manual[act])
        return QStringLiteral("Pase el equipo a Manual para darle órdenes.");
    m_estado[i].orden[act] = act == Ventanas ? qBound(0, valor, 100) : (valor ? 1 : 0);
    enviarAlSimulador(i, act);
    m_alarmas.registrarEvento(m_sim->hora(), inv,
                              QStringLiteral("Orden manual a %1: %2").arg(nombreActuador(act)).arg(valor));
    ++m_revision;
    emit actualizado();
    return {};
}

QVariantMap Supervisor::confirmacion(int inv, int act, int valor) const
{
    const int i = inv - 1;
    QVariantMap m{{"critica", false}};
    if (i < 0 || i > 2)
        return m;
    const double aviso = m_plantillas.plantillaDe(inv).value("heladaAviso").toDouble();
    const double tC = m_sim->temperatura(i, 0), tP = m_sim->temperatura(i, 1);
    const double tMin = qIsNaN(tC) ? tP : (qIsNaN(tP) ? tC : qMin(tC, tP));
    const bool frio = !qIsNaN(tMin) && tMin <= aviso + 2.0;

    if (act == Bomba && valor == 0) {
        m["critica"] = true;
        m["titulo"] = QStringLiteral("¿Parar la bomba de riego del Invernadero %1?").arg(inv);
        m["texto"] = QStringLiteral("Los sectores 1 a 4 dejarán de regar hasta que la vuelva a poner en marcha.");
        m["aceptar"] = QStringLiteral("Sí, parar la bomba");
    } else if (act == Calefaccion && valor == 0 && frio) {
        m["critica"] = true;
        m["titulo"] = QStringLiteral("¿Apagar la calefacción del Invernadero %1?").arg(inv);
        m["texto"] = QStringLiteral("Hace frío dentro (%1 °C). Sin calefacción puede haber helada.").arg(fmt(tMin));
        m["aceptar"] = QStringLiteral("Sí, apagar");
    } else if (act == Ventanas && valor > 0 && frio) {
        m["critica"] = true;
        m["titulo"] = QStringLiteral("¿Abrir las ventanas con riesgo de helada?");
        m["texto"] = QStringLiteral("Dentro hay %1 °C. Abrir al %2 % dejará entrar el aire frío.").arg(fmt(tMin)).arg(valor);
        m["aceptar"] = QStringLiteral("Sí, abrir al %1 %").arg(valor);
    }
    return m;
}

// Históricos
void Supervisor::guardarMuestra()
{
    const qint64 minuto = m_sim->hora().toSecsSinceEpoch() / 60;
    for (int i = 0; i < 3; ++i) {
        Muestra mu;
        mu.minuto = minuto;
        mu.tCentro = float(m_sim->temperatura(i, 0));
        mu.tPerimetro = float(m_sim->temperatura(i, 1));
        mu.tExterior = float(m_sim->temperaturaExterior());
        mu.hCentro = float(m_sim->humedad(i, 0));
        mu.hPerimetro = float(m_sim->humedad(i, 1));
        mu.radiacion = float(m_sim->radiacion());
        for (int s = 0; s < 4; ++s)
            mu.suelo[s] = float(m_sim->humedadSuelo(i, s));
        QVector<Muestra> &h = m_historial[i];
        h.append(mu);
        if (h.size() > MaxMuestras)
            h.remove(0, h.size() - MaxMuestras);
    }
}

QVariantMap Supervisor::serie(int inv, int minutos) const
{
    const int i = inv - 1;
    QVariantMap r;
    if (i < 0 || i > 2 || minutos <= 0)
        return r;
    const QDateTime fin = m_sim->hora();
    const QDateTime inicio = fin.addSecs(-qint64(minutos) * 60);
    const qint64 mFin = fin.toSecsSinceEpoch() / 60;
    const qint64 mIni = mFin - minutos;

    const QVector<Muestra> &h = m_historial[i];
    int primero = 0;
    while (primero < h.size() && h.at(primero).minuto < mIni)
        ++primero;
    const int n = h.size() - primero;
    const int paso = qMax(1, n / 360); 

    QVariantList x, tC, tP, tE, hC, hP, rad;
    std::array<QVariantList, 4> suelo;
    for (int k = primero; k < h.size(); k += paso) {
        Muestra m = h.at(k);
        const int finTramo = qMin(int(h.size()), k + paso);
        const int cuantos = finTramo - k;
        if (cuantos > 1) {
            double sC = 0, sP = 0, sE = 0, shC = 0, shP = 0, sR = 0;
            double sS[4] = {0, 0, 0, 0};
            for (int j = k; j < finTramo; ++j) {
                const Muestra &q = h.at(j);
                sC += q.tCentro; sP += q.tPerimetro; sE += q.tExterior;
                shC += q.hCentro; shP += q.hPerimetro; sR += q.radiacion;
                for (int s = 0; s < 4; ++s)
                    sS[s] += q.suelo[s];   // un NaN deja el punto en NaN
            }
            m.tCentro = sC / cuantos; m.tPerimetro = sP / cuantos; m.tExterior = sE / cuantos;
            m.hCentro = shC / cuantos; m.hPerimetro = shP / cuantos; m.radiacion = sR / cuantos;
            for (int s = 0; s < 4; ++s)
                m.suelo[s] = sS[s] / cuantos;
        }
        x.append(double(m.minuto - mIni) / minutos);
        tC.append(m.tCentro);
        tP.append(m.tPerimetro);
        tE.append(m.tExterior);
        hC.append(m.hCentro);
        hP.append(m.hPerimetro);
        rad.append(m.radiacion / 10.0);
        for (int s = 0; s < 4; ++s)
            suelo[s].append(m.suelo[s]);
    }
    r["fin"] = fin;
    r["minutos"] = minutos;
    r["x"] = x;
    r["tCentro"] = tC;
    r["tPerimetro"] = tP;
    r["tExterior"] = tE;
    r["hCentro"] = hC;
    r["hPerimetro"] = hP;
    r["radiacion"] = rad;
    for (int s = 0; s < 4; ++s)
        r[QStringLiteral("suelo%1").arg(s + 1)] = suelo[s];

    // Marcadores de alarmas en la línea de tiempo
    QVariantList eventos;
    for (const Alarma &a : m_alarmas.todas()) {
        if ((a.invernadero != inv && a.invernadero != 0) || a.hora < inicio || a.hora > fin)
            continue;
        eventos.append(QVariantMap{
            {"x", double(a.hora.toSecsSinceEpoch() / 60 - mIni) / minutos},
            {"id", a.id},
            {"gravedad", a.gravedad},
            {"titulo", a.titulo},
            {"hora", a.hora.toString("HH:mm")}});
    }
    r["eventos"] = eventos;

    // Etiquetas del eje de tiempo (5 marcas)
    QVariantList marcas;
    for (int k = 0; k <= 4; ++k) {
        const QDateTime t = inicio.addSecs(qint64(minutos) * 60 * k / 4);
        marcas.append(minutos > 2 * 24 * 60 ? t.toString("dd/MM") : t.toString("HH:mm"));
    }
    r["marcas"] = marcas;
    return r;
}

QString Supervisor::entrar(bool tecnico, const QString &codigo)
{
    if (tecnico && codigo != CodigoTecnico)
        return QStringLiteral("Código incorrecto. Si no lo sabe, entre como operario.");
    m_perfilTecnico = tecnico;
    m_usuario = tecnico ? QStringLiteral("Técnico agrónomo") : QStringLiteral("Operario");
    m_alarmas.registrarEvento(m_sim->hora(), 0, "Entra: " + m_usuario
                              + (m_esPC ? " (oficina)" : " (caseta)"));
    emit sesionCambiada();
    return QString();
}

void Supervisor::salir()
{
    if (m_usuario.isEmpty())
        return;
    m_alarmas.registrarEvento(m_sim->hora(), 0, "Sale: " + m_usuario);
    m_perfilTecnico = false;
    m_usuario.clear();
    emit sesionCambiada();
}
