/****************************************************************************
** Meta object code from reading C++ file 'classespanel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../classespanel.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'classespanel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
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
struct qt_meta_tag_ZN12ClassesPanelE_t {};
} // unnamed namespace

template <> constexpr inline auto ClassesPanel::qt_create_metaobjectdata<qt_meta_tag_ZN12ClassesPanelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ClassesPanel",
        "dataChanged",
        "",
        "addClass",
        "clearClasses",
        "populateTable",
        "ci",
        "QTableWidgetItem*",
        "text",
        "labelStyle",
        "fieldStyle",
        "spinStyle",
        "primaryBtnStyle",
        "dangerBtnStyle",
        "tableStyle"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'dataChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'addClass'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'clearClasses'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'populateTable'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'ci'
        QtMocHelpers::SlotData<QTableWidgetItem *(const QString &)>(6, 2, QMC::AccessPrivate, 0x80000000 | 7, {{
            { QMetaType::QString, 8 },
        }}),
        // Slot 'labelStyle'
        QtMocHelpers::SlotData<QString()>(9, 2, QMC::AccessPrivate, QMetaType::QString),
        // Slot 'fieldStyle'
        QtMocHelpers::SlotData<QString()>(10, 2, QMC::AccessPrivate, QMetaType::QString),
        // Slot 'spinStyle'
        QtMocHelpers::SlotData<QString()>(11, 2, QMC::AccessPrivate, QMetaType::QString),
        // Slot 'primaryBtnStyle'
        QtMocHelpers::SlotData<QString()>(12, 2, QMC::AccessPrivate, QMetaType::QString),
        // Slot 'dangerBtnStyle'
        QtMocHelpers::SlotData<QString()>(13, 2, QMC::AccessPrivate, QMetaType::QString),
        // Slot 'tableStyle'
        QtMocHelpers::SlotData<QString()>(14, 2, QMC::AccessPrivate, QMetaType::QString),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ClassesPanel, qt_meta_tag_ZN12ClassesPanelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ClassesPanel::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ClassesPanelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ClassesPanelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12ClassesPanelE_t>.metaTypes,
    nullptr
} };

void ClassesPanel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ClassesPanel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->dataChanged(); break;
        case 1: _t->addClass(); break;
        case 2: _t->clearClasses(); break;
        case 3: _t->populateTable(); break;
        case 4: { QTableWidgetItem* _r = _t->ci((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QTableWidgetItem**>(_a[0]) = std::move(_r); }  break;
        case 5: { QString _r = _t->labelStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 6: { QString _r = _t->fieldStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 7: { QString _r = _t->spinStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 8: { QString _r = _t->primaryBtnStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 9: { QString _r = _t->dangerBtnStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 10: { QString _r = _t->tableStyle();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (ClassesPanel::*)()>(_a, &ClassesPanel::dataChanged, 0))
            return;
    }
}

const QMetaObject *ClassesPanel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ClassesPanel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12ClassesPanelE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ClassesPanel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void ClassesPanel::dataChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
