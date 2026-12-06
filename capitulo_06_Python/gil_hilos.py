# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.1.2. El bloqueo global del intérprete (GIL)
# Listado 6.1 (repositorio: introduccion-computacion-paralela)

# gil_hilos.py - Efecto del GIL: hilos frente a procesos en una tarea de CPU
import time
from concurrent.futures import ThreadPoolExecutor, ProcessPoolExecutor


def cuenta_primos(limite):
    """Tarea intensiva de CPU: cuenta los primos menores que limite."""
    total = 0
    for n in range(2, limite):
        es_primo = True
        d = 2
        while d * d <= n:
            if n % d == 0:
                es_primo = False
                break
            d += 1
        total += es_primo
    return total


def medir(nombre, ejecutor, trabajos):
    t0 = time.perf_counter()
    with ejecutor as ex:
        resultados = list(ex.map(cuenta_primos, trabajos))
    print(f"{nombre:<20} {time.perf_counter() - t0:6.2f} s  {resultados[0]}")


if __name__ == "__main__":
    trabajos = [100_000] * 4                     # cuatro tareas iguales
    t0 = time.perf_counter()
    secuencial = [cuenta_primos(x) for x in trabajos]
    t = time.perf_counter() - t0
    print(f"{'Secuencial':<20} {t:6.2f} s  {secuencial[0]}")
    medir("4 hilos", ThreadPoolExecutor(max_workers=4), trabajos)
    medir("4 procesos", ProcessPoolExecutor(max_workers=4), trabajos)
