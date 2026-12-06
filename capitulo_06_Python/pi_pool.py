# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.6.1. Cálculo de π por Monte Carlo con un grupo de procesos
# Listado 6.8 (repositorio: introduccion-computacion-paralela)

# pi_pool.py - Estimacion de pi por Monte Carlo con un Pool de procesos
import random
import time
from multiprocessing import Pool, cpu_count


def puntos_dentro(args):
    """Genera n puntos con un generador propio y cuenta los del circulo."""
    n, semilla = args
    rng = random.Random(semilla)              # generador privado del proceso
    dentro = 0
    for _ in range(n):
        x, y = rng.random(), rng.random()
        if x * x + y * y <= 1.0:
            dentro += 1
    return dentro


if __name__ == "__main__":
    N = 8_000_000
    p = cpu_count()
    trozos = [(N // p, 1000 + k) for k in range(p)]   # semilla distinta
    t0 = time.perf_counter()
    with Pool(p) as pool:
        total = sum(pool.map(puntos_dentro, trozos))
    pi = 4.0 * total / (N // p * p)
    print(f"pi ~ {pi:.5f} con {p} procesos en {time.perf_counter() - t0:.2f} s")
