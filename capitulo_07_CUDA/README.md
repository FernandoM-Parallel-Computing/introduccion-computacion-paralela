# Capítulo 7. Programación de GPU con CUDA

Programas CUDA para ejecutar en Google Colab con una GPU Tesla T4 gratuita (Apéndice, sección A.5). Todos están también en el cuaderno de Colab: [![Abrir en Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/FernandoM-Parallel-Computing/introduccion-computacion-paralela/blob/main/colab/Practicas_CUDA_Colab.ipynb)

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 7.1 | 7.3.3. El primer programa: hola desde la GPU | [`hola_cuda.cu`](hola_cuda.cu) | Primer programa CUDA: un kernel ejecutado por 8 hilos organizados en 2 bloques |
| Listado 7.3 | 7.3.4. Consulta de las características de la GPU | [`info_gpu.cu`](info_gpu.cu) | Consulta de las características principales de la GPU |
| Listado 7.4 | 7.4.1. Memoria explícita: cudaMalloc y cudaMemcpy | [`suma_vectores.cu`](suma_vectores.cu) | Suma de dos vectores de 16 millones de elementos en la GPU, con comprobación de errores y medida separada de las copias y del kernel |
| Listado 7.5 | 7.4.3. Memoria unificada | [`saxpy_unificada.cu`](saxpy_unificada.cu) | SAXPY con memoria unificada: los mismos punteros se usan en la CPU y en la GPU |
| Listado 7.6 | 7.6.1. Reducción paralela con memoria compartida | [`reduccion.cu`](reduccion.cu) | Suma de un vector con una reducción en árbol en memoria compartida por bloque y una suma final de los parciales en la CPU |
| Listado 7.7 | 7.6.2. Multiplicación de matrices ingenua y por bloques | [`matmul_cuda.cu`](matmul_cuda.cu) | Producto de matrices 1024 × 1024 en la GPU con un kernel ingenuo y otro por bloques con memoria compartida, con comprobación de los resultados |
| Listado 7.8 | 7.7. CUDA desde Python: CuPy y Numba | [`cupy_saxpy.py`](cupy_saxpy.py) | SAXPY con NumPy en la CPU y con CuPy en la GPU, con medida de tiempos y comprobación del resultado |
| Listado 7.9 | 7.7. CUDA desde Python: CuPy y Numba | [`numba_saxpy.py`](numba_saxpy.py) | Kernel SAXPY escrito en Python y compilado para la GPU con Numba |

## Cómo compilar y ejecutar

**hola_cuda.cu**
```
Google Colab (GPU T4): celda %%writefile hola_cuda.cu y después !nvcc -arch=sm_75 hola_cuda.cu -o hola_cuda && ./hola_cuda
```

**info_gpu.cu**
```
Google Colab (GPU T4): celda %%writefile info_gpu.cu y después !nvcc -arch=sm_75 info_gpu.cu -o info_gpu && ./info_gpu
```

**suma_vectores.cu**
```
Google Colab (GPU T4): celda %%writefile suma_vectores.cu y después !nvcc -arch=sm_75 suma_vectores.cu -o suma_vectores && ./suma_vectores
```

**saxpy_unificada.cu**
```
Google Colab (GPU T4): celda %%writefile saxpy_unificada.cu y después !nvcc -arch=sm_75 saxpy_unificada.cu -o saxpy_unificada && ./saxpy_unificada
```

**reduccion.cu**
```
Google Colab (GPU T4): celda %%writefile reduccion.cu y después !nvcc -arch=sm_75 reduccion.cu -o reduccion && ./reduccion
```

**matmul_cuda.cu**
```
Google Colab (GPU T4): celda %%writefile matmul_cuda.cu y después !nvcc -arch=sm_75 matmul_cuda.cu -o matmul_cuda && ./matmul_cuda
```

**cupy_saxpy.py**
```
Google Colab con GPU T4: !python cupy_saxpy.py
```

**numba_saxpy.py**
```
Google Colab con GPU T4: !python numba_saxpy.py
```
