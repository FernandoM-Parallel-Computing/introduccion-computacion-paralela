# Apéndice. Guía de Instalación y Configuración de Entornos

Proyectos de ejemplo para CLion 2026.1 (OpenMP y MPI, con su CMakeLists.txt) y el programa de verificación del entorno de Python.

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado A.2 | A.3.2. Proyecto de OpenMP | [`CMakeLists.txt`](clion_openmp/CMakeLists.txt) | CMakeLists.txt para un proyecto de OpenMP en CLion (el nombre OpenMP debe coincidir con el del proyecto) |
| Listado A.3 | A.3.3. Proyecto de MPI | [`CMakeLists.txt`](clion_mpi/CMakeLists.txt) | CMakeLists.txt para un proyecto de MPI en CLion (para C++, MPI::MPI_C se sustituye por MPI::MPI_CXX) |
| Listado A.4 | A.4. Verificación de la instalación | [`verificar_entorno.py`](verificar_entorno.py) | Programa de verificación del entorno de Python: comprueba la versión, el número de núcleos, la creación de procesos y la presencia opcional de NumPy |

## Cómo compilar y ejecutar

**verificar_entorno.py**
```
python verificar_entorno.py   (python3 en Linux)
```
