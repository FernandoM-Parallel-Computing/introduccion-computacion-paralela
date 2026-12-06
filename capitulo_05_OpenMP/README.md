# Capítulo 5. Programación en Memoria Compartida: OpenMP

Programas de OpenMP en C. Basta un compilador con OpenMP: gcc/MinGW-w64 (-fopenmp), Visual Studio (/openmp:llvm) o CLion 2026.1. El número de hilos se elige con la variable OMP_NUM_THREADS.

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 5.1 | 5.1.3. Directivas, cláusulas y compilación | [`hola_omp.c`](hola_omp.c) | Primera región paralela: cada hilo del equipo imprime su identificador y el tamaño del equipo |
| Listado 5.3 | 5.2.1. Variables compartidas y privadas | [`alcance.c`](alcance.c) | Comportamiento de las variables shared, private y firstprivate en una región paralela de cuatro hilos |
| Listado 5.4 | 5.2.2. Condiciones de carrera | [`carrera.c`](carrera.c) | Condición de carrera en un histograma compartido y dos formas de corregirla: atomic para actualizaciones dispersas y reduction para acumular un escalar |
| Listado 5.5 | 5.3.1. La construcción for | [`saxpy_omp.c`](saxpy_omp.c) | Operación SAXPY paralela y medida del tiempo con distinto número de hilos |
| Listado 5.6 | 5.3.2. La construcción sections | [`secciones.c`](secciones.c) | Tres cálculos independientes sobre el mismo vector ejecutados como secciones paralelas |
| Listado 5.7 | 5.4.1. La cláusula schedule | [`planificacion.c`](planificacion.c) | Comparación de las planificaciones static, static cíclica, dynamic y guided en un bucle con iteraciones de coste creciente |
| Listado 5.8 | 5.4.2. Directivas de sincronización | [`sincronizacion.c`](sincronizacion.c) | Comparación del coste de critical, atomic y reduction para actualizar un contador compartido |
| Listado 5.9 | 5.5. Rutinas de tiempo de ejecución y variables de entorno | [`entorno.c`](entorno.c) | Consulta del entorno de ejecución y efecto de las distintas formas de fijar el número de hilos |
| Listado 5.10 | 5.6. Paralelismo de tareas: task y taskwait | [`tareas.c`](tareas.c) | Suma recursiva por divide y vencerás paralelizada con tareas de OpenMP |
| Listado 5.11 | 5.7.1. Cálculo de π por el método de Monte Carlo | [`pi_montecarlo.c`](pi_montecarlo.c) | Estimación de π por Monte Carlo con un generador de números aleatorios privado en cada hilo y reducción del contador |
| Listado 5.12 | 5.7.2. Multiplicación de matrices | [`matmul_omp.c`](matmul_omp.c) | Multiplicación de matrices con parallel for sobre el bucle externo y medida del rendimiento en GFLOPS para 1, 2, 4… hilos |

## Cómo compilar y ejecutar

**hola_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp hola_omp.c -o hola_omp && ./hola_omp
Visual Studio (consola): cl /O2 /openmp:llvm hola_omp.c && hola_omp.exe
```

**alcance.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp alcance.c -o alcance && ./alcance
Visual Studio (consola): cl /O2 /openmp:llvm alcance.c && alcance.exe
```

**carrera.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp carrera.c -o carrera && ./carrera
Visual Studio (consola): cl /O2 /openmp:llvm carrera.c && carrera.exe
```

**saxpy_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp saxpy_omp.c -o saxpy_omp && ./saxpy_omp
Visual Studio (consola): cl /O2 /openmp:llvm saxpy_omp.c && saxpy_omp.exe
```

**secciones.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp secciones.c -o secciones -lm && ./secciones
Visual Studio (consola): cl /O2 /openmp:llvm secciones.c && secciones.exe
```

**planificacion.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp planificacion.c -o planificacion -lm && ./planificacion
Visual Studio (consola): cl /O2 /openmp:llvm planificacion.c && planificacion.exe
```

**sincronizacion.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp sincronizacion.c -o sincronizacion && ./sincronizacion
Visual Studio (consola): cl /O2 /openmp:llvm sincronizacion.c && sincronizacion.exe
```

**entorno.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp entorno.c -o entorno && ./entorno
Visual Studio (consola): cl /O2 /openmp:llvm entorno.c && entorno.exe
```

**tareas.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp tareas.c -o tareas && ./tareas
Visual Studio (consola): cl /O2 /openmp:llvm tareas.c && tareas.exe
```

**pi_montecarlo.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp pi_montecarlo.c -o pi_montecarlo && ./pi_montecarlo
Visual Studio (consola): cl /O2 /openmp:llvm pi_montecarlo.c && pi_montecarlo.exe
```

**matmul_omp.c**
```
Linux / macOS / MinGW: gcc -O2 -fopenmp matmul_omp.c -o matmul_omp && ./matmul_omp
Visual Studio (consola): cl /O2 /openmp:llvm matmul_omp.c && matmul_omp.exe
```
