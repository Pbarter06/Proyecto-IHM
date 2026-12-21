/****************************************************************************
** Meta object code from reading C++ file 'simulador.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../simulador.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'simulador.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN9SimuladorE_t {};
} // unnamed namespace

template <> constexpr inline auto Simulador::qt_create_metaobjectdata<qt_meta_tag_ZN9SimuladorE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Simulador",
        "actualizado",
        "",
        "fallosCambiados",
        "temperatura",
        "inv",
        "zona",
        "humedad",
        "humedadSuelo",
        "sector",
        "aperturaVentanas",
        "calefaccionEncendida",
        "pantallasDesplegadas",
        "bombaEnMarcha",
        "valvulaAbierta",
        "ordenarVentanas",
        "porcentaje",
        "ordenarCalefaccion",
        "encender",
        "ordenarPantallas",
        "desplegar",
        "ordenarBomba",
        "marcha",
        "ordenarValvula",
        "abrir",
        "provocarHelada",
        "activa",
        "provocarAveriaBomba",
        "provocarSensorSinDatos",
        "provocarCorteAgua",
        "averiaBombaActiva",
        "sensorSinDatosActivo",
        "restablecer",
        "hora",
        "temperaturaExterior",
        "humedadExterior",
        "radiacion",
        "presionAgua",
        "heladaActiva",
        "corteAguaActivo"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'actualizado'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'fallosCambiados'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'temperatura'
        QtMocHelpers::MethodData<double(int, int) const>(4, 2, QMC::AccessPublic, QMetaType::Double, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 6 },
        }}),
        // Method 'humedad'
        QtMocHelpers::MethodData<double(int, int) const>(7, 2, QMC::AccessPublic, QMetaType::Double, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 6 },
        }}),
        // Method 'humedadSuelo'
        QtMocHelpers::MethodData<double(int, int) const>(8, 2, QMC::AccessPublic, QMetaType::Double, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 9 },
        }}),
        // Method 'aperturaVentanas'
        QtMocHelpers::MethodData<int(int) const>(10, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'calefaccionEncendida'
        QtMocHelpers::MethodData<bool(int) const>(11, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'pantallasDesplegadas'
        QtMocHelpers::MethodData<bool(int) const>(12, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'bombaEnMarcha'
        QtMocHelpers::MethodData<bool(int) const>(13, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'valvulaAbierta'
        QtMocHelpers::MethodData<bool(int, int) const>(14, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 9 },
        }}),
        // Method 'ordenarVentanas'
        QtMocHelpers::MethodData<void(int, int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 16 },
        }}),
        // Method 'ordenarCalefaccion'
        QtMocHelpers::MethodData<void(int, bool)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Bool, 18 },
        }}),
        // Method 'ordenarPantallas'
        QtMocHelpers::MethodData<void(int, bool)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Bool, 20 },
        }}),
        // Method 'ordenarBomba'
        QtMocHelpers::MethodData<void(int, bool)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Bool, 22 },
        }}),
        // Method 'ordenarValvula'
        QtMocHelpers::MethodData<void(int, int, bool)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 9 }, { QMetaType::Bool, 24 },
        }}),
        // Method 'provocarHelada'
        QtMocHelpers::MethodData<void(bool)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 26 },
        }}),
        // Method 'provocarAveriaBomba'
        QtMocHelpers::MethodData<void(int, bool)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Bool, 26 },
        }}),
        // Method 'provocarSensorSinDatos'
        QtMocHelpers::MethodData<void(int, int, bool)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 9 }, { QMetaType::Bool, 26 },
        }}),
        // Method 'provocarCorteAgua'
        QtMocHelpers::MethodData<void(bool)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 26 },
        }}),
        // Method 'averiaBombaActiva'
        QtMocHelpers::MethodData<bool(int) const>(30, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 },
        }}),
        // Method 'sensorSinDatosActivo'
        QtMocHelpers::MethodData<bool(int, int) const>(31, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 5 }, { QMetaType::Int, 9 },
        }}),
        // Method 'restablecer'
        QtMocHelpers::MethodData<void()>(32, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'hora'
        QtMocHelpers::PropertyData<QDateTime>(33, QMetaType::QDateTime, QMC::DefaultPropertyFlags, 0),
        // property 'temperaturaExterior'
        QtMocHelpers::PropertyData<double>(34, QMetaType::Double, QMC::DefaultPropertyFlags, 0),
        // property 'humedadExterior'
        QtMocHelpers::PropertyData<double>(35, QMetaType::Double, QMC::DefaultPropertyFlags, 0),
        // property 'radiacion'
        QtMocHelpers::PropertyData<double>(36, QMetaType::Double, QMC::DefaultPropertyFlags, 0),
        // property 'presionAgua'
        QtMocHelpers::PropertyData<double>(37, QMetaType::Double, QMC::DefaultPropertyFlags, 0),
        // property 'heladaActiva'
        QtMocHelpers::PropertyData<bool>(38, QMetaType::Bool, QMC::DefaultPropertyFlags, 1),
        // property 'corteAguaActivo'
        QtMocHelpers::PropertyData<bool>(39, QMetaType::Bool, QMC::DefaultPropertyFlags, 1),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Simulador, qt_meta_tag_ZN9SimuladorE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Simulador::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9SimuladorE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9SimuladorE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN9SimuladorE_t>.metaTypes,
    nullptr
} };

void Simulador::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Simulador *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->actualizado(); break;
        case 1: _t->fallosCambiados(); break;
        case 2: { double _r = _t->temperatura((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<double*>(_a[0]) = std::move(_r); }  break;
        case 3: { double _r = _t->humedad((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<double*>(_a[0]) = std::move(_r); }  break;
        case 4: { double _r = _t->humedadSuelo((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<double*>(_a[0]) = std::move(_r); }  break;
        case 5: { int _r = _t->aperturaVentanas((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 6: { bool _r = _t->calefaccionEncendida((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 7: { bool _r = _t->pantallasDesplegadas((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 8: { bool _r = _t->bombaEnMarcha((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 9: { bool _r = _t->valvulaAbierta((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 10: _t->ordenarVentanas((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 11: _t->ordenarCalefaccion((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 12: _t->ordenarPantallas((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 13: _t->ordenarBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 14: _t->ordenarValvula((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 15: _t->provocarHelada((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 16: _t->provocarAveriaBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 17: _t->provocarSensorSinDatos((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 18: _t->provocarCorteAgua((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 19: { bool _r = _t->averiaBombaActiva((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 20: { bool _r = _t->sensorSinDatosActivo((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 21: _t->restablecer(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Simulador::*)()>(_a, &Simulador::actualizado, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Simulador::*)()>(_a, &Simulador::fallosCambiados, 1))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QDateTime*>(_v) = _t->hora(); break;
        case 1: *reinterpret_cast<double*>(_v) = _t->temperaturaExterior(); break;
        case 2: *reinterpret_cast<double*>(_v) = _t->humedadExterior(); break;
        case 3: *reinterpret_cast<double*>(_v) = _t->radiacion(); break;
        case 4: *reinterpret_cast<double*>(_v) = _t->presionAgua(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->heladaActiva(); break;
        case 6: *reinterpret_cast<bool*>(_v) = _t->corteAguaActivo(); break;
        default: break;
        }
    }
}

const QMetaObject *Simulador::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Simulador::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9SimuladorE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Simulador::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 22)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 22;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void Simulador::actualizado()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Simulador::fallosCambiados()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
