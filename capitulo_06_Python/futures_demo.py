# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.4. Ejecución asíncrona de alto nivel con concurrent.futures
# Listado 6.6 (repositorio: introduccion-computacion-paralela)

# futures_demo.py - Envio asincrono de tareas con concurrent.futures
import time
from concurrent.futures import ProcessPoolExecutor, as_completed


def simular(ident, pasos):
    """Tarea de duracion variable: calcula pi con 'pasos' rectangulos."""
    h, s = 1.0 / pasos, 0.0
    for i in range(pasos):
        x = (i + 0.5) * h
        s += 4.0 / (1.0 + x * x)
    return ident, pasos, s * h


if __name__ == "__main__":
    tamanos = [3_000_000, 500_000, 2_000_000, 1_000_000]
    t0 = time.perf_counter()
    with ProcessPoolExecutor() as ex:
        futuros = [ex.submit(simular, k, n) for k, n in enumerate(tamanos)]
        for fut in as_completed(futuros):        # en orden de finalizacion
            ident, n, pi = fut.result()
            print(f"t = {time.perf_counter() - t0:5.2f} s  tarea {ident} "
                  f"({n:>9,} pasos): pi = {pi:.10f}")
