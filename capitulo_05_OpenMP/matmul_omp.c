/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.7.2. Multiplicación de matrices
   Listado 5.12 (repositorio: introduccion-computacion-paralela) */

/* matmul_omp.c - Multiplicacion de matrices C = A * B con OpenMP */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[])
{
    int n = (argc > 1) ? atoi(argv[1]) : 800;
    double *A = malloc((size_t)n * n * sizeof(double));
    double *B = malloc((size_t)n * n * sizeof(double));
    double *C = malloc((size_t)n * n * sizeof(double));
    for (long i = 0; i < (long)n * n; i++) { A[i] = 1.0; B[i] = 2.0; }

    for (int h = 1; h <= omp_get_num_procs(); h *= 2) {
        double t0 = omp_get_wtime();
        #pragma omp parallel for num_threads(h)
        for (int i = 0; i < n; i++) {        /* cada hilo: bloque de filas */
            for (int j = 0; j < n; j++) C[i * n + j] = 0.0;
            for (int k = 0; k < n; k++) {    /* orden i-k-j: buena localidad */
                double a = A[i * n + k];
                for (int j = 0; j < n; j++) C[i * n + j] += a * B[k * n + j];
            }
        }
        double t = omp_get_wtime() - t0;
        printf("n = %d, %2d hilos: %.3f s, %.2f GFLOPS, C[0] = %.0f\n",
               n, h, t, 2.0 * n * n * n / t * 1e-9, C[0]);
    }
    free(A); free(B); free(C);
    return 0;
}
