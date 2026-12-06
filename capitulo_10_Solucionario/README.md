# Capítulo 10. Solucionario Comentado

Soluciones completas de los retos R1–R15 propuestos en el Capítulo 9 y comentados en el Capítulo 10.

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 10.1 | Retos de MPI | [`r1_prefijo_mpi.c`](retos_MPI/r1_prefijo_mpi.c) | Reto R1: suma prefija distribuida con prefijo local y MPI_Exscan |
| Listado 10.2 | Retos de MPI | [`r2_parimpar_mpi.c`](retos_MPI/r2_parimpar_mpi.c) | Reto R2: ordenación distribuida por transposición par-impar con mezcla y división de bloques |
| Listado 10.3 | Retos de MPI | [`r3_cannon_mpi.c`](retos_MPI/r3_cannon_mpi.c) | Reto R3: multiplicación de matrices con el algoritmo de Cannon en una malla de procesos q × q |
| Listado 10.4 | Retos de MPI | [`r4_histograma_mpi.c`](retos_MPI/r4_histograma_mpi.c) | Reto R4: histograma distribuido con difusión de parámetros y reducción de vectores |
| Listado 10.5 | Retos de OpenMP | [`r5_prefijo_omp.c`](retos_OpenMP/r5_prefijo_omp.c) | Reto R5: suma prefija paralela en dos pasadas con OpenMP |
| Listado 10.6 | Retos de OpenMP | [`r6_vida_omp.c`](retos_OpenMP/r6_vida_omp.c) | Reto R6: juego de la vida de Conway paralelizado por filas con OpenMP |
| Listado 10.7 | Retos de OpenMP | [`r7_criba_omp.c`](retos_OpenMP/r7_criba_omp.c) | Reto R7: criba de Eratóstenes segmentada y paralela con OpenMP |
| Listado 10.8 | Retos de OpenMP | [`r8_maximo_omp.c`](retos_OpenMP/r8_maximo_omp.c) | Reto R8: máximo de un vector y su posición con variables privadas y una sección crítica |
| Listado 10.9 | Retos de Python | [`r9_buscar_hilos.py`](retos_Python/r9_buscar_hilos.py) | Reto R9: búsqueda de una palabra en 200 ficheros con un grupo de hilos |
| Listado 10.10 | Retos de Python | [`r10_vida_pool.py`](retos_Python/r10_vida_pool.py) | Reto R10: juego de la vida por franjas con un grupo de procesos y filas de halo |
| Listado 10.11 | Retos de Python | [`r11_primos_dinamico.py`](retos_Python/r11_primos_dinamico.py) | Reto R11: recuento de primos con imap_unordered y barra de progreso |
| Listado 10.12 | Retos de Python | [`r12_matrices_numpy.py`](retos_Python/r12_matrices_numpy.py) | Reto R12: multiplicación de matrices en Python puro con Pool y con NumPy |
| Listado 10.13 | Retos de CUDA | [`r13_histograma_cuda.cu`](retos_CUDA/r13_histograma_cuda.cu) | Reto R13: histograma de 256 clases con atómicas en memoria global y con histogramas locales en memoria compartida |
| Listado 10.14 | Retos de CUDA | [`r14_vida_cuda.cu`](retos_CUDA/r14_vida_cuda.cu) | Reto R14: juego de la vida con un hilo por célula, dos rejillas e intercambio de punteros |
| Listado 10.15 | Retos de CUDA | [`r15_pi_cuda.cu`](retos_CUDA/r15_pi_cuda.cu) | Reto R15: estimación de π por Monte Carlo con un generador por hilo y reducción por bloques |

## Cómo compilar y ejecutar

**r1_prefijo_mpi.c**
```
Linux / macOS: mpicc -O2 r1_prefijo_mpi.c -o r1_prefijo_mpi && mpiexec -n 4 ./r1_prefijo_mpi
Windows (MinGW + MS-MPI): gcc r1_prefijo_mpi.c -o r1_prefijo_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 r1_prefijo_mpi.exe
```

**r2_parimpar_mpi.c**
```
Linux / macOS: mpicc -O2 r2_parimpar_mpi.c -o r2_parimpar_mpi && mpiexec -n 4 ./r2_parimpar_mpi
Windows (MinGW + MS-MPI): gcc r2_parimpar_mpi.c -o r2_parimpar_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 r2_parimpar_mpi.exe
```

**r3_cannon_mpi.c**
```
Linux / macOS: mpicc -O2 r3_cannon_mpi.c -o r3_cannon_mpi -lm && mpiexec -n 4 ./r3_cannon_mpi
Windows (MinGW + MS-MPI): gcc r3_cannon_mpi.c -o r3_cannon_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 r3_cannon_mpi.exe
```

**r4_histograma_mpi.c**
```
Linux / macOS: mpicc -O2 r4_histograma_mpi.c -o r4_histograma_mpi && mpiexec -n 4 ./r4_histograma_mpi
Windows (MinGW + MS-MPI): gcc r4_histograma_mpi.c -o r4_histograma_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 r4_histograma_mpi.exe
```

**r5_prefijo_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp r5_prefijo_omp.c -o r5_prefijo_omp && ./r5_prefijo_omp
Visual Studio (consola): cl /O2 /openmp:llvm r5_prefijo_omp.c && r5_prefijo_omp.exe
```

**r6_vida_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp r6_vida_omp.c -o r6_vida_omp && ./r6_vida_omp
Visual Studio (consola): cl /O2 /openmp:llvm r6_vida_omp.c && r6_vida_omp.exe
```

**r7_criba_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp r7_criba_omp.c -o r7_criba_omp -lm && ./r7_criba_omp
Visual Studio (consola): cl /O2 /openmp:llvm r7_criba_omp.c && r7_criba_omp.exe
```

**r8_maximo_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp r8_maximo_omp.c -o r8_maximo_omp -lm && ./r8_maximo_omp
Visual Studio (consola): cl /O2 /openmp:llvm r8_maximo_omp.c && r8_maximo_omp.exe
```

**r9_buscar_hilos.py**
```
python r9_buscar_hilos.py   (python3 en Linux)
```

**r10_vida_pool.py**
```
python r10_vida_pool.py   (python3 en Linux)
```

**r11_primos_dinamico.py**
```
python r11_primos_dinamico.py   (python3 en Linux)
```

**r12_matrices_numpy.py**
```
python r12_matrices_numpy.py   (python3 en Linux)
```

**r13_histograma_cuda.cu**
```
Google Colab (GPU T4): celda %%writefile r13_histograma_cuda.cu y después !nvcc -arch=sm_75 r13_histograma_cuda.cu -o r13_histograma_cuda && ./r13_histograma_cuda
```

**r14_vida_cuda.cu**
```
Google Colab (GPU T4): celda %%writefile r14_vida_cuda.cu y después !nvcc -arch=sm_75 r14_vida_cuda.cu -o r14_vida_cuda && ./r14_vida_cuda
```

**r15_pi_cuda.cu**
```
Google Colab (GPU T4): celda %%writefile r15_pi_cuda.cu y después !nvcc -arch=sm_75 r15_pi_cuda.cu -o r15_pi_cuda && ./r15_pi_cuda
```

> Las órdenes de Windows son para el símbolo del sistema (cmd). Con Visual Studio, ver la Sección 4.2.2 del libro; con CLion, la Sección A.3.3 del Apéndice. En Open MPI, si se piden más procesos que núcleos, añadir `--oversubscribe`.
