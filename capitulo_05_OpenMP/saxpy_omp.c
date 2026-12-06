/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.3.1. La construcción for
   Listado 5.5 (repositorio: introduccion-computacion-paralela) */

/* saxpy_omp.c - y = a*x + y en paralelo y medida de la aceleracion */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define N 20000000

int main(void)
{
    float *x = malloc(N * sizeof(float)), *y = malloc(N * sizeof(float));
    const float a = 2.5f;
    for (int i = 0; i < N; i++) { x[i] = 1.0f; y[i] = 2.0f; }

    for (int h = 1; h <= omp_get_num_procs(); h *= 2) {
        omp_set_num_threads(h);
        for (int i = 0; i < N; i++) y[i] = 2.0f;      /* reiniciar y */
        double t0 = omp_get_wtime();
        for (int rep = 0; rep < 10; rep++) {
            #pragma omp parallel for
            for (int i = 0; i < N; i++)
                y[i] = a * x[i] + y[i];
        }
        double t = omp_get_wtime() - t0;
        printf("%2d hilos: %.3f s\n", h, t);
    }
    printf("y[0] = %.1f (esperado 27.0 = 2 + 10 * 2.5 * 1)\n", y[0]);
    free(x); free(y);
    return 0;
}
