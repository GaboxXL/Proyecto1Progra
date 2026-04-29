cmake_minimum_required(VERSION 3.10)
project(SistemaMantenimiento)

set(CMAKE_CXX_STANDARD 17)

add_executable(SistemaMantenimiento
        main.cpp
        Equipo.cpp
        EquipoCritico.cpp
        EquipoEstandar.cpp
        Tecnicos.cpp
        Mantenimiento.cpp
        Planificador.cpp
        Impresora.cpp
        Dia.cpp
        SistemaCentral.cpp
        Simulador.cpp
        Incidencia.h
        TiposIncidencia.cpp
)
