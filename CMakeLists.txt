cmake_minimum_required(VERSION 3.16)
project(AgriTelemetryHMI VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 QUIET COMPONENTS Core Gui Qml Quick)

if(Qt6_FOUND)
    qt_add_executable(agri_hmi
        src/main.cpp
        src/TelemetryController.h
        src/TelemetryController.cpp
        resources.qrc
    )
    target_link_libraries(agri_hmi PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
    )
else()
    find_package(Qt5 REQUIRED COMPONENTS Core Gui Qml Quick)
    qt5_add_resources(QML_RESOURCES resources.qrc)
    add_executable(agri_hmi
        src/main.cpp
        src/TelemetryController.h
        src/TelemetryController.cpp
        ${QML_RESOURCES}
    )
    target_link_libraries(agri_hmi PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Qml
        Qt5::Quick
    )
endif()
