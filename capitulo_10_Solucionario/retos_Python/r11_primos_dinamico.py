# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 10. Solucionario Comentado
# Sección: Retos de Python
# Listado 10.11 (repositorio: introduccion-computacion-paralela)

# r11_primos_dinamico.py - Reto 11: recuento de primos por intervalos con
# reparto dinamico (imap_unordered) y progreso en pantalla
import time
from multiprocessing import Pool, cpu_count


def contar_primos(intervalo):
    ini, fin = intervalo
    total = 0
    for n in range(max(ini, 2), fin):
        if n % 2 == 0 and n != 2:
            continue
        d = 3
        while d * d <= n and n % d:
            d += 2
        total += d * d > n
    return total


if __name__ == "__main__":
    LIMITE, BLOQUE = 3_000_000, 100_000
    intervalos = [(i, min(i + BLOQUE, LIMITE))
                  for i in range(0, LIMITE, BLOQUE)]
    t0, total = time.perf_counter(), 0
    with Pool(cpu_count()) as pool:
        resultados = pool.imap_unordered(contar_primos, intervalos)
        for k, parcial in enumerate(resultados, 1):
            total += parcial
            print(f"\rProgreso: {100 * k // len(intervalos):3d} %", end="")
    print(f"\nPrimos < {LIMITE}: {total} en {time.perf_counter() - t0:.2f} s")
