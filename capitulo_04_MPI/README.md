# Capítulo 4. Programación con Paso de Mensajes: MPI

Programas de MPI en C. Requieren una implementación de MPI: MS-MPI en Windows (msmpisetup.exe y msmpisdk.msi) u Open MPI / MPICH en Linux y macOS (Apéndice, secciones A.1–A.3).

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 4.1 | 4.2. Estructura de un programa MPI en C y las seis rutinas esenciales | [`hola_mpi.c`](hola_mpi.c) | Programa «Hola mundo» en MPI: cada proceso informa de su rango, del número total de procesos y del equipo en el que se ejecuta |
| Listado 4.6 | 4.2.3. Envío y recepción punto a punto | [`punto_a_punto.c`](punto_a_punto.c) | Comunicación punto a punto: el proceso 0 envía un vector de ocho números al proceso 1 |
| Listado 4.7 | 4.3.3. La estructura MPI_Status | [`any_source.c`](any_source.c) | Recepción con comodines: el proceso 0 recoge los resultados en el orden en que terminan los trabajadores e identifica al emisor mediante MPI_Status |
| Listado 4.8 | 4.4.2. Operaciones no bloqueantes | [`no_bloqueante.c`](no_bloqueante.c) | Intercambio no bloqueante de valores frontera con los vecinos de un anillo, solapado con el cálculo del interior del vector |
| Listado 4.9 | 4.5.2. Técnicas de prevención | [`interbloqueo.c`](interbloqueo.c) | Intercambio de mensajes grandes entre dos procesos: la versión comentada puede bloquearse; la versión con orden asimétrico es siempre segura |
| Listado 4.10 | 4.5.2. Técnicas de prevención | [`sendrecv_anillo.c`](sendrecv_anillo.c) | Desplazamiento circular sin riesgo de interbloqueo mediante MPI_Sendrecv |
| Listado 4.11 | 4.7.1. Paso de testigo en anillo | [`testigo_anillo.c`](testigo_anillo.c) | Paso de un testigo por un anillo de procesos y medida de la latencia media por mensaje |
| Listado 4.12 | 4.7.2. Cálculo de π por integración numérica | [`pi_mpi.c`](pi_mpi.c) | Cálculo paralelo de π con MPI_Bcast y MPI_Reduce |
| Listado 4.13 | 4.7.3. Suma de un vector con reparto por bloques irregulares | [`suma_scatterv.c`](suma_scatterv.c) | Reparto de un vector de longitud arbitraria con MPI_Scatterv y suma global con MPI_Reduce |
| Listado 4.14 | 4.7.4. Producto de una matriz por un vector | [`matvec_mpi.c`](matvec_mpi.c) | Producto de una matriz 8 × 8 por un vector con reparto de filas, difusión del vector y recolección con MPI_Allgather |
| Listado 4.15 | 4.7.5. Multiplicación de matrices densas | [`matmul_mpi.c`](matmul_mpi.c) | Multiplicación de matrices densas con reparto por filas, difusión de B y medida del tiempo con MPI_Wtime |

## Cómo compilar y ejecutar

**hola_mpi.c**
```
Linux / macOS: mpicc -O2 hola_mpi.c -o hola_mpi && mpiexec -n 4 ./hola_mpi
Windows (MinGW + MS-MPI): gcc hola_mpi.c -o hola_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 hola_mpi.exe
```

**punto_a_punto.c**
```
Linux / macOS: mpicc -O2 punto_a_punto.c -o punto_a_punto && mpiexec -n 4 ./punto_a_punto
Windows (MinGW + MS-MPI): gcc punto_a_punto.c -o punto_a_punto.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 punto_a_punto.exe
```

**any_source.c**
```
Linux / macOS: mpicc -O2 any_source.c -o any_source && mpiexec -n 4 ./any_source
Windows (MinGW + MS-MPI): gcc any_source.c -o any_source.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 any_source.exe
```

**no_bloqueante.c**
```
Linux / macOS: mpicc -O2 no_bloqueante.c -o no_bloqueante && mpiexec -n 4 ./no_bloqueante
Windows (MinGW + MS-MPI): gcc no_bloqueante.c -o no_bloqueante.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 no_bloqueante.exe
```

**interbloqueo.c**
```
Linux / macOS: mpicc -O2 interbloqueo.c -o interbloqueo && mpiexec -n 2 ./interbloqueo
Windows (MinGW + MS-MPI): gcc interbloqueo.c -o interbloqueo.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 2 interbloqueo.exe
```

**sendrecv_anillo.c**
```
Linux / macOS: mpicc -O2 sendrecv_anillo.c -o sendrecv_anillo && mpiexec -n 4 ./sendrecv_anillo
Windows (MinGW + MS-MPI): gcc sendrecv_anillo.c -o sendrecv_anillo.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 sendrecv_anillo.exe
```

**testigo_anillo.c**
```
Linux / macOS: mpicc -O2 testigo_anillo.c -o testigo_anillo && mpiexec -n 4 ./testigo_anillo
Windows (MinGW + MS-MPI): gcc testigo_anillo.c -o testigo_anillo.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 testigo_anillo.exe
```

**pi_mpi.c**
```
Linux / macOS: mpicc -O2 pi_mpi.c -o pi_mpi && mpiexec -n 4 ./pi_mpi
Windows (MinGW + MS-MPI): gcc pi_mpi.c -o pi_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 pi_mpi.exe
```

**suma_scatterv.c**
```
Linux / macOS: mpicc -O2 suma_scatterv.c -o suma_scatterv && mpiexec -n 4 ./suma_scatterv
Windows (MinGW + MS-MPI): gcc suma_scatterv.c -o suma_scatterv.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 suma_scatterv.exe
```

**matvec_mpi.c**
```
Linux / macOS: mpicc -O2 matvec_mpi.c -o matvec_mpi && mpiexec -n 4 ./matvec_mpi
Windows (MinGW + MS-MPI): gcc matvec_mpi.c -o matvec_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 matvec_mpi.exe
```

**matmul_mpi.c**
```
Linux / macOS: mpicc -O2 matmul_mpi.c -o matmul_mpi && mpiexec -n 4 ./matmul_mpi
Windows (MinGW + MS-MPI): gcc matmul_mpi.c -o matmul_mpi.exe -I"%MSMPI_INC%" -L"%MSMPI_LIB64%" -lmsmpi && mpiexec -n 4 matmul_mpi.exe
```

> Las órdenes de Windows son para el símbolo del sistema (cmd). Con Visual Studio, ver la Sección 4.2.2 del libro; con CLion, la Sección A.3.3 del Apéndice. En Open MPI, si se piden más procesos que núcleos, añadir `--oversubscribe`.
