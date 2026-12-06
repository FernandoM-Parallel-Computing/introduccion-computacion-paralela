# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 8. Prácticas de Computación Paralela
# Sección: 8.4.1. Práctica 11: Hilos frente a procesos y el GIL
# Listado 8.11 (repositorio: introduccion-computacion-paralela)

# p11_hilos_procesos.py - Practica 11: hilos frente a procesos con tareas
# de CPU y de E/S, usando la misma interfaz concurrent.futures
import time
from concurrent.futures import ThreadPoolExecutor, ProcessPoolExecutor


def tarea_cpu(n):
    """Suma de cuadrados en Python puro (limitada por la CPU)."""
    return sum(i * i for i in range(n))


def tarea_es(n):
    """Simula una espera de E/S de 0,3 s (el GIL se libera)."""
    time.sleep(0.3)
    return n


def medir(funcion, datos, ejecutor=None):
    t0 = time.perf_counter()
    if ejecutor is None:
        list(map(funcion, datos))
    else:
        with ejecutor as ex:
            list(ex.map(funcion, datos))
    return time.perf_counter() - t0


if __name__ == "__main__":
    datos = [3_000_000] * 8
    print(f"{'':12}{'secuencial':>12}{'8 hilos':>12}{'8 procesos':>12}")
    for nombre, f in (("CPU-bound", tarea_cpu), ("E/S-bound", tarea_es)):
        t_s = medir(f, datos)
        t_h = medir(f, datos, ThreadPoolExecutor(8))
        t_p = medir(f, datos, ProcessPoolExecutor(8))
        print(f"{nombre:12}{t_s:11.2f}s{t_h:11.2f}s{t_p:11.2f}s")
