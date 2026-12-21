#include "alarmamodel.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

AlarmaModel::AlarmaModel(QObject *parent) : QAbstractListModel(parent) {}

int AlarmaModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_alarmas.size();
}

QVariant AlarmaModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_alarmas.size())
        return {};
    const Alarma &a = m_alarmas.at(index.row());
    switch (role) {
    case IdRole: return a.id;
    case InvernaderoRole: return a.invernadero;
    case TipoRole: return a.tipo;
    case GravedadRole: return a.gravedad;
    case TituloRole: return a.titulo;
    case UbicacionRole: return a.ubicacion;
    case EquipoRole: return a.equipo;
    case ValorRole: return a.valor;
    case DescripcionRole: return a.descripcion;
    case HoraRole: return a.hora;
    case HoraTextoRole: {
        return a.hora.date() == m_hoy ? a.hora.toString("HH:mm")
                                      : a.hora.toString("dd/MM HH:mm");
    }
    case EstadoRole: return a.estado;
    case EstadoTextoRole: {
        if (a.estado == Reconocida && !a.horaReconocida.isNull())
            return QStringLiteral("reconocida %1").arg(a.horaReconocida.toString("HH:mm"));
        if (a.estado == Resuelta && !a.horaResolucion.isNull())
            return QStringLiteral("resuelta %1").arg(a.horaResolucion.toString("HH:mm"));
        return estadoTexto(a.estado);
    }
    case ActivaRole: return a.estado != Resuelta;
    }
    return {};
}

QHash<int, QByteArray> AlarmaModel::roleNames() const
{
    return {
        {IdRole, "alarmaId"},
        {InvernaderoRole, "invernadero"},
        {TipoRole, "tipo"},
        {GravedadRole, "gravedad"},
        {TituloRole, "titulo"},
        {UbicacionRole, "ubicacion"},
        {EquipoRole, "equipo"},
        {ValorRole, "valor"},
        {DescripcionRole, "descripcion"},
        {HoraRole, "hora"},
        {HoraTextoRole, "horaTexto"},
        {EstadoRole, "estado"},
        {EstadoTextoRole, "estadoTexto"},
        {ActivaRole, "activa"},
    };
}

//SQLite -------------------------------------
bool AlarmaModel::abrirBaseDatos(const QString &ruta)
{
    m_bd = QSqlDatabase::addDatabase("QSQLITE", "historico");
    m_bd.setDatabaseName(ruta);
    if (!m_bd.open()) {
        qWarning() << "No se pudo abrir la base de datos" << ruta << m_bd.lastError().text();
        return false;
    }
    QSqlQuery q(m_bd);
    q.exec("CREATE TABLE IF NOT EXISTS alarmas ("
           " id INTEGER PRIMARY KEY, clave TEXT, invernadero INTEGER, tipo INTEGER,"
           " gravedad INTEGER, titulo TEXT, ubicacion TEXT, equipo TEXT, valor TEXT,"
           " descripcion TEXT, hora TEXT, estado INTEGER, reconocida_por TEXT,"
           " hora_reconocida TEXT, hora_resolucion TEXT)");
    q.exec("CREATE TABLE IF NOT EXISTS eventos ("
           " id INTEGER PRIMARY KEY AUTOINCREMENT, hora TEXT, invernadero INTEGER, texto TEXT)");
    // Las alarmas que quedaron activas al cerrar se dan por resueltas al reiniciar
    q.exec("UPDATE alarmas SET estado = 2, hora_resolucion = hora WHERE estado <> 2");
    cargarHistorico();
    return true;
}

