# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 10. Solucionario Comentado
# Sección: Retos de Python
# Listado 10.9 (repositorio: introduccion-computacion-paralela)

# r9_buscar_hilos.py - Reto 9: busqueda de una palabra en muchos ficheros
# con un grupo de hilos (tarea limitada por la E/S del disco)
import os
import random
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

PALABRAS = "nucleo hilo proceso mensaje cache memoria red tarea".split()


def crear_ficheros(carpeta, n=200, lineas=2000):
    rng = random.Random(1)
    for k in range(n):
        with open(os.path.join(carpeta, f"f{k:03d}.txt"), "w") as f:
            for _ in range(lineas):
                f.write(" ".join(rng.choices(PALABRAS, k=10)) + "\n")
        if k % 50 == 0:                  # algunos ficheros contienen la clave
            with open(os.path.join(carpeta, f"f{k:03d}.txt"), "a") as f:
                f.write("aqui aparece la palabra paralelismo\n")


def buscar(ruta, palabra="paralelismo"):
    with open(ruta) as f:
        for num, linea in enumerate(f, 1):
            if palabra in linea:
                return os.path.basename(ruta), num
    return None


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as carpeta:
        crear_ficheros(carpeta)
        rutas = sorted(os.path.join(carpeta, x) for x in os.listdir(carpeta))
        t0 = time.perf_counter()
        sec = [r for r in map(buscar, rutas) if r]
        t_sec = time.perf_counter() - t0
        t0 = time.perf_counter()
        with ThreadPoolExecutor(max_workers=8) as ex:
            par = [r for r in ex.map(buscar, rutas) if r]
        t_par = time.perf_counter() - t0
    print("Encontrada en:", par, "| iguales:", sec == par)
    print(f"Secuencial {t_sec:.3f} s, 8 hilos {t_par:.3f} s")
