# Capítulo 8. Prácticas de Computación Paralela

Las veinte prácticas del Capítulo 8, organizadas en cuatro bloques. Las de CUDA (bloque D) están también en el cuaderno de Colab: [![Abrir en Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/FernandoM-Parallel-Computing/introduccion-computacion-paralela/blob/main/colab/Practicas_CUDA_Colab.ipynb)

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 8.1 | 8.2.1. Práctica 1: Comunicación punto a punto y medida de latencia y ancho de banda | [`p1_pingpong.c`](bloque_A_MPI/p1_pingpong.c) | Práctica 1: medida de la latencia y del ancho de banda mediante un ping-pong entre dos procesos |
| Listado 8.2 | 8.2.2. Práctica 2: Operaciones con matrices en memoria distribuida | [`p2_matrices.c`](bloque_A_MPI/p2_matrices.c) | Práctica 2: suma de matrices, traza y norma de Frobenius con reparto irregular de filas |
| Listado 8.3 | 8.2.3. Práctica 3: Multiplicación paralela de matrices densas y análisis de rendimiento | [`p3_matmul_bench.c`](bloque_A_MPI/p3_matmul_bench.c) | Práctica 3: multiplicación de matrices con medida separada de cálculo y comunicación |
| Listado 8.4 | 8.2.4. Práctica 4: Esquema maestro-trabajador con reparto dinámico | [`p4_maestro_trabajador.c`](bloque_A_MPI/p4_maestro_trabajador.c) | Práctica 4: recuento de primos con un esquema maestro-trabajador y asignación dinámica de intervalos |
| Listado 8.5 | 8.2.5. Práctica 5: Ecuación del calor con intercambio de fronteras | [`p5_calor.c`](bloque_A_MPI/p5_calor.c) | Práctica 5: ecuación del calor en una dimensión con el método de Jacobi, intercambio de fronteras y convergencia global |
| Listado 8.6 | 8.3.1. Práctica 6: Regiones paralelas, alcance de variables y condiciones de carrera | [`p6_estadisticas.c`](bloque_B_OpenMP/p6_estadisticas.c) | Práctica 6: media, máximo e histograma de un vector con reduction, critical y atomic |
| Listado 8.7 | 8.3.2. Práctica 7: Integración numérica y curva de aceleración | [`p7_pi_escalado.c`](bloque_B_OpenMP/p7_pi_escalado.c) | Práctica 7: tabla de aceleración y eficiencia del cálculo de π con un número creciente de hilos |
| Listado 8.8 | 8.3.3. Práctica 8: Multiplicación de matrices, localidad de caché y escalado | [`p8_matmul_orden.c`](bloque_B_OpenMP/p8_matmul_orden.c) | Práctica 8: comparación de los órdenes de bucle i-j-k e i-k-j con distinto número de hilos |
| Listado 8.9 | 8.3.4. Práctica 9: Planificación de bucles irregulares con el conjunto de Mandelbrot | [`p9_mandelbrot.c`](bloque_B_OpenMP/p9_mandelbrot.c) | Práctica 9: conjunto de Mandelbrot con cuatro planificaciones distintas y escritura de la imagen en formato PGM |
| Listado 8.10 | 8.3.5. Práctica 10: Paralelismo recursivo con tareas: quicksort | [`p10_quicksort.c`](bloque_B_OpenMP/p10_quicksort.c) | Práctica 10: quicksort paralelo con tareas OpenMP y verificación del resultado |
| Listado 8.11 | 8.4.1. Práctica 11: Hilos frente a procesos y el GIL | [`p11_hilos_procesos.py`](bloque_C_Python/p11_hilos_procesos.py) | Práctica 11: tareas limitadas por la CPU y por la E/S ejecutadas secuencialmente, con hilos y con procesos |
| Listado 8.12 | 8.4.2. Práctica 12: Patrón map-reduce para contar palabras | [`p12_contar_palabras.py`](bloque_C_Python/p12_contar_palabras.py) | Práctica 12: recuento de palabras con el patrón map-reduce y un grupo de procesos |
| Listado 8.13 | 8.4.3. Práctica 13: Monte Carlo en varias dimensiones | [`p13_hiperesfera.py`](bloque_C_Python/p13_hiperesfera.py) | Práctica 13: volumen de la hiperesfera de dimensión 5 por Monte Carlo con un grupo de procesos |
| Listado 8.14 | 8.4.4. Práctica 14: Cauce productor-consumidor de tres etapas | [`p14_pipeline.py`](bloque_C_Python/p14_pipeline.py) | Práctica 14: cauce de tres etapas (generar, filtrar y acumular) con procesos y colas acotadas |
| Listado 8.15 | 8.4.5. Práctica 15: Reparto estático y dinámico con Mandelbrot en Python | [`p15_mandelbrot.py`](bloque_C_Python/p15_mandelbrot.py) | Práctica 15: conjunto de Mandelbrot en Python con reparto estático y dinámico de filas |
| Listado 8.16 | 8.5.1. Práctica 16: Primer kernel y coste de las copias | [`p16_copias.cu`](bloque_D_CUDA/p16_copias.cu) | Práctica 16: suma de vectores con medida separada de las copias y del kernel para tamaños crecientes |
| Listado 8.17 | 8.5.2. Práctica 17: SAXPY, ancho de banda efectivo y tamaño de bloque | [`p17_saxpy_bloques.cu`](bloque_D_CUDA/p17_saxpy_bloques.cu) | Práctica 17: SAXPY con distintos tamaños de bloque y cálculo del ancho de banda efectivo y teórico |
| Listado 8.18 | 8.5.3. Práctica 18: Reducción paralela, de las atómicas a la memoria compartida | [`p18_reduccion.cu`](bloque_D_CUDA/p18_reduccion.cu) | Práctica 18: suma de un vector con operaciones atómicas, con reducción en memoria compartida y con acumulación previa en registros |
| Listado 8.19 | 8.5.4. Práctica 19: Producto de matrices con tiling | [`p19_matmul_tiling.cu`](bloque_D_CUDA/p19_matmul_tiling.cu) | Práctica 19: producto de matrices ingenuo y por bloques para varios tamaños, con rendimiento en GFLOP/s |
| Listado 8.20 | 8.5.5. Práctica 20: El conjunto de Mandelbrot en la GPU | [`p20_mandelbrot.cu`](bloque_D_CUDA/p20_mandelbrot.cu) | Práctica 20: conjunto de Mandelbrot en la GPU en simple y doble precisión, con comparación con la CPU |

## Cómo compilar y ejecutar

**p1_pingpong.c**
```
Linux / macOS: mpicc -O2 p1_pingpong.c -o p1_pingpong && mpiexec -n 2 ./p1_pingpong
Windows (MinGW + MS-MPI): gcc p1_pingpong.c -o p1_pingpong.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 2 p1_pingpong.exe
```

**p2_matrices.c**
```
Linux / macOS: mpicc -O2 p2_matrices.c -o p2_matrices -lm && mpiexec -n 3 ./p2_matrices
Windows (MinGW + MS-MPI): gcc p2_matrices.c -o p2_matrices.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 3 p2_matrices.exe
```

**p3_matmul_bench.c**
```
Linux / macOS: mpicc -O2 p3_matmul_bench.c -o p3_matmul_bench && mpiexec -n 4 ./p3_matmul_bench
Windows (MinGW + MS-MPI): gcc p3_matmul_bench.c -o p3_matmul_bench.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 p3_matmul_bench.exe
```

**p4_maestro_trabajador.c**
```
Linux / macOS: mpicc -O2 p4_maestro_trabajador.c -o p4_maestro_trabajador && mpiexec -n 4 ./p4_maestro_trabajador
Windows (MinGW + MS-MPI): gcc p4_maestro_trabajador.c -o p4_maestro_trabajador.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 p4_maestro_trabajador.exe
```

**p5_calor.c**
```
Linux / macOS: mpicc -O2 p5_calor.c -o p5_calor -lm && mpiexec -n 4 ./p5_calor
Windows (MinGW + MS-MPI): gcc p5_calor.c -o p5_calor.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 p5_calor.exe
```

**p6_estadisticas.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp p6_estadisticas.c -o p6_estadisticas && ./p6_estadisticas
Visual Studio (consola): cl /O2 /openmp:llvm p6_estadisticas.c && p6_estadisticas.exe
```

**p7_pi_escalado.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp p7_pi_escalado.c -o p7_pi_escalado && ./p7_pi_escalado
Visual Studio (consola): cl /O2 /openmp:llvm p7_pi_escalado.c && p7_pi_escalado.exe
```

**p8_matmul_orden.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp p8_matmul_orden.c -o p8_matmul_orden && ./p8_matmul_orden
Visual Studio (consola): cl /O2 /openmp:llvm p8_matmul_orden.c && p8_matmul_orden.exe
```

**p9_mandelbrot.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp p9_mandelbrot.c -o p9_mandelbrot && ./p9_mandelbrot
Visual Studio (consola): cl /O2 /openmp:llvm p9_mandelbrot.c && p9_mandelbrot.exe
```

**p10_quicksort.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp p10_quicksort.c -o p10_quicksort && ./p10_quicksort
Visual Studio (consola): cl /O2 /openmp:llvm p10_quicksort.c && p10_quicksort.exe
```

**p11_hilos_procesos.py**
```
python p11_hilos_procesos.py   (python3 en Linux)
```

**p12_contar_palabras.py**
```
python p12_contar_palabras.py   (python3 en Linux)
```

**p13_hiperesfera.py**
```
python p13_hiperesfera.py   (python3 en Linux)
```

**p14_pipeline.py**
```
python p14_pipeline.py   (python3 en Linux)
```

**p15_mandelbrot.py**
```
python p15_mandelbrot.py   (python3 en Linux)
```

**p16_copias.cu**
```
Google Colab (GPU T4): celda %%writefile p16_copias.cu y después !nvcc -arch=sm_75 p16_copias.cu -o p16_copias && ./p16_copias
```

**p17_saxpy_bloques.cu**
```
Google Colab (GPU T4): celda %%writefile p17_saxpy_bloques.cu y después !nvcc -arch=sm_75 p17_saxpy_bloques.cu -o p17_saxpy_bloques && ./p17_saxpy_bloques
```

**p18_reduccion.cu**
```
Google Colab (GPU T4): celda %%writefile p18_reduccion.cu y después !nvcc -arch=sm_75 p18_reduccion.cu -o p18_reduccion && ./p18_reduccion
```

**p19_matmul_tiling.cu**
```
Google Colab (GPU T4): celda %%writefile p19_matmul_tiling.cu y después !nvcc -arch=sm_75 p19_matmul_tiling.cu -o p19_matmul_tiling && ./p19_matmul_tiling
```

**p20_mandelbrot.cu**
```
Google Colab (GPU T4): celda %%writefile p20_mandelbrot.cu y después !nvcc -arch=sm_75 p20_mandelbrot.cu -o p20_mandelbrot && ./p20_mandelbrot
```

> Las órdenes de Windows son para el símbolo del sistema (cmd). Con Visual Studio, ver la Sección 4.2.2 del libro; con CLion, la Sección A.3.3 del Apéndice. En Open MPI, si se piden más procesos que núcleos, añadir `--oversubscribe`.
