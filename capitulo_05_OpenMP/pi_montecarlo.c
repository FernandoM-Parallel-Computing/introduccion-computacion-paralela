/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.7.1. Cálculo de π por el método de Monte Carlo
   Listado 5.11 (repositorio: introduccion-computacion-paralela) */

/* pi_montecarlo.c - Estimacion de pi por Monte Carlo con OpenMP */
#include <stdio.h>
#include <omp.h>

/* Generador xorshift64: rapido, reproducible y con estado privado por hilo */
static double aleatorio(unsigned long long *s)
{
    *s ^= *s << 13; *s ^= *s >> 7; *s ^= *s << 17;
    return (*s >> 11) * (1.0 / 9007199254740992.0);   /* [0, 1) */
}

int main(void)
{
    const long N = 100000000L;              /* numero de puntos */
    long dentro = 0;
    double t0 = omp_get_wtime();

    #pragma omp parallel reduction(+:dentro)
    {
        /* semilla distinta para cada hilo */
        unsigned long long s = 88172645463325252ULL
                               + 7919ULL * omp_get_thread_num();
        #pragma omp for
        for (long i = 0; i < N; i++) {
            double x = aleatorio(&s), y = aleatorio(&s);
            if (x * x + y * y <= 1.0) dentro++;
        }
    }
    double pi = 4.0 * dentro / N;
    printf("pi ~ %.6f (error %.1e) con %d hilos en %.3f s\n",
           pi, pi - 3.141592653589793, omp_get_max_threads(),
           omp_get_wtime() - t0);
    return 0;
}
