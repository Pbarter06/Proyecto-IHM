/****************************************************************************
** Meta object code from reading C++ file 'plantillas.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../plantillas.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'plantillas.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16GestorPlantillasE_t {};
} // unnamed namespace

template <> constexpr inline auto GestorPlantillas::qt_create_metaobjectdata<qt_meta_tag_ZN16GestorPlantillasE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "GestorPlantillas",
        "plantillasCambiadas",
        "",
        "plantillaAplicada",
        "invernadero",
        "nombre",
        "plantillaDe",
        "QVariantMap",
        "indiceDe",
        "validar",
        "p",
        "guardarYAplicar",
        "indice",
        "guardarComo",
        "plantillas",
        "QVariantList",
        "asignaciones",
        "cultivos",
        "fases"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'plantillasCambiadas'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'plantillaAplicada'
        QtMocHelpers::SignalData<void(int, const QString &)>(3, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 4 }, { QMetaType::QString, 5 },
        }}),
        // Method 'plantillaDe'
        QtMocHelpers::MethodData<QVariantMap(int) const>(6, 2, QMC::AccessPublic, 0x80000000 | 7, {{
            { QMetaType::Int, 4 },
        }}),
        // Method 'indiceDe'
        QtMocHelpers::MethodData<int(int) const>(8, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 4 },
        }}),
        // Method 'validar'
        QtMocHelpers::MethodData<QVariantMap(const QVariantMap &) const>(9, 2, QMC::AccessPublic, 0x80000000 | 7, {{
            { 0x80000000 | 7, 10 },
        }}),
        // Method 'guardarYAplicar'
        QtMocHelpers::MethodData<QVariantMap(int, int, const QVariantMap &)>(11, 2, QMC::AccessPublic, 0x80000000 | 7, {{
            { QMetaType::Int, 4 }, { QMetaType::Int, 12 }, { 0x80000000 | 7, 10 },
        }}),
        // Method 'guardarComo'
        QtMocHelpers::MethodData<int(const QString &, const QVariantMap &)>(13, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::QString, 5 }, { 0x80000000 | 7, 10 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'plantillas'
        QtMocHelpers::PropertyData<QVariantList>(14, 0x80000000 | 15, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 0),
        // property 'asignaciones'
        QtMocHelpers::PropertyData<QVariantList>(16, 0x80000000 | 15, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 0),
        // property 'cultivos'
        QtMocHelpers::PropertyData<QStringList>(17, QMetaType::QStringList, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'fases'
        QtMocHelpers::PropertyData<QStringList>(18, QMetaType::QStringList, QMC::DefaultPropertyFlags | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<GestorPlantillas, qt_meta_tag_ZN16GestorPlantillasE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject GestorPlantillas::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16GestorPlantillasE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16GestorPlantillasE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16GestorPlantillasE_t>.metaTypes,
    nullptr
} };

void GestorPlantillas::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<GestorPlantillas *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->plantillasCambiadas(); break;
        case 1: _t->plantillaAplicada((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 2: { QVariantMap _r = _t->plantillaDe((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 3: { int _r = _t->indiceDe((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 4: { QVariantMap _r = _t->validar((*reinterpret_cast<std::add_pointer_t<QVariantMap>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 5: { QVariantMap _r = _t->guardarYAplicar((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QVariantMap>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 6: { int _r = _t->guardarComo((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QVariantMap>>(_a[2])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (GestorPlantillas::*)()>(_a, &GestorPlantillas::plantillasCambiadas, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (GestorPlantillas::*)(int , const QString & )>(_a, &GestorPlantillas::plantillaAplicada, 1))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QVariantList*>(_v) = _t->plantillas(); break;
        case 1: *reinterpret_cast<QVariantList*>(_v) = _t->asignaciones(); break;
        case 2: *reinterpret_cast<QStringList*>(_v) = _t->cultivos(); break;
        case 3: *reinterpret_cast<QStringList*>(_v) = _t->fases(); break;
        default: break;
        }
    }
}

const QMetaObject *GestorPlantillas::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GestorPlantillas::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16GestorPlantillasE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int GestorPlantillas::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void GestorPlantillas::plantillasCambiadas()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void GestorPlantillas::plantillaAplicada(int _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2);
}
QT_WARNING_POP
