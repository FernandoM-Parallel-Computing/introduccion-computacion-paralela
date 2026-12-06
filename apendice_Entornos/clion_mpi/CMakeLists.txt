# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Apéndice. Guía de Instalación y Configuración de Entornos
# Sección: A.3.3. Proyecto de MPI
# Listado A.3 (repositorio: introduccion-computacion-paralela)

cmake_minimum_required(VERSION 3.20)
project(MPI_Examples C)

set(CMAKE_C_STANDARD 11)

find_package(MPI REQUIRED)

add_executable(MPI_Examples main.c)
target_link_libraries(MPI_Examples PUBLIC MPI::MPI_C)

