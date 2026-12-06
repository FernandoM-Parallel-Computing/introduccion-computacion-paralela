# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 8. Prácticas de Computación Paralela
# Sección: 8.4.4. Práctica 14: Cauce productor-consumidor de tres etapas
# Listado 8.14 (repositorio: introduccion-computacion-paralela)

# p14_pipeline.py - Practica 14: cauce de tres etapas con procesos y colas:
# generar numeros -> filtrar primos -> acumular estadisticas
import multiprocessing as mp
import time

FIN = None


def generar(salida, n):
    for x in range(2, n):
        salida.put(x)
    salida.put(FIN)


def filtrar(entrada, salida):
    while (x := entrada.get()) is not FIN:
        if all(x % d for d in range(2, int(x ** 0.5) + 1)):
            salida.put(x)
    salida.put(FIN)


def acumular(entrada, resultado):
    cuenta, suma, mayor = 0, 0, 0
    while (x := entrada.get()) is not FIN:
        cuenta, suma, mayor = cuenta + 1, suma + x, max(mayor, x)
    resultado.put((cuenta, suma, mayor))


if __name__ == "__main__":
    n = 200_000
    q1, q2, res = mp.Queue(maxsize=1000), mp.Queue(maxsize=1000), mp.Queue()
    etapas = [mp.Process(target=generar, args=(q1, n)),
              mp.Process(target=filtrar, args=(q1, q2)),
              mp.Process(target=acumular, args=(q2, res))]
    t0 = time.perf_counter()
    for e in etapas:
        e.start()
    cuenta, suma, mayor = res.get()
    for e in etapas:
        e.join()
    print(f"Primos < {n}: {cuenta}, suma {suma}, mayor {mayor} "
          f"({time.perf_counter() - t0:.2f} s)")
