# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 10. Solucionario Comentado
# Sección: Retos de Python
# Listado 10.10 (repositorio: introduccion-computacion-paralela)

# r10_vida_pool.py - Reto 10: juego de la vida por franjas con Pool.
# Cada trabajador recibe su franja y las filas vecinas (halo).
import random
import time
from multiprocessing import Pool, cpu_count

N, GEN = 200, 50


def franja(args):
    """Calcula la nueva generacion de las filas [ini, fin) con su halo."""
    filas, ini, fin = args                   # filas = [ini-1, ..., fin]
    nueva = []
    for i in range(1, fin - ini + 1):
        arriba, fila, abajo = filas[i - 1], filas[i], filas[i + 1]
        res = []
        for j in range(N):
            iz, de = j - 1, (j + 1) % N      # bordes laterales toroidales
            v = (arriba[iz] + arriba[j] + arriba[de] + fila[iz] + fila[de]
                 + abajo[iz] + abajo[j] + abajo[de])
            res.append(1 if v == 3 or (fila[j] and v == 2) else 0)
        nueva.append(res)
    return nueva


def paso(rejilla, pool, p):
    trozos = []
    for k in range(p):
        ini, fin = N * k // p, N * (k + 1) // p
        filas = [rejilla[(i + N) % N] for i in range(ini - 1, fin + 1)]
        trozos.append((filas, ini, fin))
    return [fila for parte in pool.map(franja, trozos) for fila in parte]


if __name__ == "__main__":
    rng = random.Random(3)
    rejilla = [[1 if rng.random() < 0.25 else 0 for _ in range(N)]
               for _ in range(N)]
    p = cpu_count()
    t0 = time.perf_counter()
    with Pool(p) as pool:
        for _ in range(GEN):
            rejilla = paso(rejilla, pool, p)
    vivas = sum(map(sum, rejilla))
    t = time.perf_counter() - t0
    print(f"{p} procesos: {GEN} generaciones en {t:.2f} s, "
          f"{vivas} celulas vivas")
