/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.4.1. La cláusula schedule
   Listado 5.7 (repositorio: introduccion-computacion-paralela) */

/* planificacion.c - schedule con iteraciones de coste desigual */
#include <stdio.h>
#include <math.h>
#include <omp.h>
#define N 20000

/* El coste de la iteracion i crece con i (como una matriz triangular) */
static double trabajo(int i)
{
    double s = 0.0;
    for (int k = 0; k < i; k++) s += sin(k * 1e-3);
    return s;
}

int main(void)
{
    double total, t0;
    total = 0.0; t0 = omp_get_wtime();
    #pragma omp parallel for schedule(static) reduction(+:total)
    for (int i = 0; i < N; i++) total += trabajo(i);
    printf("static      : %.3f s\n", omp_get_wtime() - t0);

    total = 0.0; t0 = omp_get_wtime();
    #pragma omp parallel for schedule(static, 1) reduction(+:total)
    for (int i = 0; i < N; i++) total += trabajo(i);
    printf("static, 1   : %.3f s\n", omp_get_wtime() - t0);

    total = 0.0; t0 = omp_get_wtime();
    #pragma omp parallel for schedule(dynamic, 16) reduction(+:total)
    for (int i = 0; i < N; i++) total += trabajo(i);
    printf("dynamic, 16 : %.3f s\n", omp_get_wtime() - t0);

    total = 0.0; t0 = omp_get_wtime();
    #pragma omp parallel for schedule(guided) reduction(+:total)
    for (int i = 0; i < N; i++) total += trabajo(i);
    printf("guided      : %.3f s   (total = %.3f)\n",
           omp_get_wtime() - t0, total);
    return 0;
}
