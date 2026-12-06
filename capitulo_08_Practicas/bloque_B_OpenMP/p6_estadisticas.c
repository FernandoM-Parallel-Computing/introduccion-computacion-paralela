/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.3.1. Práctica 6: Regiones paralelas, alcance de variables y
     condiciones de carrera
   Listado 8.6 (repositorio: introduccion-computacion-paralela) */

/* p6_estadisticas.c - Practica 6: estadisticas de un vector con OpenMP.
   Suma y media (reduction), maximo (critical) e histograma (atomic). */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define N 20000000
#define CLASES 10

int main(void)
{
    float *notas = malloc(N * sizeof(float));
    unsigned s = 12345u;
    for (int i = 0; i < N; i++) {                  /* notas entre 0 y 10 */
        s = 1664525u * s + 1013904223u;
        notas[i] = (s >> 8) % 1001 / 100.0f;
    }
    double suma = 0.0;
    float maximo = 0.0f;
    long hist[CLASES] = {0};
    double t0 = omp_get_wtime();

    #pragma omp parallel
    {
        float max_local = 0.0f;                     /* privada de cada hilo */
        #pragma omp for reduction(+:suma)
        for (int i = 0; i < N; i++) {
            suma += notas[i];
            if (notas[i] > max_local) max_local = notas[i];
            int c = (int)notas[i];
            if (c == CLASES) c = CLASES - 1;        /* la nota 10 va a [9,10] */
            #pragma omp atomic
            hist[c]++;
        }
        #pragma omp critical                        /* un acceso por hilo */
        if (max_local > maximo) maximo = max_local;
    }
    double t = omp_get_wtime() - t0;
    printf("%d hilos, %.3f s: media = %.3f, maximo = %.2f\n",
           omp_get_max_threads(), t, suma / N, maximo);
    for (int c = 0; c < CLASES; c++)
        printf("[%d,%d)%s %ld\n", c, c + 1,
               c == CLASES - 1 ? "]" : " ", hist[c]);
    free(notas);
    return 0;
}
