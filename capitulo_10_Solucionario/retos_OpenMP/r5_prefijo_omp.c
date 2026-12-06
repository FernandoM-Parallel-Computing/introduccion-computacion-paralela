/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de OpenMP
   Listado 10.5 (repositorio: introduccion-computacion-paralela) */

/* r5_prefijo_omp.c - Reto 5: suma prefija paralela en dos pasadas.
   1) cada hilo acumula su bloque; 2) se calculan los desplazamientos;
   3) cada hilo suma su desplazamiento a su bloque. */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(void)
{
    const long n = 50000000L;
    long *v = malloc(n * sizeof(long)), *desp = NULL;
    for (long i = 0; i < n; i++) v[i] = 1;      /* prefijo esperado: i+1 */
    double t0 = omp_get_wtime();
    #pragma omp parallel
    {
        int id = omp_get_thread_num(), nh = omp_get_num_threads();
        #pragma omp single
        desp = calloc(nh + 1, sizeof(long));
        long ini = n * id / nh, fin = n * (id + 1) / nh;  /* bloque del hilo */
        for (long i = ini + 1; i < fin; i++) v[i] += v[i - 1];  /* pasada 1 */
        desp[id + 1] = (fin > ini) ? v[fin - 1] : 0;
        #pragma omp barrier
        #pragma omp single                         /* prefijo de los totales */
        for (int h = 1; h <= nh; h++) desp[h] += desp[h - 1];
        for (long i = ini; i < fin; i++) v[i] += desp[id];   /* pasada 2 */
    }
    double t = omp_get_wtime() - t0;
    int ok = 1;
    for (long i = 0; i < n; i++) if (v[i] != i + 1) { ok = 0; break; }
    printf("%d hilos: %.3f s, %s (v[n-1] = %ld)\n", omp_get_max_threads(), t,
           ok ? "correcto" : "ERROR", v[n - 1]);
    free(v); free(desp);
    return 0;
}
