# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 10. Solucionario Comentado
# Sección: Retos de Python
# Listado 10.12 (repositorio: introduccion-computacion-paralela)

# r12_matrices_numpy.py - Reto 12: multiplicacion de matrices en Python puro
# con Pool frente a NumPy (si esta instalado; es opcional y gratuito)
import random
import time
from multiprocessing import Pool, cpu_count

B = None


def iniciar(b):
    global B
    B = b


def filas(bloque):
    n = len(B)
    out = []
    for fila in bloque:
        c = [0.0] * n
        for k, a in enumerate(fila):
            bk = B[k]
            for j in range(n):
                c[j] += a * bk[j]
        out.append(c)
    return out


if __name__ == "__main__":
    n, p = 300, cpu_count()
    rng = random.Random(0)
    A = [[rng.random() for _ in range(n)] for _ in range(n)]
    Bm = [[rng.random() for _ in range(n)] for _ in range(n)]
    t0 = time.perf_counter()
    with Pool(p, initializer=iniciar, initargs=(Bm,)) as pool:
        bloques = [A[n * k // p: n * (k + 1) // p] for k in range(p)]
        C = [f for parte in pool.map(filas, bloques) for f in parte]
    print(f"Python puro + Pool({p}): {time.perf_counter() - t0:.3f} s")
    try:
        import numpy as np
        An, Bn = np.array(A), np.array(Bm)
        t0 = time.perf_counter()
        Cn = An @ Bn
        print(f"NumPy (A @ B):        {time.perf_counter() - t0:.4f} s, "
              f"diferencia maxima {np.abs(Cn - np.array(C)).max():.1e}")
    except ImportError:
        print("NumPy no esta instalado (pip install numpy para comparar)")
