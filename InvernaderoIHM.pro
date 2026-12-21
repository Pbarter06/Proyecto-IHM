# Interfaz de supervisión de invernaderos (IHM, Tema A)
# Qt 6 · Qt Quick (QML) + C++ · proyecto qmake como en las prácticas (S1-S8)

QT += quick quickcontrols2 sql multimedia

CONFIG += c++17

SOURCES += \
    main.cpp \
    simulador.cpp \
    supervisor.cpp \
    alarmamodel.cpp \
    alarmafiltro.cpp \
    invernaderomodel.cpp \
    plantillas.cpp

HEADERS += \
    simulador.h \
    supervisor.h \
    alarmamodel.h \
    alarmafiltro.h \
    invernaderomodel.h \
    plantillas.h

RESOURCES += qml.qrc

# Archivos QML visibles en Qt Creator
OTHER_FILES += $$files(qml/*.qml, true) qml/componentes/qmldir README.md
