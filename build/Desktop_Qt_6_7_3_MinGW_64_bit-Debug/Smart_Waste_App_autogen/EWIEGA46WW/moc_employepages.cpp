/****************************************************************************
** Meta object code from reading C++ file 'employepages.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.7.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../employepages.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'employepages.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSEmployePagesENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSEmployePagesENDCLASS = QtMocHelpers::stringData(
    "EmployePages",
    "showListPage",
    "",
    "showFormPage",
    "showStatsPage",
    "onConfirmAdd",
    "onConfirmUpdate",
    "onDeleteEmployee",
    "employeeId",
    "onEditEmployee",
    "onSearchTextChanged",
    "text",
    "onSortChanged",
    "index",
    "openFilterDialog",
    "exportPDF",
    "exportCSV",
    "uploadImage"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSEmployePagesENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   92,    2, 0x08,    1 /* Private */,
       3,    0,   93,    2, 0x08,    2 /* Private */,
       4,    0,   94,    2, 0x08,    3 /* Private */,
       5,    0,   95,    2, 0x08,    4 /* Private */,
       6,    0,   96,    2, 0x08,    5 /* Private */,
       7,    1,   97,    2, 0x08,    6 /* Private */,
       9,    1,  100,    2, 0x08,    8 /* Private */,
      10,    1,  103,    2, 0x08,   10 /* Private */,
      12,    1,  106,    2, 0x08,   12 /* Private */,
      14,    0,  109,    2, 0x08,   14 /* Private */,
      15,    0,  110,    2, 0x08,   15 /* Private */,
      16,    0,  111,    2, 0x08,   16 /* Private */,
      17,    0,  112,    2, 0x08,   17 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject EmployePages::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSEmployePagesENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSEmployePagesENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSEmployePagesENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<EmployePages, std::true_type>,
        // method 'showListPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showFormPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showStatsPage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onConfirmAdd'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onConfirmUpdate'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDeleteEmployee'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onEditEmployee'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onSearchTextChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onSortChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'openFilterDialog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'exportPDF'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'exportCSV'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'uploadImage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void EmployePages::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<EmployePages *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->showListPage(); break;
        case 1: _t->showFormPage(); break;
        case 2: _t->showStatsPage(); break;
        case 3: _t->onConfirmAdd(); break;
        case 4: _t->onConfirmUpdate(); break;
        case 5: _t->onDeleteEmployee((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 6: _t->onEditEmployee((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->onSearchTextChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->onSortChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->openFilterDialog(); break;
        case 10: _t->exportPDF(); break;
        case 11: _t->exportCSV(); break;
        case 12: _t->uploadImage(); break;
        default: ;
        }
    }
}

const QMetaObject *EmployePages::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *EmployePages::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSEmployePagesENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int EmployePages::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }
    return _id;
}
QT_WARNING_POP
