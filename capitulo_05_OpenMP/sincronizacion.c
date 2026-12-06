/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.4.2. Directivas de sincronización
   Listado 5.8 (repositorio: introduccion-computacion-paralela) */

/* sincronizacion.c - Coste de critical, atomic y reduction */
#include <stdio.h>
#include <omp.h>
#define N 20000000

int main(void)
{
    double t0;
    long c1 = 0, c2 = 0, c3 = 0;

    t0 = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp critical          /* exclusion mutua general */
        c1++;
    }
    printf("critical : %ld en %.3f s\n", c1, omp_get_wtime() - t0);

    t0 = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp atomic            /* actualizacion atomica por hardware */
        c2++;
    }
    printf("atomic   : %ld en %.3f s\n", c2, omp_get_wtime() - t0);

    t0 = omp_get_wtime();
    #pragma omp parallel for reduction(+:c3)   /* copias privadas */
    for (int i = 0; i < N; i++)
        c3++;
    printf("reduction: %ld en %.3f s\n", c3, omp_get_wtime() - t0);
    return 0;
}
