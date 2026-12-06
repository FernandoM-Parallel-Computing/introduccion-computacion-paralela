# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 8. Prácticas de Computación Paralela
# Sección: 8.4.5. Práctica 15: Reparto estático y dinámico con
#   Mandelbrot en Python
# Listado 8.15 (repositorio: introduccion-computacion-paralela)

# p15_mandelbrot.py - Practica 15: Mandelbrot por filas con Pool, comparando
# reparto estatico (map) y dinamico (imap_unordered) y guardando un PGM
import time
from multiprocessing import Pool, cpu_count

W, H, MAXIT = 600, 400, 500


def fila(y):
    ci = -0.4 + 1.6 * y / H                 # ventana asimetrica: carga desigual
    valores = bytearray(W)
    for x in range(W):
        cr, zr, zi, k = -2.2 + 3.2 * x / W, 0.0, 0.0, 0
        while k < MAXIT and zr * zr + zi * zi < 4.0:
            zr, zi = zr * zr - zi * zi + cr, 2.0 * zr * zi + ci
            k += 1
        valores[x] = 0 if k == MAXIT else 255 - (k * 8) % 256
    return y, bytes(valores)


if __name__ == "__main__":
    p = cpu_count()
    with Pool(p) as pool:
        t0 = time.perf_counter()
        filas = pool.map(fila, range(H), chunksize=H // p)     # estatico
        t_est = time.perf_counter() - t0
        t0 = time.perf_counter()
        # dinamico: bloques pequenos que se entregan a quien quede libre
        filas = list(pool.imap_unordered(fila, range(H), chunksize=4))
        t_din = time.perf_counter() - t0
    imagen = dict(filas)                          # y -> fila de pixeles
    with open("mandelbrot_py.pgm", "wb") as f:
        f.write(f"P5\n{W} {H}\n255\n".encode())
        for y in range(H):
            f.write(imagen[y])
    print(f"{p} procesos: estatico {t_est:.2f} s, dinamico {t_din:.2f} s")
