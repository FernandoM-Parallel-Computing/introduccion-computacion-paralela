# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 7. Programación de GPU con CUDA
# Sección: 7.7. CUDA desde Python: CuPy y Numba
# Listado 7.9 (repositorio: introduccion-computacion-paralela)

"""numba_saxpy.py - Un kernel CUDA escrito en Python con Numba. En Colab,
si es necesario, instala antes el soporte de CUDA: !pip install numba-cuda"""
import numpy as np
from numba import cuda


@cuda.jit                                  # se compila para la GPU
def saxpy(a, x, y):
    i = cuda.grid(1)                       # blockIdx.x*blockDim.x+threadIdx.x
    if i < x.size:
        y[i] = a * x[i] + y[i]


n = 1 << 24
d_x = cuda.to_device(np.ones(n, dtype=np.float32))      # CPU -> GPU
d_y = cuda.to_device(np.full(n, 2.0, dtype=np.float32))
hilos = 256
bloques = (n + hilos - 1) // hilos
saxpy[bloques, hilos](np.float32(3.0), d_x, d_y)        # <<<bloques, hilos>>>
cuda.synchronize()
y = d_y.copy_to_host()                                   # GPU -> CPU
print(f"{bloques} bloques de {hilos} hilos; y[0] = {y[0]}, "
      f"todos iguales a 5: {bool(np.all(y == 5.0))}")
