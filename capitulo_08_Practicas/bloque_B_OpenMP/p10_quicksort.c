/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.3.5. Práctica 10: Paralelismo recursivo con tareas:
     quicksort
   Listado 8.10 (repositorio: introduccion-computacion-paralela) */

/* p10_quicksort.c - Practica 10: quicksort paralelo con tareas OpenMP */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define UMBRAL 10000          /* por debajo: ordenacion secuencial */

static void intercambiar(int *a, int *b) { int t = *a; *a = *b; *b = t; }

static int particion(int *v, int lo, int hi)      /* pivote: elemento central */
{
    int pivote = v[lo + (hi - lo) / 2], i = lo - 1, j = hi + 1;
    for (;;) {
        do i++; while (v[i] < pivote);
        do j--; while (v[j] > pivote);
        if (i >= j) return j;
        intercambiar(&v[i], &v[j]);
    }
}

static void quicksort(int *v, int lo, int hi)
{
    if (lo >= hi) return;
    int m = particion(v, lo, hi);
    if (hi - lo < UMBRAL) {              /* grano grueso: secuencial */
        quicksort(v, lo, m);
        quicksort(v, m + 1, hi);
    } else {
        #pragma omp task                 /* v: firstprivate (puntero) */
        quicksort(v, lo, m);
        #pragma omp task
        quicksort(v, m + 1, hi);
        #pragma omp taskwait
    }
}

int main(int argc, char *argv[])
{
    int n = (argc > 1) ? atoi(argv[1]) : 20000000;
    int *v = malloc(n * sizeof(int));
    unsigned s = 2026u;
    for (int i = 0; i < n; i++) {        /* datos pseudoaleatorios */
        s = 1664525u * s + 1013904223u;
        v[i] = s >> 1;
    }
    double t0 = omp_get_wtime();
    #pragma omp parallel
    #pragma omp single
    quicksort(v, 0, n - 1);
    double t = omp_get_wtime() - t0;
    int ok = 1;
    for (int i = 1; i < n; i++) if (v[i - 1] > v[i]) { ok = 0; break; }
    printf("n = %d, %d hilos: %.3f s, %s\n", n, omp_get_max_threads(), t,
           ok ? "ordenado correctamente" : "ERROR");
    free(v);
    return 0;
}
