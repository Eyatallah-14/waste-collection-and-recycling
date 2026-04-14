/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.7.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../mainwindow.h"
#include <QtGui/qtextcursor.h>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSMissionCalendarWidgetENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSMissionCalendarWidgetENDCLASS = QtMocHelpers::stringData(
    "MissionCalendarWidget"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSMissionCalendarWidgetENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

Q_CONSTINIT const QMetaObject MissionCalendarWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSMissionCalendarWidgetENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSMissionCalendarWidgetENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSMissionCalendarWidgetENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MissionCalendarWidget, std::true_type>
    >,
    nullptr
} };

void MissionCalendarWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject *MissionCalendarWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MissionCalendarWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSMissionCalendarWidgetENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MissionCalendarWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    return _id;
}
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSImageButtonHoverFilterENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSImageButtonHoverFilterENDCLASS = QtMocHelpers::stringData(
    "ImageButtonHoverFilter"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSImageButtonHoverFilterENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

Q_CONSTINIT const QMetaObject ImageButtonHoverFilter::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSImageButtonHoverFilterENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSImageButtonHoverFilterENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSImageButtonHoverFilterENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ImageButtonHoverFilter, std::true_type>
    >,
    nullptr
} };

void ImageButtonHoverFilter::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject *ImageButtonHoverFilter::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ImageButtonHoverFilter::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSImageButtonHoverFilterENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ImageButtonHoverFilter::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    return _id;
}
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSMainWindowENDCLASS_t {};
constexpr auto qt_meta_stringdata_CLASSMainWindowENDCLASS = QtMocHelpers::stringData(
    "MainWindow",
    "on_pushButton_clicked",
    "",
    "on_pushButton_5_clicked",
    "on_pushButton_6_clicked",
    "on_pushButton_7_clicked",
    "on_pushButton_8_clicked",
    "on_pushButton_9_clicked",
    "onAddVehiculeClicked",
    "onUpdateVehiculeClicked",
    "onDeleteVehiculeClicked",
    "onSendEmailClicked",
    "onStatsClicked",
    "onExportPDFClicked",
    "onChatbotClicked",
    "onSaveVehiculeForm",
    "onCancelForm",
    "onApplySearch",
    "onApplySort",
    "onBackToVehiculeList",
    "onChatSendClicked",
    "onChatResponseReceived",
    "response",
    "onChatErrorOccurred",
    "error",
    "onAddMissionClicked",
    "onUpdateMissionClicked",
    "onDeleteMissionClicked",
    "onSaveMissionForm",
    "onCancelMissionForm",
    "onCloseMissionForm",
    "on_btnSearchMission_clicked",
    "on_btnApplySortGroup_clicked",
    "on_btnEstimerFin_clicked",
    "onMissionStatsClicked"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSMainWindowENDCLASS[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      31,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  200,    2, 0x08,    1 /* Private */,
       3,    0,  201,    2, 0x08,    2 /* Private */,
       4,    0,  202,    2, 0x08,    3 /* Private */,
       5,    0,  203,    2, 0x08,    4 /* Private */,
       6,    0,  204,    2, 0x08,    5 /* Private */,
       7,    0,  205,    2, 0x08,    6 /* Private */,
       8,    0,  206,    2, 0x08,    7 /* Private */,
       9,    0,  207,    2, 0x08,    8 /* Private */,
      10,    0,  208,    2, 0x08,    9 /* Private */,
      11,    0,  209,    2, 0x08,   10 /* Private */,
      12,    0,  210,    2, 0x08,   11 /* Private */,
      13,    0,  211,    2, 0x08,   12 /* Private */,
      14,    0,  212,    2, 0x08,   13 /* Private */,
      15,    0,  213,    2, 0x08,   14 /* Private */,
      16,    0,  214,    2, 0x08,   15 /* Private */,
      17,    0,  215,    2, 0x08,   16 /* Private */,
      18,    0,  216,    2, 0x08,   17 /* Private */,
      19,    0,  217,    2, 0x08,   18 /* Private */,
      20,    0,  218,    2, 0x08,   19 /* Private */,
      21,    1,  219,    2, 0x08,   20 /* Private */,
      23,    1,  222,    2, 0x08,   22 /* Private */,
      25,    0,  225,    2, 0x08,   24 /* Private */,
      26,    0,  226,    2, 0x08,   25 /* Private */,
      27,    0,  227,    2, 0x08,   26 /* Private */,
      28,    0,  228,    2, 0x08,   27 /* Private */,
      29,    0,  229,    2, 0x08,   28 /* Private */,
      30,    0,  230,    2, 0x08,   29 /* Private */,
      31,    0,  231,    2, 0x08,   30 /* Private */,
      32,    0,  232,    2, 0x08,   31 /* Private */,
      33,    0,  233,    2, 0x08,   32 /* Private */,
      34,    0,  234,    2, 0x08,   33 /* Private */,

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
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   22,
    QMetaType::Void, QMetaType::QString,   24,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_CLASSMainWindowENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSMainWindowENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSMainWindowENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MainWindow, std::true_type>,
        // method 'on_pushButton_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_5_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_6_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_7_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_8_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_pushButton_9_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddVehiculeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onUpdateVehiculeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDeleteVehiculeClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSendEmailClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onStatsClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onExportPDFClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onChatbotClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSaveVehiculeForm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCancelForm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onApplySearch'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onApplySort'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onBackToVehiculeList'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onChatSendClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onChatResponseReceived'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onChatErrorOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onAddMissionClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onUpdateMissionClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDeleteMissionClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSaveMissionForm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCancelMissionForm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCloseMissionForm'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_btnSearchMission_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_btnApplySortGroup_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'on_btnEstimerFin_clicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onMissionStatsClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_pushButton_clicked(); break;
        case 1: _t->on_pushButton_5_clicked(); break;
        case 2: _t->on_pushButton_6_clicked(); break;
        case 3: _t->on_pushButton_7_clicked(); break;
        case 4: _t->on_pushButton_8_clicked(); break;
        case 5: _t->on_pushButton_9_clicked(); break;
        case 6: _t->onAddVehiculeClicked(); break;
        case 7: _t->onUpdateVehiculeClicked(); break;
        case 8: _t->onDeleteVehiculeClicked(); break;
        case 9: _t->onSendEmailClicked(); break;
        case 10: _t->onStatsClicked(); break;
        case 11: _t->onExportPDFClicked(); break;
        case 12: _t->onChatbotClicked(); break;
        case 13: _t->onSaveVehiculeForm(); break;
        case 14: _t->onCancelForm(); break;
        case 15: _t->onApplySearch(); break;
        case 16: _t->onApplySort(); break;
        case 17: _t->onBackToVehiculeList(); break;
        case 18: _t->onChatSendClicked(); break;
        case 19: _t->onChatResponseReceived((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 20: _t->onChatErrorOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 21: _t->onAddMissionClicked(); break;
        case 22: _t->onUpdateMissionClicked(); break;
        case 23: _t->onDeleteMissionClicked(); break;
        case 24: _t->onSaveMissionForm(); break;
        case 25: _t->onCancelMissionForm(); break;
        case 26: _t->onCloseMissionForm(); break;
        case 27: _t->on_btnSearchMission_clicked(); break;
        case 28: _t->on_btnApplySortGroup_clicked(); break;
        case 29: _t->on_btnEstimerFin_clicked(); break;
        case 30: _t->onMissionStatsClicked(); break;
        default: ;
        }
    }
}

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSMainWindowENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 31)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 31;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 31)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 31;
    }
    return _id;
}
QT_WARNING_POP
