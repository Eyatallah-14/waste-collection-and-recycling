/****************************************************************************
** Meta object code from reading C++ file 'zonepages.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.7.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../zonepages.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'zonepages.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.7.3. It"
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

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSZonePagesENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSZonePagesENDCLASS = QtMocHelpers::stringData(
    "ZonePages",
    "showListPage",
    "",
    "showFormPage",
    "showStatsPage",
    "showMapPage",
    "ajouterZone",
    "modifierZone",
    "supprimerZone",
    "rechercherZone",
    "filtrerParType",
    "trierColonne",
    "col",
    "trierParNom",
    "trierParType",
    "exporterPDF",
    "exporterCSV"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSZonePagesENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   98,    2, 0x08,    1 /* Private */,
       3,    0,   99,    2, 0x08,    2 /* Private */,
       4,    0,  100,    2, 0x08,    3 /* Private */,
       5,    0,  101,    2, 0x08,    4 /* Private */,
       6,    0,  102,    2, 0x08,    5 /* Private */,
       7,    0,  103,    2, 0x08,    6 /* Private */,
       8,    0,  104,    2, 0x08,    7 /* Private */,
       9,    0,  105,    2, 0x08,    8 /* Private */,
      10,    0,  106,    2, 0x08,    9 /* Private */,
      11,    1,  107,    2, 0x08,   10 /* Private */,
      13,    0,  110,    2, 0x08,   12 /* Private */,
      14,    0,  111,    2, 0x08,   13 /* Private */,
      15,    0,  112,    2, 0x08,   14 /* Private */,
      16,    0,  113,    2, 0x08,   15 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject ZonePages::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSZonePagesENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSZonePagesENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSZonePagesENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ZonePages, std::true_type>,
        // method 'showListPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showFormPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showStatsPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showMapPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'ajouterZone'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'modifierZone'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'supprimerZone'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'rechercherZone'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'filtrerParType'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'trierColonne'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'trierParNom'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'trierParType'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'exporterPDF'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'exporterCSV'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ZonePages::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ZonePages *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showListPage(); break;
        case 1: _t->showFormPage(); break;
        case 2: _t->showStatsPage(); break;
        case 3: _t->showMapPage(); break;
        case 4: _t->ajouterZone(); break;
        case 5: _t->modifierZone(); break;
        case 6: _t->supprimerZone(); break;
        case 7: _t->rechercherZone(); break;
        case 8: _t->filtrerParType(); break;
        case 9: _t->trierColonne((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->trierParNom(); break;
        case 11: _t->trierParType(); break;
        case 12: _t->exporterPDF(); break;
        case 13: _t->exporterCSV(); break;
        default: ;
        }
    }
}

const QMetaObject *ZonePages::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ZonePages::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSZonePagesENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ZonePages::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    return _id;
}
QT_WARNING_POP
