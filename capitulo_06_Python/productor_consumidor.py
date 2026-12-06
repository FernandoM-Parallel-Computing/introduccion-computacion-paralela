# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.3.1. Colas: el patrón productor-consumidor
# Listado 6.4 (repositorio: introduccion-computacion-paralela)

# productor_consumidor.py - Comunicacion entre procesos con Queue
import time
import multiprocessing as mp

FIN = None                                   # centinela de terminacion


def productor(cola, n, consumidores):
    for i in range(1, n + 1):
        cola.put(i)                          # envia un dato a la cola
    for _ in range(consumidores):
        cola.put(FIN)                        # un centinela por consumidor


def consumidor(cola, resultados, ident):
    suma = 0
    while True:
        dato = cola.get()                    # se bloquea si la cola esta vacia
        if dato is FIN:
            break
        time.sleep(0.002)                    # simula el procesado del dato
        suma += dato * dato
    resultados.put((ident, suma))


if __name__ == "__main__":
    n, c = 600, 3
    cola, resultados = mp.Queue(), mp.Queue()
    prod = mp.Process(target=productor, args=(cola, n, c))
    cons = [mp.Process(target=consumidor, args=(cola, resultados, k))
            for k in range(c)]
    for p in [prod] + cons:
        p.start()
    parciales = [resultados.get() for _ in range(c)]   # recoger antes de join
    for p in [prod] + cons:
        p.join()
    for ident, s in sorted(parciales):
        print(f"Consumidor {ident}: suma parcial = {s}")
    total = sum(s for _, s in parciales)
    esperado = n * (n + 1) * (2 * n + 1) // 6
    print(f"Suma de cuadrados 1..{n} = {total} (esperado {esperado})")
