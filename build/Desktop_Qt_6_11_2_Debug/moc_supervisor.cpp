/****************************************************************************
** Meta object code from reading C++ file 'supervisor.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../supervisor.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'supervisor.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN10SupervisorE_t {};
} // unnamed namespace

template <> constexpr inline auto Supervisor::qt_create_metaobjectdata<qt_meta_tag_ZN10SupervisorE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Supervisor",
        "actualizado",
        "",
        "sonidoCambiado",
        "alarmaNueva",
        "id",
        "gravedad",
        "sesionCambiada",
        "datos",
        "QVariantMap",
        "inv",
        "actuador",
        "act",
        "alarma",
        "serie",
        "minutos",
        "setModoManual",
        "manual",
        "enviarOrden",
        "valor",
        "confirmacion",
        "reconocer",
        "entrar",
        "tecnico",
        "codigo",
        "salir",
        "invernaderos",
        "InvernaderoModel*",
        "alarmas",
        "AlarmaModel*",
        "alarmasCentro",
        "AlarmaFiltro*",
        "alarmasActivas",
        "plantillas",
        "GestorPlantillas*",
        "horaTexto",
        "exteriorTexto",
        "revision",
        "usuario",
        "perfilTecnico",
        "silenciado",
        "Actuador",
        "Ventanas",
        "Calefaccion",
        "Pantallas",
        "Bomba",
        "NumActuadores"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'actualizado'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sonidoCambiado'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'alarmaNueva'
        QtMocHelpers::SignalData<void(int, int)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 6 },
        }}),
        // Signal 'sesionCambiada'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'datos'
        QtMocHelpers::MethodData<QVariantMap(int) const>(8, 2, QMC::AccessPublic, 0x80000000 | 9, {{
            { QMetaType::Int, 10 },
        }}),
        // Method 'actuador'
        QtMocHelpers::MethodData<QVariantMap(int, int) const>(11, 2, QMC::AccessPublic, 0x80000000 | 9, {{
            { QMetaType::Int, 10 }, { QMetaType::Int, 12 },
        }}),
        // Method 'alarma'
        QtMocHelpers::MethodData<QVariantMap(int) const>(13, 2, QMC::AccessPublic, 0x80000000 | 9, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'serie'
        QtMocHelpers::MethodData<QVariantMap(int, int) const>(14, 2, QMC::AccessPublic, 0x80000000 | 9, {{
            { QMetaType::Int, 10 }, { QMetaType::Int, 15 },
        }}),
        // Method 'setModoManual'
        QtMocHelpers::MethodData<void(int, int, bool)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 10 }, { QMetaType::Int, 12 }, { QMetaType::Bool, 17 },
        }}),
        // Method 'enviarOrden'
        QtMocHelpers::MethodData<QString(int, int, int)>(18, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Int, 10 }, { QMetaType::Int, 12 }, { QMetaType::Int, 19 },
        }}),
        // Method 'confirmacion'
        QtMocHelpers::MethodData<QVariantMap(int, int, int) const>(20, 2, QMC::AccessPublic, 0x80000000 | 9, {{
            { QMetaType::Int, 10 }, { QMetaType::Int, 12 }, { QMetaType::Int, 19 },
        }}),
        // Method 'reconocer'
        QtMocHelpers::MethodData<bool(int)>(21, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'entrar'
        QtMocHelpers::MethodData<QString(bool, const QString &)>(22, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Bool, 23 }, { QMetaType::QString, 24 },
        }}),
        // Method 'entrar'
        QtMocHelpers::MethodData<QString(bool)>(22, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::QString, {{
            { QMetaType::Bool, 23 },
        }}),
        // Method 'salir'
        QtMocHelpers::MethodData<void()>(25, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'invernaderos'
        QtMocHelpers::PropertyData<InvernaderoModel*>(26, 0x80000000 | 27, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'alarmas'
        QtMocHelpers::PropertyData<AlarmaModel*>(28, 0x80000000 | 29, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'alarmasCentro'
        QtMocHelpers::PropertyData<AlarmaFiltro*>(30, 0x80000000 | 31, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'alarmasActivas'
        QtMocHelpers::PropertyData<AlarmaFiltro*>(32, 0x80000000 | 31, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'plantillas'
        QtMocHelpers::PropertyData<GestorPlantillas*>(33, 0x80000000 | 34, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'horaTexto'
        QtMocHelpers::PropertyData<QString>(35, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'exteriorTexto'
        QtMocHelpers::PropertyData<QString>(36, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'revision'
        QtMocHelpers::PropertyData<int>(37, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'usuario'
        QtMocHelpers::PropertyData<QString>(38, QMetaType::QString, QMC::DefaultPropertyFlags, 3),
        // property 'perfilTecnico'
        QtMocHelpers::PropertyData<bool>(39, QMetaType::Bool, QMC::DefaultPropertyFlags, 3),
        // property 'silenciado'
        QtMocHelpers::PropertyData<bool>(40, QMetaType::Bool, QMC::DefaultPropertyFlags, 1),
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'Actuador'
        QtMocHelpers::EnumData<enum Actuador>(41, 41, QMC::EnumFlags{}).add({
            {   42, Actuador::Ventanas },
            {   43, Actuador::Calefaccion },
            {   44, Actuador::Pantallas },
            {   45, Actuador::Bomba },
            {   46, Actuador::NumActuadores },
        }),
    };
    return QtMocHelpers::metaObjectData<Supervisor, qt_meta_tag_ZN10SupervisorE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Supervisor::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10SupervisorE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10SupervisorE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10SupervisorE_t>.metaTypes,
    nullptr
} };

void Supervisor::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Supervisor *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->actualizado(); break;
        case 1: _t->sonidoCambiado(); break;
        case 2: _t->alarmaNueva((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 3: _t->sesionCambiada(); break;
        case 4: { QVariantMap _r = _t->datos((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 5: { QVariantMap _r = _t->actuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 6: { QVariantMap _r = _t->alarma((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 7: { QVariantMap _r = _t->serie((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 8: _t->setModoManual((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 9: { QString _r = _t->enviarOrden((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 10: { QVariantMap _r = _t->confirmacion((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 11: { bool _r = _t->reconocer((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 12: { QString _r = _t->entrar((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 13: { QString _r = _t->entrar((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 14: _t->salir(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Supervisor::*)()>(_a, &Supervisor::actualizado, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Supervisor::*)()>(_a, &Supervisor::sonidoCambiado, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Supervisor::*)(int , int )>(_a, &Supervisor::alarmaNueva, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Supervisor::*)()>(_a, &Supervisor::sesionCambiada, 3))
            return;
    }
    if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 3:
        case 2:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< AlarmaFiltro* >(); break;
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< AlarmaModel* >(); break;
        case 4:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< GestorPlantillas* >(); break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< InvernaderoModel* >(); break;
        }
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<InvernaderoModel**>(_v) = _t->invernaderos(); break;
        case 1: *reinterpret_cast<AlarmaModel**>(_v) = _t->alarmas(); break;
        case 2: *reinterpret_cast<AlarmaFiltro**>(_v) = _t->alarmasCentro(); break;
        case 3: *reinterpret_cast<AlarmaFiltro**>(_v) = _t->alarmasActivas(); break;
        case 4: *reinterpret_cast<GestorPlantillas**>(_v) = _t->plantillas(); break;
        case 5: *reinterpret_cast<QString*>(_v) = _t->horaTexto(); break;
        case 6: *reinterpret_cast<QString*>(_v) = _t->exteriorTexto(); break;
        case 7: *reinterpret_cast<int*>(_v) = _t->revision(); break;
        case 8: *reinterpret_cast<QString*>(_v) = _t->usuario(); break;
        case 9: *reinterpret_cast<bool*>(_v) = _t->perfilTecnico(); break;
        case 10: *reinterpret_cast<bool*>(_v) = _t->silenciado(); break;
        default: break;
        }
    }
}

const QMetaObject *Supervisor::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Supervisor::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10SupervisorE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Supervisor::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 15;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void Supervisor::actualizado()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Supervisor::sonidoCambiado()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Supervisor::alarmaNueva(int _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2);
}

// SIGNAL 3
void Supervisor::sesionCambiada()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