void AlarmaModel::cargarHistorico()
{
    QSqlQuery q(m_bd);
    q.exec("SELECT id, clave, invernadero, tipo, gravedad, titulo, ubicacion, equipo, valor,"
           " descripcion, hora, estado, reconocida_por, hora_reconocida, hora_resolucion"
           " FROM alarmas ORDER BY id DESC LIMIT 200");
    QVector<Alarma> cargadas;
    while (q.next()) {
        Alarma a;
        a.id = q.value(0).toInt();
        a.clave = q.value(1).toString();
        a.invernadero = q.value(2).toInt();
        a.tipo = q.value(3).toInt();
        a.gravedad = q.value(4).toInt();
        a.titulo = q.value(5).toString();
        a.ubicacion = q.value(6).toString();
        a.equipo = q.value(7).toString();
        a.valor = q.value(8).toString();
        a.descripcion = q.value(9).toString();
        a.hora = QDateTime::fromString(q.value(10).toString(), Qt::ISODate);
        a.estado = q.value(11).toInt();
        a.reconocidaPor = q.value(12).toString();
        a.horaReconocida = QDateTime::fromString(q.value(13).toString(), Qt::ISODate);
        a.horaResolucion = QDateTime::fromString(q.value(14).toString(), Qt::ISODate);
        cargadas.prepend(a);
        m_siguienteId = qMax(m_siguienteId, a.id + 1);
    }
    QSqlQuery maxId(m_bd);
    if (maxId.exec("SELECT MAX(id) FROM alarmas") && maxId.next())
        m_siguienteId = qMax(m_siguienteId, maxId.value(0).toInt() + 1);

    beginResetModel();
    m_alarmas = cargadas;
    endResetModel();
    emit resumenCambiado();
}

void AlarmaModel::guardar(const Alarma &a, bool nueva)
{
    if (!m_bd.isOpen())
        return;
    QSqlQuery q(m_bd);
    if (nueva) {
        q.prepare("INSERT INTO alarmas (id, clave, invernadero, tipo, gravedad, titulo, ubicacion,"
                  " equipo, valor, descripcion, hora, estado, reconocida_por, hora_reconocida,"
                  " hora_resolucion) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)");
        q.addBindValue(a.id);
        q.addBindValue(a.clave);
        q.addBindValue(a.invernadero);
        q.addBindValue(a.tipo);
    } else {
        q.prepare("UPDATE alarmas SET gravedad=?, titulo=?, ubicacion=?, equipo=?, valor=?,"
                  " descripcion=?, hora=?, estado=?, reconocida_por=?, hora_reconocida=?,"
                  " hora_resolucion=? WHERE id=?");
    }
    q.addBindValue(a.gravedad);
    q.addBindValue(a.titulo);
    q.addBindValue(a.ubicacion);
    q.addBindValue(a.equipo);
    q.addBindValue(a.valor);
    q.addBindValue(a.descripcion);
    q.addBindValue(a.hora.toString(Qt::ISODate));
    q.addBindValue(a.estado);
    q.addBindValue(a.reconocidaPor);
    q.addBindValue(a.horaReconocida.toString(Qt::ISODate));
    q.addBindValue(a.horaResolucion.toString(Qt::ISODate));
    if (!nueva)
        q.addBindValue(a.id);
    if (!q.exec())
        qWarning() << "Error guardando alarma" << q.lastError().text();
}

void AlarmaModel::registrarEvento(const QDateTime &hora, int invernadero, const QString &texto)
{
    if (!m_bd.isOpen())
        return;
    QSqlQuery q(m_bd);
    q.prepare("INSERT INTO eventos (hora, invernadero, texto) VALUES (?,?,?)");
    q.addBindValue(hora.toString(Qt::ISODate));
    q.addBindValue(invernadero);
    q.addBindValue(texto);
    q.exec();
}

// Ciclo de vida ---------------------------------------------------------
int AlarmaModel::crear(Alarma a)
{
    a.id = m_siguienteId++;
    a.estado = SinReconocer;
    beginInsertRows(QModelIndex(), m_alarmas.size(), m_alarmas.size());
    m_alarmas.append(a);
    endInsertRows();
    guardar(a, true);
    emit resumenCambiado();
    return a.id;
}

void AlarmaModel::escalarACritica(int id, const QString &titulo, const QString &valor,
                                  const QString &descripcion)
{
    const int f = fila(id);
    if (f < 0 || m_alarmas[f].gravedad == 2)
        return;
    Alarma &a = m_alarmas[f];
    a.gravedad = 2;
    a.titulo = titulo;
    a.valor = valor;
    a.descripcion = descripcion;

    // Al pasar de aviso a crítica vuelve a sonar y hay que reconocerla otra vez
    a.estado = SinReconocer;
    a.reconocidaPor.clear();
    a.horaReconocida = QDateTime();
    guardar(a, false);
    notificar(id);
}

void AlarmaModel::actualizarValor(int id, const QString &valor)
{
    const int f = fila(id);
    if (f < 0 || m_alarmas[f].valor == valor)
        return;
    m_alarmas[f].valor = valor;
    const QModelIndex i = index(f);
    emit dataChanged(i, i, {ValorRole});
    emit alarmaCambiada(id);
}

