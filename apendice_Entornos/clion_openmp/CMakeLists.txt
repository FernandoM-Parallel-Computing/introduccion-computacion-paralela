# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Apéndice. Guía de Instalación y Configuración de Entornos
# Sección: A.3.2. Proyecto de OpenMP
# Listado A.2 (repositorio: introduccion-computacion-paralela)

cmake_minimum_required(VERSION 3.20)
project(OpenMP C)

set(CMAKE_C_STANDARD 11)

# Busca OpenMP y pasa -fopenmp al compilador y al enlazador (clave con MinGW)
find_package(OpenMP REQUIRED)
if (OpenMP_C_FOUND)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS
        "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()

add_executable(OpenMP main.c)
target_link_libraries(OpenMP PUBLIC OpenMP::OpenMP_C)
