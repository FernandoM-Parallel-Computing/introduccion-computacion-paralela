# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 8. Prácticas de Computación Paralela
# Sección: 8.4.2. Práctica 12: Patrón map-reduce para contar palabras
# Listado 8.12 (repositorio: introduccion-computacion-paralela)

# p12_contar_palabras.py - Practica 12: patron map-reduce con Pool.
# Cuenta la frecuencia de palabras de un corpus generado por el programa.
import random
import time
from collections import Counter
from multiprocessing import Pool, cpu_count

VOCABULARIO = ("datos proceso hilo nucleo memoria mensaje red cache tarea "
               "bloque matriz vector reduccion barrera cola").split()


def generar_documento(semilla, palabras=200_000):
    rng = random.Random(semilla)
    return " ".join(rng.choices(VOCABULARIO, k=palabras))


def contar(documento):                       # fase map: cuenta parcial
    return Counter(documento.split())


if __name__ == "__main__":
    documentos = [generar_documento(s) for s in range(32)]
    t0 = time.perf_counter()
    total_sec = Counter()
    for d in documentos:
        total_sec.update(contar(d))
    t_sec = time.perf_counter() - t0

    t0 = time.perf_counter()
    with Pool(cpu_count()) as pool:
        parciales = pool.map(contar, documentos)   # map en paralelo
    total_par = Counter()
    for c in parciales:                           # fase reduce
        total_par.update(c)
    t_par = time.perf_counter() - t0

    print("Iguales:", total_sec == total_par)
    print("Mas frecuentes:", total_par.most_common(3))
    print(f"Secuencial {t_sec:.2f} s, Pool({cpu_count()}) {t_par:.2f} s, "
          f"aceleracion {t_sec / t_par:.2f}")
