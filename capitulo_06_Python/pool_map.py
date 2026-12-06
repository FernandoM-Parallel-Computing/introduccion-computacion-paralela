# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.2.3. Paralelismo de datos con Pool
# Listado 6.3 (repositorio: introduccion-computacion-paralela)

# pool_map.py - Paralelismo de datos con multiprocessing.Pool
import time
from multiprocessing import Pool, cpu_count


def es_primo(n):
    if n < 2:
        return False
    if n % 2 == 0:
        return n == 2
    d = 3
    while d * d <= n:
        if n % d == 0:
            return False
        d += 2
    return True


if __name__ == "__main__":
    numeros = range(1, 2_000_001)
    t0 = time.perf_counter()
    total_sec = sum(map(es_primo, numeros))
    t_sec = time.perf_counter() - t0

    t0 = time.perf_counter()
    with Pool(processes=cpu_count()) as pool:        # un proceso por nucleo
        total_par = sum(pool.map(es_primo, numeros, chunksize=20_000))
    t_par = time.perf_counter() - t0

    print(f"Primos hasta 2 millones: {total_sec} (secuencial), "
          f"{total_par} (Pool)")
    print(f"Secuencial: {t_sec:.2f} s   Pool({cpu_count()}): {t_par:.2f} s   "
          f"aceleracion: {t_sec / t_par:.2f}")
