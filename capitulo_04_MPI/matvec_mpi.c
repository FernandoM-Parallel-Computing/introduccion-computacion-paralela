/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.7.4. Producto de una matriz por un vector
   Listado 4.14 (repositorio: introduccion-computacion-paralela) */

/* matvec_mpi.c - Producto y = A*x con A repartida por bloques de filas */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define N 8               /* N debe ser multiplo del numero de procesos */

int main(int argc, char *argv[])
{
    int rank, size;
    double A[N * N], x[N], y[N];
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int filas = N / size;                         /* filas por proceso */
    double *A_loc = malloc(filas * N * sizeof(double));
    double *y_loc = malloc(filas * sizeof(double));

    if (rank == 0)
        for (int i = 0; i < N; i++) {
            x[i] = 1.0;
            for (int j = 0; j < N; j++) A[i * N + j] = i + j;
        }
    /* 1. Repartir bloques de filas de A y difundir el vector x completo */
    MPI_Scatter(A, filas * N, MPI_DOUBLE, A_loc, filas * N, MPI_DOUBLE,
                0, MPI_COMM_WORLD);
    MPI_Bcast(x, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    /* 2. Cada proceso calcula sus filas del resultado */
    for (int i = 0; i < filas; i++) {
        y_loc[i] = 0.0;
        for (int j = 0; j < N; j++) y_loc[i] += A_loc[i * N + j] * x[j];
    }
    /* 3. Reunir el vector y completo en todos los procesos */
    MPI_Allgather(y_loc, filas, MPI_DOUBLE, y, filas, MPI_DOUBLE,
                  MPI_COMM_WORLD);

    if (rank == 0) {
        printf("y = [");
        for (int i = 0; i < N; i++) printf(" %.0f", y[i]);
        printf(" ]\n");
    }
    free(A_loc); free(y_loc);
    MPI_Finalize();
    return 0;
}
