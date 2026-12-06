/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.7.5. Multiplicación de matrices densas
   Listado 4.15 (repositorio: introduccion-computacion-paralela) */

/* matmul_mpi.c - C = A * B: filas de A repartidas, B difundida a todos */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, n = 480;                 /* n debe ser multiplo de p */
    double *A = NULL, *C = NULL;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int f = n / size;                        /* filas por proceso */
    double *B = malloc((size_t)n * n * sizeof(double));
    double *A_loc = malloc((size_t)f * n * sizeof(double));
    double *C_loc = calloc((size_t)f * n, sizeof(double));
    if (rank == 0) {
        A = malloc((size_t)n * n * sizeof(double));
        C = malloc((size_t)n * n * sizeof(double));
        for (int i = 0; i < n * n; i++) { A[i] = 1.0; B[i] = 2.0; }
    }
    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = MPI_Wtime();
    MPI_Scatter(A, f * n, MPI_DOUBLE, A_loc, f * n, MPI_DOUBLE, 0,
                MPI_COMM_WORLD);
    MPI_Bcast(B, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    for (int i = 0; i < f; i++)              /* orden i-k-j: acceso por filas */
        for (int k = 0; k < n; k++) {
            double a = A_loc[i * n + k];
            for (int j = 0; j < n; j++) C_loc[i * n + j] += a * B[k * n + j];
        }
    MPI_Gather(C_loc, f * n, MPI_DOUBLE, C, f * n, MPI_DOUBLE, 0,
               MPI_COMM_WORLD);
    double t = MPI_Wtime() - t0;
    if (rank == 0) {
        /* con A = 1 y B = 2, cada elemento de C debe valer 2n */
        printf("n = %d, p = %d, C[0][0] = %.0f (esperado %d), t = %.3f s\n",
               n, size, C[0], 2 * n, t);
        free(A); free(C);
    }
    free(B); free(A_loc); free(C_loc);
    MPI_Finalize();
    return 0;
}
