/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.2.2. Práctica 2: Operaciones con matrices en memoria
     distribuida
   Listado 8.2 (repositorio: introduccion-computacion-paralela) */

/* p2_matrices.c - Practica 2: suma de matrices, traza y norma en memoria
   distribuida con reparto por bloques de filas de tamano arbitrario */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, p, n = (argc > 1) ? atoi(argv[1]) : 1000;
    double *A = NULL, *B = NULL, *C = NULL;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    int *cnt = malloc(p * sizeof(int)), *dsp = malloc(p * sizeof(int));
    for (int r = 0, f0 = 0; r < p; r++) {          /* filas por proceso */
        int filas = n / p + (r < n % p);
        cnt[r] = filas * n;  dsp[r] = f0 * n;  f0 += filas;
    }
    int f_ini = dsp[rank] / n, nloc = cnt[rank];
    if (rank == 0) {
        A = malloc((size_t)n * n * sizeof(double));
        B = malloc((size_t)n * n * sizeof(double));
        C = malloc((size_t)n * n * sizeof(double));
        for (long k = 0; k < (long)n * n; k++) { A[k] = k % n; B[k] = 1.0; }
    }
    double *a = malloc(nloc * sizeof(double));
    double *b = malloc(nloc * sizeof(double));
    MPI_Scatterv(A, cnt, dsp, MPI_DOUBLE, a, nloc, MPI_DOUBLE, 0,
                 MPI_COMM_WORLD);
    MPI_Scatterv(B, cnt, dsp, MPI_DOUBLE, b, nloc, MPI_DOUBLE, 0,
                 MPI_COMM_WORLD);

    double traza_loc = 0.0, frob_loc = 0.0, traza, frob;
    for (int k = 0; k < nloc; k++) {
        a[k] += b[k];                              /* C = A + B (en a) */
        frob_loc += a[k] * a[k];
        int i = f_ini + k / n, j = k % n;          /* indices globales */
        if (i == j) traza_loc += a[k];
    }
    MPI_Reduce(&traza_loc, &traza, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Allreduce(&frob_loc, &frob, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
    MPI_Gatherv(a, nloc, MPI_DOUBLE, C, cnt, dsp, MPI_DOUBLE, 0,
                MPI_COMM_WORLD);

    if (rank == 0)
        printf("n = %d, p = %d: traza(C) = %.0f (esperado %.0f), "
               "||C||_F = %.4e, C[n-1][n-1] = %.0f\n",
               n, p, traza, n * (n - 1) / 2.0 + n, sqrt(frob),
               C[(long)n * n - 1]);
    free(a); free(b); free(cnt); free(dsp); free(A); free(B); free(C);
    MPI_Finalize();
    return 0;
}