bool AlarmaModel::reconocer(int id, const QString &quien, const QDateTime &hora)
{
    const int f = fila(id);
    if (f < 0 || m_alarmas[f].estado != SinReconocer)
        return false;
    Alarma &a = m_alarmas[f];
    a.estado = Reconocida;
    a.reconocidaPor = quien;
    a.horaReconocida = hora;
    guardar(a, false);
    notificar(id);
    return true;
}

void AlarmaModel::resolver(int id, const QDateTime &hora)
{
    const int f = fila(id);
    if (f < 0 || m_alarmas[f].estado == Resuelta)
        return;
    m_alarmas[f].estado = Resuelta;
    m_alarmas[f].horaResolucion = hora;
    guardar(m_alarmas[f], false);
    notificar(id);
}

// Consultas -------------------------------------------
const Alarma *AlarmaModel::buscar(int id) const
{
    const int f = fila(id);
    return f < 0 ? nullptr : &m_alarmas.at(f);
}

QVariantMap AlarmaModel::comoMapa(int id) const
{
    const Alarma *a = buscar(id);
    if (!a)
        return {};
    QVariantMap m;
    const QModelIndex i = index(fila(id));
    const QHash<int, QByteArray> roles = roleNames();
    for (auto it = roles.cbegin(); it != roles.cend(); ++it)
        m.insert(QString::fromUtf8(it.value()), data(i, it.key()));
    m.insert("fechaHora", a->hora.toString("dd/MM/yyyy · HH:mm"));
    m.insert("reconocidaPor", a->reconocidaPor);
    m.insert("pasos", pasos(a->tipo));
    return m;
}

QVector<Alarma> AlarmaModel::activasDe(int invernadero) const
{
    QVector<Alarma> r;
    for (const Alarma &a : m_alarmas)
        if (a.estado != Resuelta && (a.invernadero == invernadero || a.invernadero == 0))
            r.append(a);
    return r;
}

int AlarmaModel::activasSinReconocer() const
{
    int n = 0;
    for (const Alarma &a : m_alarmas)
        n += a.estado == SinReconocer;
    return n;
}

int AlarmaModel::activas() const
{
    int n = 0;
    for (const Alarma &a : m_alarmas)
        n += a.estado != Resuelta;
    return n;
}

bool AlarmaModel::criticaSinReconocer() const
{
    for (const Alarma &a : m_alarmas)
        if (a.estado == SinReconocer && a.gravedad == 2)
            return true;
    return false;
}

QString AlarmaModel::estadoTexto(int estado)
{
    switch (estado) {
    case SinReconocer: return QStringLiteral("sin reconocer");
    case Reconocida: return QStringLiteral("reconocida");
    default: return QStringLiteral("resuelta");
    }
}

// Protocolo de actuación de cada alarma del simulador 
// "accion" indica qué control abre el botón del paso (vacío = sin botón).
QVariantList AlarmaModel::pasos(int tipo)
{
    auto paso = [](const QString &texto, const QString &accion = QString()) {
        return QVariantMap{{"texto", texto}, {"accion", accion}};
    };
    switch (tipo) {
    case Helada:
        return {paso("Cierre las ventanas al 0 %.", "ventanas"),
                paso("Despliegue las pantallas térmicas.", "pantallas"),
                paso("Ponga la calefacción en marcha (seguridad: 12 °C).", "calefaccion")};
    case FalloBomba:
        return {paso("Mire el interruptor de la bomba en la caseta."),
                paso("Si no arranca, pruebe a arrancarla en Manual.", "bomba"),
                paso("Si sigue parada, avise al técnico.")};
    case CorteAgua:
        return {paso("Compruebe la llave general y el nivel del depósito."),
                paso("Pare las bombas para que no trabajen en vacío."),
                paso("Avise al técnico si el agua no vuelve.")};
    case SensorSinDatos:
        return {paso("El riego automático de ese sector queda en pausa."),
                paso("Revise el cable y el conector del sensor."),
                paso("Si no vuelve la señal, avise al técnico.")};
    }
    return {};
}

int AlarmaModel::fila(int id) const
{
    for (int i = 0; i < m_alarmas.size(); ++i)
        if (m_alarmas.at(i).id == id)
            return i;
    return -1;
}

void AlarmaModel::notificar(int id)
{
    const int f = fila(id);
    if (f >= 0) {
        const QModelIndex i = index(f);
        emit dataChanged(i, i);
    }
    emit resumenCambiado();
    emit alarmaCambiada(id);
}
