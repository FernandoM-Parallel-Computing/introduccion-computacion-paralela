/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de OpenMP
   Listado 10.6 (repositorio: introduccion-computacion-paralela) */

/* r6_vida_omp.c - Reto 6: juego de la vida de Conway con OpenMP.
   Dos rejillas (actual y siguiente) evitan las condiciones de carrera. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#define N 1000
#define GENERACIONES 200

static unsigned char a[N + 2][N + 2], b[N + 2][N + 2];  /* borde de ceros */

int main(void)
{
    unsigned s = 7u;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {          /* 25 % de celulas vivas */
            s = 1664525u * s + 1013904223u;
            a[i][j] = (s >> 28) < 4;
        }
    double t0 = omp_get_wtime();
    for (int g = 0; g < GENERACIONES; g++) {
        #pragma omp parallel for schedule(static)
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++) {
                int vecinos = a[i-1][j-1] + a[i-1][j] + a[i-1][j+1] + a[i][j-1]
                            + a[i][j+1] + a[i+1][j-1] + a[i+1][j] + a[i+1][j+1];
                b[i][j] = (vecinos == 3) || (a[i][j] && vecinos == 2);
            }
        memcpy(a, b, sizeof(a));                    /* la nueva pasa a actual */
    }
    long vivas = 0;
    #pragma omp parallel for reduction(+:vivas)
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) vivas += a[i][j];
    printf("%d hilos: %d generaciones en %.3f s, %ld celulas vivas\n",
           omp_get_max_threads(), GENERACIONES, omp_get_wtime() - t0, vivas);
    return 0;
}
