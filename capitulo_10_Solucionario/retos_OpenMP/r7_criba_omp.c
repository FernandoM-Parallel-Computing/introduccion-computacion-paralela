/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de OpenMP
   Listado 10.7 (repositorio: introduccion-computacion-paralela) */

/* r7_criba_omp.c - Reto 7: criba de Eratostenes segmentada en paralelo.
   Los primos hasta sqrt(N) se calculan antes; cada hilo criba segmentos. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>
#define SEG 32768                                   /* tamano de segmento */

int main(void)
{
    const long N = 100000000L;
    long raiz = (long)sqrt((double)N), np = 0, total = 0;
    char *peq = calloc(raiz + 1, 1);                /* criba pequena */
    long *primos = malloc((raiz + 1) * sizeof(long));
    for (long i = 2; i <= raiz; i++)
        if (!peq[i]) {
            primos[np++] = i;
            for (long j = i * i; j <= raiz; j += i) peq[j] = 1;
        }
    double t0 = omp_get_wtime();
    #pragma omp parallel reduction(+:total)
    {
        char marca[SEG];                             /* privado de cada hilo */
        #pragma omp for schedule(dynamic)
        for (long ini = 0; ini <= N; ini += SEG) {
            long fin = (ini + SEG - 1 < N) ? ini + SEG - 1 : N;
            memset(marca, 0, SEG);
            for (long k = 0; k < np; k++) {
                long pr = primos[k], m = (ini + pr - 1) / pr * pr;
                if (m < pr * pr) m = pr * pr;
                for (long j = m; j <= fin; j += pr) marca[j - ini] = 1;
            }
            for (long x = (ini < 2 ? 2 : ini); x <= fin; x++)
                total += !marca[x - ini];
        }
    }
    printf("Primos <= %ld: %ld (%d hilos, %.3f s)\n", N, total,
           omp_get_max_threads(), omp_get_wtime() - t0);
    free(peq); free(primos);
    return 0;
}
