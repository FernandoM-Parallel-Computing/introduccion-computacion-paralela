# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 8. Prácticas de Computación Paralela
# Sección: 8.4.3. Práctica 13: Monte Carlo en varias dimensiones
# Listado 8.13 (repositorio: introduccion-computacion-paralela)

# p13_hiperesfera.py - Practica 13: volumen de una hiperesfera por Monte
# Carlo en d dimensiones con ProcessPoolExecutor y analisis del error
import math
import random
import time
from concurrent.futures import ProcessPoolExecutor


def muestras_dentro(args):
    n, d, semilla = args
    rng = random.Random(semilla)
    dentro = 0
    for _ in range(n):
        if sum(rng.uniform(-1, 1) ** 2 for _ in range(d)) <= 1.0:
            dentro += 1
    return dentro


def volumen_exacto(d):                      # V_d = pi^(d/2) / Gamma(d/2 + 1)
    return math.pi ** (d / 2) / math.gamma(d / 2 + 1)


if __name__ == "__main__":
    d, procesos = 5, 4
    print(f"d = {d}, volumen exacto = {volumen_exacto(d):.5f}")
    for N in (10_000, 100_000, 1_000_000):
        trozos = [(N // procesos, d, 100 * N + k) for k in range(procesos)]
        t0 = time.perf_counter()
        with ProcessPoolExecutor(procesos) as ex:
            dentro = sum(ex.map(muestras_dentro, trozos))
        v = 2 ** d * dentro / N                   # fraccion * volumen del cubo
        err = abs(v - volumen_exacto(d))
        print(f"N = {N:>9,}: V ~ {v:.5f}  error = {err:.5f}  "
              f"({time.perf_counter() - t0:.2f} s)")
