cmake_minimum_required(VERSION 3.16)
project(SistemaBateriaPatrones LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(DOMINIO_FUENTES
    Bateria.cpp
    Comando.cpp
    ModoEnergiaStrategy.cpp
    PanelControl.cpp
    Usuario.cpp
)

add_executable(bateria_consola
    main.cpp
    ${DOMINIO_FUENTES}
)

find_package(Qt6 COMPONENTS Widgets QUIET)
if(Qt6Widgets_FOUND)
    add_executable(bateria_gui
        gui_main.cpp
        VentanaBateria.cpp
        VentanaBateria.h
        ${DOMINIO_FUENTES}
    )
    target_link_libraries(bateria_gui PRIVATE Qt6::Widgets)
endif()
