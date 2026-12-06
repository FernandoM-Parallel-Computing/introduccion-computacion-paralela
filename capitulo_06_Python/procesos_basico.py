# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.2.1. Creación de procesos con Process
# Listado 6.2 (repositorio: introduccion-computacion-paralela)

# procesos_basico.py - Creacion explicita de procesos con Process
import os
import multiprocessing as mp


def saludar(nombre, repeticiones):
    for i in range(repeticiones):
        print(f"[{nombre}] PID {os.getpid()} (padre {os.getppid()}): "
              f"mensaje {i}")


if __name__ == "__main__":          # imprescindible en Windows (metodo spawn)
    print(f"Proceso principal: PID {os.getpid()}")
    procesos = [mp.Process(target=saludar, args=(f"P{k}", 2)) for k in range(3)]
    for p in procesos:
        p.start()                   # crea el proceso hijo y lo lanza
    for p in procesos:
        p.join()                    # espera a que termine
    print("Todos los procesos han terminado")
