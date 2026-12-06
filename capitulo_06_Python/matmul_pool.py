# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.6.2. Multiplicación de matrices por bloques de filas
# Listado 6.9 (repositorio: introduccion-computacion-paralela)

# matmul_pool.py - Multiplicacion de matrices por bloques de filas con Pool
import time
from multiprocessing import Pool, cpu_count

B = None                                      # matriz B en cada proceso


def inicializar(matriz_b):
    global B
    B = matriz_b                              # se copia una vez por proceso


def multiplicar_filas(filas_a):
    n = len(B)
    resultado = []
    for fila in filas_a:                      # orden i-k-j, como en C
        c = [0.0] * n
        for k, a in enumerate(fila):
            bk = B[k]
            for j in range(n):
                c[j] += a * bk[j]
        resultado.append(c)
    return resultado


if __name__ == "__main__":
    n, p = 300, cpu_count()
    A = [[float(i + j) for j in range(n)] for i in range(n)]
    # B = matriz identidad, de modo que el resultado debe ser C = A
    Bm = [[1.0 if i == j else 0.0 for j in range(n)] for i in range(n)]
    t0 = time.perf_counter()
    inicializar(Bm)
    C_sec = multiplicar_filas(A)
    t_sec = time.perf_counter() - t0

    bloques = [A[k::p] for k in range(p)]     # reparto ciclico de filas
    t0 = time.perf_counter()
    with Pool(p, initializer=inicializar, initargs=(Bm,)) as pool:
        partes = pool.map(multiplicar_filas, bloques)
    C = [None] * n
    for k, parte in enumerate(partes):        # recolocar las filas
        C[k::p] = parte
    t_par = time.perf_counter() - t0
    print(f"n = {n}: correcto = {C == A == C_sec}, secuencial {t_sec:.2f} s, "
          f"Pool({p}) {t_par:.2f} s, aceleracion {t_sec / t_par:.2f}")
