# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 7. Programación de GPU con CUDA
# Sección: 7.7. CUDA desde Python: CuPy y Numba
# Listado 7.8 (repositorio: introduccion-computacion-paralela)

"""cupy_saxpy.py - CUDA desde Python con CuPy: arrays en la GPU con la
misma sintaxis que NumPy (ejecutar en Colab con un entorno de GPU)."""
import time
import numpy as np
import cupy as cp

n = 1 << 24
x_cpu = np.random.default_rng(1).random(n, dtype=np.float32)
y_cpu = np.ones(n, dtype=np.float32)

t0 = time.perf_counter()                   # NumPy en la CPU
r_cpu = 3.0 * x_cpu + y_cpu
t_cpu = time.perf_counter() - t0

x = cp.asarray(x_cpu)                      # copia CPU -> GPU
y = cp.asarray(y_cpu)
r = 3.0 * x + y                            # calentamiento (compila kernels)
cp.cuda.Device().synchronize()
t0 = time.perf_counter()
r = 3.0 * x + y                            # se ejecuta en la GPU
cp.cuda.Device().synchronize()             # esperar a que termine
t_gpu = time.perf_counter() - t0

r_vuelta = cp.asnumpy(r)                   # copia GPU -> CPU
print(f"NumPy (CPU): {t_cpu * 1e3:7.2f} ms")
print(f"CuPy (GPU):  {t_gpu * 1e3:7.2f} ms")
print("Resultados iguales:", np.allclose(r_cpu, r_vuelta))
print("Suma en la GPU:", float(r.sum()))   # las reducciones tambien
