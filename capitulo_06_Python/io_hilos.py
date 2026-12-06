# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.5. Criterios de selección: tareas intensivas de CPU frente
#   a operaciones de E/S
# Listado 6.7 (repositorio: introduccion-computacion-paralela)

# io_hilos.py - Tareas limitadas por E/S: los hilos si aceleran
import time
from concurrent.futures import ThreadPoolExecutor


def descargar(recurso):
    """Simula una descarga: el hilo espera 0,5 s sin usar la CPU."""
    time.sleep(0.5)                  # durante la espera se libera el GIL
    return f"{recurso}: {len(recurso) * 1024} bytes"


if __name__ == "__main__":
    recursos = [f"fichero_{k:02d}.dat" for k in range(8)]

    t0 = time.perf_counter()
    for r in recursos:
        descargar(r)
    print(f"Secuencial:   {time.perf_counter() - t0:.2f} s")

    t0 = time.perf_counter()
    with ThreadPoolExecutor(max_workers=8) as ex:
        resultados = list(ex.map(descargar, recursos))
    print(f"Con 8 hilos:  {time.perf_counter() - t0:.2f} s")
    print(resultados[0])
