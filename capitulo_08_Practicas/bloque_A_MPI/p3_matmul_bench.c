/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.2.3. Práctica 3: Multiplicación paralela de matrices densas
     y análisis de rendimiento
   Listado 8.3 (repositorio: introduccion-computacion-paralela) */

/* p3_matmul_bench.c - Practica 3: multiplicacion de matrices y medida
   de la aceleracion separando tiempo de calculo y de comunicacion */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, p, n = (argc > 1) ? atoi(argv[1]) : 600;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int *cnt = malloc(p * sizeof(int)), *dsp = malloc(p * sizeof(int));
    for (int r = 0, f0 = 0; r < p; r++) {
        int f = n / p + (r < n % p);
        cnt[r] = f * n;  dsp[r] = f0 * n;  f0 += f;
    }
    int f = cnt[rank] / n;
    double *A = NULL, *C = NULL, *B = malloc((size_t)n * n * sizeof(double));
    double *a = malloc(cnt[rank] * sizeof(double));
    double *c = calloc(cnt[rank], sizeof(double));
    if (rank == 0) {
        A = malloc((size_t)n * n * sizeof(double));
        C = malloc((size_t)n * n * sizeof(double));
        for (long k = 0; k < (long)n * n; k++) { A[k] = 1.0; B[k] = 2.0; }
    }
    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = MPI_Wtime();
    MPI_Scatterv(A, cnt, dsp, MPI_DOUBLE, a, cnt[rank], MPI_DOUBLE, 0,
                 MPI_COMM_WORLD);
    MPI_Bcast(B, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    double t1 = MPI_Wtime();
    for (int i = 0; i < f; i++)
        for (int k = 0; k < n; k++) {
            double aik = a[i * n + k];
            for (int j = 0; j < n; j++) c[i * n + j] += aik * B[k * n + j];
        }
    double t2 = MPI_Wtime();
    MPI_Gatherv(c, cnt[rank], MPI_DOUBLE, C, cnt, dsp, MPI_DOUBLE, 0,
                MPI_COMM_WORLD);
    double t3 = MPI_Wtime();

    double tcalc = t2 - t1, tmax;                 /* calculo del mas lento */
    MPI_Reduce(&tcalc, &tmax, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    if (rank == 0)
        printf("n=%d p=%d total=%.3f s calculo=%.3f s comunicacion=%.3f s "
               "C[0]=%.0f (esperado %d)\n", n, p, t3 - t0, tmax,
               (t3 - t0) - tmax, C[0], 2 * n);
    free(a); free(c); free(B); free(cnt); free(dsp); free(A); free(C);
    MPI_Finalize();
    return 0;
}
