# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Apéndice. Guía de Instalación y Configuración de Entornos
# Sección: A.4. Verificación de la instalación
# Listado A.4 (repositorio: introduccion-computacion-paralela)

# verificar_entorno.py - Comprueba la instalacion de Python para las practicas
import os
import platform
import sys
from concurrent.futures import ProcessPoolExecutor


def cuadrado(x):
    return x * x


if __name__ == "__main__":
    print("Python      :", sys.version.split()[0], "-", platform.system())
    print("Nucleos     :", os.cpu_count())
    with ProcessPoolExecutor() as ex:
        print("Procesos OK :", sum(ex.map(cuadrado, range(10))) == 285)
    try:
        import numpy
        print("NumPy       :", numpy.__version__, "(opcional)")
    except ImportError:
        print("NumPy       : no instalado (opcional: pip install numpy)")
