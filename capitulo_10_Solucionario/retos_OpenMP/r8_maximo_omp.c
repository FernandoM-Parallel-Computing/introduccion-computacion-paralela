/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de OpenMP
   Listado 10.8 (repositorio: introduccion-computacion-paralela) */

/* r8_maximo_omp.c - Reto 8: valor maximo de un vector y su posicion.
   Cada hilo busca su maximo local; se combinan con una seccion critica.
   (Compatible con OpenMP 2.0, que no tiene reduction(max:...)). */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

int main(void)
{
    const long n = 40000000L;
    double *v = malloc(n * sizeof(double)), max_glob = -INFINITY;
    long pos_glob = -1;
    for (long i = 0; i < n; i++) v[i] = sin(0.000001 * i) * cos(0.0003 * i);
    double t0 = omp_get_wtime();
    #pragma omp parallel
    {
        double max_loc = -INFINITY;
        long pos_loc = -1;
        #pragma omp for nowait
        for (long i = 0; i < n; i++)
            if (v[i] > max_loc) { max_loc = v[i]; pos_loc = i; }
        #pragma omp critical
        {   /* en caso de empate se conserva la posicion menor */
            if (max_loc > max_glob ||
                (max_loc == max_glob && pos_loc < pos_glob)) {
                max_glob = max_loc;
                pos_glob = pos_loc;
            }
        }
    }
    printf("max = %.10f en la posicion %ld (%d hilos, %.3f s)\n", max_glob,
           pos_glob, omp_get_max_threads(), omp_get_wtime() - t0);
    free(v);
    return 0;
}
