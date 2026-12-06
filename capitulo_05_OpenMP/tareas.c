/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.6. Paralelismo de tareas: task y taskwait
   Listado 5.10 (repositorio: introduccion-computacion-paralela) */

/* tareas.c - Suma por divide y venceras con tareas OpenMP (OpenMP 3.0) */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define UMBRAL 100000

double suma_rec(const double *v, long ini, long fin)
{
    if (fin - ini <= UMBRAL) {                    /* caso base secuencial */
        double s = 0.0;
        for (long i = ini; i < fin; i++) s += v[i];
        return s;
    }
    long medio = ini + (fin - ini) / 2;
    double izq, der;
    #pragma omp task shared(izq)                  /* tarea hija 1 */
    izq = suma_rec(v, ini, medio);
    #pragma omp task shared(der)                  /* tarea hija 2 */
    der = suma_rec(v, medio, fin);
    #pragma omp taskwait                          /* esperar a ambas */
    return izq + der;
}

int main(void)
{
    long n = 50000000L;
    double *v = malloc(n * sizeof(double)), total;
    for (long i = 0; i < n; i++) v[i] = 0.5;

    double t0 = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single            /* un hilo crea la tarea raiz */
        total = suma_rec(v, 0, n);
    }
    printf("Suma = %.1f (esperado %.1f) en %.3f s con %d hilos\n",
           total, 0.5 * n, omp_get_wtime() - t0, omp_get_max_threads());
    free(v);
    return 0;
}
