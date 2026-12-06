/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.3.2. Práctica 7: Integración numérica y curva de
     aceleración
   Listado 8.7 (repositorio: introduccion-computacion-paralela) */

/* p7_pi_escalado.c - Practica 7: integracion de pi y tabla de
   aceleracion y eficiencia para 1, 2, 4, ... hilos */
#include <stdio.h>
#include <omp.h>

static double calcular_pi(long n)
{
    double h = 1.0 / n, suma = 0.0;
    #pragma omp parallel for reduction(+:suma)
    for (long i = 0; i < n; i++) {
        double x = h * (i + 0.5);
        suma += 4.0 / (1.0 + x * x);
    }
    return suma * h;
}

int main(void)
{
    const long n = 400000000L;
    double t1 = 0.0;
    printf("%6s %10s %10s %10s %16s\n",
           "hilos", "tiempo(s)", "S_p", "E_p", "pi");
    for (int h = 1; h <= 2 * omp_get_num_procs(); h *= 2) {
        omp_set_num_threads(h);
        double t0 = omp_get_wtime();
        double pi = calcular_pi(n);
        double t = omp_get_wtime() - t0;
        if (h == 1) t1 = t;
        printf("%6d %10.3f %10.2f %10.2f %16.12f\n",
               h, t, t1 / t, t1 / t / h, pi);
    }
    return 0;
}
