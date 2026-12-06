# Introducción a la Computación Paralela — Código fuente

Código de todos los ejemplos, prácticas y retos del libro **Introducción a la Computación Paralela: Fundamentos, Arquitecturas y Programación Práctica con MPI, OpenMP, Python y CUDA**, del Dr. Fernando J. Moutinho (2026).

No hace falta copiar el código del libro a mano: cada programa está aquí con el mismo nombre de fichero y con una cabecera que indica el **capítulo, la sección y el número de listado** donde aparece en el libro. Para encontrar un programa, busca en las tablas de abajo el número de listado que ves en el libro (por ejemplo, *Listado 7.6*).

## Cómo descargar el código

- **Todo el repositorio:** botón verde **Code > Download ZIP**, o `git clone https://github.com/FernandoM-Parallel-Computing/introduccion-computacion-paralela.git`.
- **Un solo programa:** abre el fichero y pulsa el botón de descarga (*Download raw file*).
- **Los programas de CUDA en Google Colab:** [![Abrir en Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/FernandoM-Parallel-Computing/introduccion-computacion-paralela/blob/main/colab/Practicas_CUDA_Colab.ipynb) (después: *Entorno de ejecución > Cambiar tipo de entorno de ejecución > GPU T4*).

## Organización

| Carpeta | Contenido | Dónde se ejecuta |
|---|---|---|
| [`capitulo_04_MPI`](capitulo_04_MPI) | Capítulo 4. Programación con paso de mensajes: MPI | Ordenador propio (MS-MPI, Open MPI o MPICH) |
| [`capitulo_05_OpenMP`](capitulo_05_OpenMP) | Capítulo 5. Programación en memoria compartida: OpenMP | Ordenador propio (gcc, Visual Studio o CLion) |
| [`capitulo_06_Python`](capitulo_06_Python) | Capítulo 6. Computación paralela y concurrente en Python | Ordenador propio (Python 3) |
| [`capitulo_07_CUDA`](capitulo_07_CUDA) | Capítulo 7. Programación de GPU con CUDA | Google Colab (GPU T4 gratuita) |
| [`capitulo_08_Practicas`](capitulo_08_Practicas) | Capítulo 8. Las 20 prácticas, en cuatro bloques (MPI, OpenMP, Python y CUDA) | Ordenador propio; CUDA en Colab |
| [`capitulo_10_Solucionario`](capitulo_10_Solucionario) | Capítulo 10. Soluciones de los retos R1–R15 | Ordenador propio; CUDA en Colab |
| [`apendice_Entornos`](apendice_Entornos) | Apéndice. Proyectos de CLion y verificación del entorno | Ordenador propio |
| [`colab`](colab) | Cuaderno con todos los programas CUDA listos para ejecutar | Google Colab |

Cada carpeta tiene su propio README con las órdenes exactas para compilar y ejecutar cada programa en Windows, Linux y Google Colab. La instalación de todo el software gratuito necesario se explica en el Apéndice del libro.

## Índice de listados

### Capítulo 4. Programación con Paso de Mensajes: MPI

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 4.1 | 4.2. Estructura de un programa MPI en C y las seis rutinas esenciales | [`hola_mpi.c`](capitulo_04_MPI/hola_mpi.c) | Programa «Hola mundo» en MPI: cada proceso informa de su rango, del número total de procesos y del equipo en el que se ejecuta |
| Listado 4.6 | 4.2.3. Envío y recepción punto a punto | [`punto_a_punto.c`](capitulo_04_MPI/punto_a_punto.c) | Comunicación punto a punto: el proceso 0 envía un vector de ocho números al proceso 1 |
| Listado 4.7 | 4.3.3. La estructura MPI_Status | [`any_source.c`](capitulo_04_MPI/any_source.c) | Recepción con comodines: el proceso 0 recoge los resultados en el orden en que terminan los trabajadores e identifica al emisor mediante MPI_Status |
| Listado 4.8 | 4.4.2. Operaciones no bloqueantes | [`no_bloqueante.c`](capitulo_04_MPI/no_bloqueante.c) | Intercambio no bloqueante de valores frontera con los vecinos de un anillo, solapado con el cálculo del interior del vector |
| Listado 4.9 | 4.5.2. Técnicas de prevención | [`interbloqueo.c`](capitulo_04_MPI/interbloqueo.c) | Intercambio de mensajes grandes entre dos procesos: la versión comentada puede bloquearse; la versión con orden asimétrico es siempre segura |
| Listado 4.10 | 4.5.2. Técnicas de prevención | [`sendrecv_anillo.c`](capitulo_04_MPI/sendrecv_anillo.c) | Desplazamiento circular sin riesgo de interbloqueo mediante MPI_Sendrecv |
| Listado 4.11 | 4.7.1. Paso de testigo en anillo | [`testigo_anillo.c`](capitulo_04_MPI/testigo_anillo.c) | Paso de un testigo por un anillo de procesos y medida de la latencia media por mensaje |
| Listado 4.12 | 4.7.2. Cálculo de π por integración numérica | [`pi_mpi.c`](capitulo_04_MPI/pi_mpi.c) | Cálculo paralelo de π con MPI_Bcast y MPI_Reduce |
| Listado 4.13 | 4.7.3. Suma de un vector con reparto por bloques irregulares | [`suma_scatterv.c`](capitulo_04_MPI/suma_scatterv.c) | Reparto de un vector de longitud arbitraria con MPI_Scatterv y suma global con MPI_Reduce |
| Listado 4.14 | 4.7.4. Producto de una matriz por un vector | [`matvec_mpi.c`](capitulo_04_MPI/matvec_mpi.c) | Producto de una matriz 8 × 8 por un vector con reparto de filas, difusión del vector y recolección con MPI_Allgather |
| Listado 4.15 | 4.7.5. Multiplicación de matrices densas | [`matmul_mpi.c`](capitulo_04_MPI/matmul_mpi.c) | Multiplicación de matrices densas con reparto por filas, difusión de B y medida del tiempo con MPI_Wtime |

### Capítulo 5. Programación en Memoria Compartida: OpenMP

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 5.1 | 5.1.3. Directivas, cláusulas y compilación | [`hola_omp.c`](capitulo_05_OpenMP/hola_omp.c) | Primera región paralela: cada hilo del equipo imprime su identificador y el tamaño del equipo |
| Listado 5.3 | 5.2.1. Variables compartidas y privadas | [`alcance.c`](capitulo_05_OpenMP/alcance.c) | Comportamiento de las variables shared, private y firstprivate en una región paralela de cuatro hilos |
| Listado 5.4 | 5.2.2. Condiciones de carrera | [`carrera.c`](capitulo_05_OpenMP/carrera.c) | Condición de carrera en un histograma compartido y dos formas de corregirla: atomic para actualizaciones dispersas y reduction para acumular un escalar |
| Listado 5.5 | 5.3.1. La construcción for | [`saxpy_omp.c`](capitulo_05_OpenMP/saxpy_omp.c) | Operación SAXPY paralela y medida del tiempo con distinto número de hilos |
| Listado 5.6 | 5.3.2. La construcción sections | [`secciones.c`](capitulo_05_OpenMP/secciones.c) | Tres cálculos independientes sobre el mismo vector ejecutados como secciones paralelas |
| Listado 5.7 | 5.4.1. La cláusula schedule | [`planificacion.c`](capitulo_05_OpenMP/planificacion.c) | Comparación de las planificaciones static, static cíclica, dynamic y guided en un bucle con iteraciones de coste creciente |
| Listado 5.8 | 5.4.2. Directivas de sincronización | [`sincronizacion.c`](capitulo_05_OpenMP/sincronizacion.c) | Comparación del coste de critical, atomic y reduction para actualizar un contador compartido |
| Listado 5.9 | 5.5. Rutinas de tiempo de ejecución y variables de entorno | [`entorno.c`](capitulo_05_OpenMP/entorno.c) | Consulta del entorno de ejecución y efecto de las distintas formas de fijar el número de hilos |
| Listado 5.10 | 5.6. Paralelismo de tareas: task y taskwait | [`tareas.c`](capitulo_05_OpenMP/tareas.c) | Suma recursiva por divide y vencerás paralelizada con tareas de OpenMP |
| Listado 5.11 | 5.7.1. Cálculo de π por el método de Monte Carlo | [`pi_montecarlo.c`](capitulo_05_OpenMP/pi_montecarlo.c) | Estimación de π por Monte Carlo con un generador de números aleatorios privado en cada hilo y reducción del contador |
| Listado 5.12 | 5.7.2. Multiplicación de matrices | [`matmul_omp.c`](capitulo_05_OpenMP/matmul_omp.c) | Multiplicación de matrices con parallel for sobre el bucle externo y medida del rendimiento en GFLOPS para 1, 2, 4… hilos |

### Capítulo 6. Computación Paralela y Concurrente en Python

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 6.1 | 6.1.2. El bloqueo global del intérprete (GIL) | [`gil_hilos.py`](capitulo_06_Python/gil_hilos.py) | Comparación entre hilos y procesos en una tarea limitada por la CPU |
| Listado 6.2 | 6.2.1. Creación de procesos con Process | [`procesos_basico.py`](capitulo_06_Python/procesos_basico.py) | Creación de tres procesos hijos con multiprocessing.Process y espera a su finalización |
| Listado 6.3 | 6.2.3. Paralelismo de datos con Pool | [`pool_map.py`](capitulo_06_Python/pool_map.py) | Cuenta de los números primos hasta dos millones con Pool.map y medida de la aceleración |
| Listado 6.4 | 6.3.1. Colas: el patrón productor-consumidor | [`productor_consumidor.py`](capitulo_06_Python/productor_consumidor.py) | Productor y tres consumidores comunicados mediante colas, con centinelas para indicar el final del trabajo |
| Listado 6.5 | 6.3.2. Memoria compartida y cerrojos | [`lock_contador.py`](capitulo_06_Python/lock_contador.py) | Condición de carrera sobre un entero compartido entre cuatro procesos y su corrección con un cerrojo |
| Listado 6.6 | 6.4. Ejecución asíncrona de alto nivel con concurrent.futures | [`futures_demo.py`](capitulo_06_Python/futures_demo.py) | Envío de tareas de duración variable a un ProcessPoolExecutor y procesamiento de los resultados en orden de finalización con as_completed |
| Listado 6.7 | 6.5. Criterios de selección: tareas intensivas de CPU frente a operaciones de E/S | [`io_hilos.py`](capitulo_06_Python/io_hilos.py) | Tareas limitadas por la entrada/salida: ocho descargas simuladas, secuenciales y con un grupo de ocho hilos |
| Listado 6.8 | 6.6.1. Cálculo de π por Monte Carlo con un grupo de procesos | [`pi_pool.py`](capitulo_06_Python/pi_pool.py) | Estimación de π por Monte Carlo con un grupo de procesos y generadores independientes |
| Listado 6.9 | 6.6.2. Multiplicación de matrices por bloques de filas | [`matmul_pool.py`](capitulo_06_Python/matmul_pool.py) | Multiplicación de matrices en Python puro con un grupo de procesos, inicializador y reparto cíclico de filas |

### Capítulo 7. Programación de GPU con CUDA

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 7.1 | 7.3.3. El primer programa: hola desde la GPU | [`hola_cuda.cu`](capitulo_07_CUDA/hola_cuda.cu) | Primer programa CUDA: un kernel ejecutado por 8 hilos organizados en 2 bloques |
| Listado 7.3 | 7.3.4. Consulta de las características de la GPU | [`info_gpu.cu`](capitulo_07_CUDA/info_gpu.cu) | Consulta de las características principales de la GPU |
| Listado 7.4 | 7.4.1. Memoria explícita: cudaMalloc y cudaMemcpy | [`suma_vectores.cu`](capitulo_07_CUDA/suma_vectores.cu) | Suma de dos vectores de 16 millones de elementos en la GPU, con comprobación de errores y medida separada de las copias y del kernel |
| Listado 7.5 | 7.4.3. Memoria unificada | [`saxpy_unificada.cu`](capitulo_07_CUDA/saxpy_unificada.cu) | SAXPY con memoria unificada: los mismos punteros se usan en la CPU y en la GPU |
| Listado 7.6 | 7.6.1. Reducción paralela con memoria compartida | [`reduccion.cu`](capitulo_07_CUDA/reduccion.cu) | Suma de un vector con una reducción en árbol en memoria compartida por bloque y una suma final de los parciales en la CPU |
| Listado 7.7 | 7.6.2. Multiplicación de matrices ingenua y por bloques | [`matmul_cuda.cu`](capitulo_07_CUDA/matmul_cuda.cu) | Producto de matrices 1024 × 1024 en la GPU con un kernel ingenuo y otro por bloques con memoria compartida, con comprobación de los resultados |
| Listado 7.8 | 7.7. CUDA desde Python: CuPy y Numba | [`cupy_saxpy.py`](capitulo_07_CUDA/cupy_saxpy.py) | SAXPY con NumPy en la CPU y con CuPy en la GPU, con medida de tiempos y comprobación del resultado |
| Listado 7.9 | 7.7. CUDA desde Python: CuPy y Numba | [`numba_saxpy.py`](capitulo_07_CUDA/numba_saxpy.py) | Kernel SAXPY escrito en Python y compilado para la GPU con Numba |

### Capítulo 8. Prácticas de Computación Paralela

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 8.1 | 8.2.1. Práctica 1: Comunicación punto a punto y medida de latencia y ancho de banda | [`p1_pingpong.c`](capitulo_08_Practicas/bloque_A_MPI/p1_pingpong.c) | Práctica 1: medida de la latencia y del ancho de banda mediante un ping-pong entre dos procesos |
| Listado 8.2 | 8.2.2. Práctica 2: Operaciones con matrices en memoria distribuida | [`p2_matrices.c`](capitulo_08_Practicas/bloque_A_MPI/p2_matrices.c) | Práctica 2: suma de matrices, traza y norma de Frobenius con reparto irregular de filas |
| Listado 8.3 | 8.2.3. Práctica 3: Multiplicación paralela de matrices densas y análisis de rendimiento | [`p3_matmul_bench.c`](capitulo_08_Practicas/bloque_A_MPI/p3_matmul_bench.c) | Práctica 3: multiplicación de matrices con medida separada de cálculo y comunicación |
| Listado 8.4 | 8.2.4. Práctica 4: Esquema maestro-trabajador con reparto dinámico | [`p4_maestro_trabajador.c`](capitulo_08_Practicas/bloque_A_MPI/p4_maestro_trabajador.c) | Práctica 4: recuento de primos con un esquema maestro-trabajador y asignación dinámica de intervalos |
| Listado 8.5 | 8.2.5. Práctica 5: Ecuación del calor con intercambio de fronteras | [`p5_calor.c`](capitulo_08_Practicas/bloque_A_MPI/p5_calor.c) | Práctica 5: ecuación del calor en una dimensión con el método de Jacobi, intercambio de fronteras y convergencia global |
| Listado 8.6 | 8.3.1. Práctica 6: Regiones paralelas, alcance de variables y condiciones de carrera | [`p6_estadisticas.c`](capitulo_08_Practicas/bloque_B_OpenMP/p6_estadisticas.c) | Práctica 6: media, máximo e histograma de un vector con reduction, critical y atomic |
| Listado 8.7 | 8.3.2. Práctica 7: Integración numérica y curva de aceleración | [`p7_pi_escalado.c`](capitulo_08_Practicas/bloque_B_OpenMP/p7_pi_escalado.c) | Práctica 7: tabla de aceleración y eficiencia del cálculo de π con un número creciente de hilos |
| Listado 8.8 | 8.3.3. Práctica 8: Multiplicación de matrices, localidad de caché y escalado | [`p8_matmul_orden.c`](capitulo_08_Practicas/bloque_B_OpenMP/p8_matmul_orden.c) | Práctica 8: comparación de los órdenes de bucle i-j-k e i-k-j con distinto número de hilos |
| Listado 8.9 | 8.3.4. Práctica 9: Planificación de bucles irregulares con el conjunto de Mandelbrot | [`p9_mandelbrot.c`](capitulo_08_Practicas/bloque_B_OpenMP/p9_mandelbrot.c) | Práctica 9: conjunto de Mandelbrot con cuatro planificaciones distintas y escritura de la imagen en formato PGM |
| Listado 8.10 | 8.3.5. Práctica 10: Paralelismo recursivo con tareas: quicksort | [`p10_quicksort.c`](capitulo_08_Practicas/bloque_B_OpenMP/p10_quicksort.c) | Práctica 10: quicksort paralelo con tareas OpenMP y verificación del resultado |
| Listado 8.11 | 8.4.1. Práctica 11: Hilos frente a procesos y el GIL | [`p11_hilos_procesos.py`](capitulo_08_Practicas/bloque_C_Python/p11_hilos_procesos.py) | Práctica 11: tareas limitadas por la CPU y por la E/S ejecutadas secuencialmente, con hilos y con procesos |
| Listado 8.12 | 8.4.2. Práctica 12: Patrón map-reduce para contar palabras | [`p12_contar_palabras.py`](capitulo_08_Practicas/bloque_C_Python/p12_contar_palabras.py) | Práctica 12: recuento de palabras con el patrón map-reduce y un grupo de procesos |
| Listado 8.13 | 8.4.3. Práctica 13: Monte Carlo en varias dimensiones | [`p13_hiperesfera.py`](capitulo_08_Practicas/bloque_C_Python/p13_hiperesfera.py) | Práctica 13: volumen de la hiperesfera de dimensión 5 por Monte Carlo con un grupo de procesos |
| Listado 8.14 | 8.4.4. Práctica 14: Cauce productor-consumidor de tres etapas | [`p14_pipeline.py`](capitulo_08_Practicas/bloque_C_Python/p14_pipeline.py) | Práctica 14: cauce de tres etapas (generar, filtrar y acumular) con procesos y colas acotadas |
| Listado 8.15 | 8.4.5. Práctica 15: Reparto estático y dinámico con Mandelbrot en Python | [`p15_mandelbrot.py`](capitulo_08_Practicas/bloque_C_Python/p15_mandelbrot.py) | Práctica 15: conjunto de Mandelbrot en Python con reparto estático y dinámico de filas |
| Listado 8.16 | 8.5.1. Práctica 16: Primer kernel y coste de las copias | [`p16_copias.cu`](capitulo_08_Practicas/bloque_D_CUDA/p16_copias.cu) | Práctica 16: suma de vectores con medida separada de las copias y del kernel para tamaños crecientes |
| Listado 8.17 | 8.5.2. Práctica 17: SAXPY, ancho de banda efectivo y tamaño de bloque | [`p17_saxpy_bloques.cu`](capitulo_08_Practicas/bloque_D_CUDA/p17_saxpy_bloques.cu) | Práctica 17: SAXPY con distintos tamaños de bloque y cálculo del ancho de banda efectivo y teórico |
| Listado 8.18 | 8.5.3. Práctica 18: Reducción paralela, de las atómicas a la memoria compartida | [`p18_reduccion.cu`](capitulo_08_Practicas/bloque_D_CUDA/p18_reduccion.cu) | Práctica 18: suma de un vector con operaciones atómicas, con reducción en memoria compartida y con acumulación previa en registros |
| Listado 8.19 | 8.5.4. Práctica 19: Producto de matrices con tiling | [`p19_matmul_tiling.cu`](capitulo_08_Practicas/bloque_D_CUDA/p19_matmul_tiling.cu) | Práctica 19: producto de matrices ingenuo y por bloques para varios tamaños, con rendimiento en GFLOP/s |
| Listado 8.20 | 8.5.5. Práctica 20: El conjunto de Mandelbrot en la GPU | [`p20_mandelbrot.cu`](capitulo_08_Practicas/bloque_D_CUDA/p20_mandelbrot.cu) | Práctica 20: conjunto de Mandelbrot en la GPU en simple y doble precisión, con comparación con la CPU |

### Capítulo 10. Solucionario Comentado

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 10.1 | Retos de MPI | [`r1_prefijo_mpi.c`](capitulo_10_Solucionario/retos_MPI/r1_prefijo_mpi.c) | Reto R1: suma prefija distribuida con prefijo local y MPI_Exscan |
| Listado 10.2 | Retos de MPI | [`r2_parimpar_mpi.c`](capitulo_10_Solucionario/retos_MPI/r2_parimpar_mpi.c) | Reto R2: ordenación distribuida por transposición par-impar con mezcla y división de bloques |
| Listado 10.3 | Retos de MPI | [`r3_cannon_mpi.c`](capitulo_10_Solucionario/retos_MPI/r3_cannon_mpi.c) | Reto R3: multiplicación de matrices con el algoritmo de Cannon en una malla de procesos q × q |
| Listado 10.4 | Retos de MPI | [`r4_histograma_mpi.c`](capitulo_10_Solucionario/retos_MPI/r4_histograma_mpi.c) | Reto R4: histograma distribuido con difusión de parámetros y reducción de vectores |
| Listado 10.5 | Retos de OpenMP | [`r5_prefijo_omp.c`](capitulo_10_Solucionario/retos_OpenMP/r5_prefijo_omp.c) | Reto R5: suma prefija paralela en dos pasadas con OpenMP |
| Listado 10.6 | Retos de OpenMP | [`r6_vida_omp.c`](capitulo_10_Solucionario/retos_OpenMP/r6_vida_omp.c) | Reto R6: juego de la vida de Conway paralelizado por filas con OpenMP |
| Listado 10.7 | Retos de OpenMP | [`r7_criba_omp.c`](capitulo_10_Solucionario/retos_OpenMP/r7_criba_omp.c) | Reto R7: criba de Eratóstenes segmentada y paralela con OpenMP |
| Listado 10.8 | Retos de OpenMP | [`r8_maximo_omp.c`](capitulo_10_Solucionario/retos_OpenMP/r8_maximo_omp.c) | Reto R8: máximo de un vector y su posición con variables privadas y una sección crítica |
| Listado 10.9 | Retos de Python | [`r9_buscar_hilos.py`](capitulo_10_Solucionario/retos_Python/r9_buscar_hilos.py) | Reto R9: búsqueda de una palabra en 200 ficheros con un grupo de hilos |
| Listado 10.10 | Retos de Python | [`r10_vida_pool.py`](capitulo_10_Solucionario/retos_Python/r10_vida_pool.py) | Reto R10: juego de la vida por franjas con un grupo de procesos y filas de halo |
| Listado 10.11 | Retos de Python | [`r11_primos_dinamico.py`](capitulo_10_Solucionario/retos_Python/r11_primos_dinamico.py) | Reto R11: recuento de primos con imap_unordered y barra de progreso |
| Listado 10.12 | Retos de Python | [`r12_matrices_numpy.py`](capitulo_10_Solucionario/retos_Python/r12_matrices_numpy.py) | Reto R12: multiplicación de matrices en Python puro con Pool y con NumPy |
| Listado 10.13 | Retos de CUDA | [`r13_histograma_cuda.cu`](capitulo_10_Solucionario/retos_CUDA/r13_histograma_cuda.cu) | Reto R13: histograma de 256 clases con atómicas en memoria global y con histogramas locales en memoria compartida |
| Listado 10.14 | Retos de CUDA | [`r14_vida_cuda.cu`](capitulo_10_Solucionario/retos_CUDA/r14_vida_cuda.cu) | Reto R14: juego de la vida con un hilo por célula, dos rejillas e intercambio de punteros |
| Listado 10.15 | Retos de CUDA | [`r15_pi_cuda.cu`](capitulo_10_Solucionario/retos_CUDA/r15_pi_cuda.cu) | Reto R15: estimación de π por Monte Carlo con un generador por hilo y reducción por bloques |

### Apéndice. Guía de Instalación y Configuración de Entornos

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado A.2 | A.3.2. Proyecto de OpenMP | [`CMakeLists.txt`](apendice_Entornos/clion_openmp/CMakeLists.txt) | CMakeLists.txt para un proyecto de OpenMP en CLion (el nombre OpenMP debe coincidir con el del proyecto) |
| Listado A.3 | A.3.3. Proyecto de MPI | [`CMakeLists.txt`](apendice_Entornos/clion_mpi/CMakeLists.txt) | CMakeLists.txt para un proyecto de MPI en CLion (para C++, MPI::MPI_C se sustituye por MPI::MPI_CXX) |
| Listado A.4 | A.4. Verificación de la instalación | [`verificar_entorno.py`](apendice_Entornos/verificar_entorno.py) | Programa de verificación del entorno de Python: comprueba la versión, el número de núcleos, la creación de procesos y la presencia opcional de NumPy |

## Requisitos

- **MPI:** MS-MPI 10.1.3 en Windows (los dos instaladores, msmpisetup.exe y msmpisdk.msi) u Open MPI / MPICH en Linux y macOS.
- **OpenMP:** cualquier compilador de C moderno: gcc / MinGW-w64 (`-fopenmp`), Visual Studio (`/openmp:llvm`) o CLion 2026.1.
- **Python:** Python 3.8 o posterior; solo la biblioteca estándar (NumPy es opcional en el Reto R12).
- **CUDA:** una cuenta de Google para usar Google Colab con una GPU Tesla T4; o una GPU NVIDIA propia con el CUDA Toolkit.

Todos los programas se han ejecutado y verificado; los de CUDA, en una Tesla T4 de Google Colab con CUDA 13.0.

## Licencia

El código de este repositorio se distribuye con la [licencia MIT](LICENSE): puede usarse, modificarse y redistribuirse libremente citando su autoría. El texto y las figuras del libro no forman parte del repositorio y están protegidos por los derechos de autor de la obra.

---
© 2026 Dr. Fernando J. Moutinho. Código que acompaña al libro *Introducción a la Computación Paralela*.
