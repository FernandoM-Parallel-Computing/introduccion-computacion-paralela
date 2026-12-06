/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.3.2. La construcción sections
   Listado 5.6 (repositorio: introduccion-computacion-paralela) */

/* secciones.c - Paralelismo de tareas con sections */
#include <stdio.h>
#include <math.h>
#include <omp.h>
#define N 5000000

static double v[N];

int main(void)
{
    double suma = 0.0, maximo = -1e300, norma = 0.0;
    for (int i = 0; i < N; i++) v[i] = sin(0.001 * i);

    #pragma omp parallel sections
    {
        #pragma omp section
        { for (int i = 0; i < N; i++) suma += v[i];
          printf("Suma calculada por el hilo %d\n", omp_get_thread_num()); }
        #pragma omp section
        { for (int i = 0; i < N; i++) if (v[i] > maximo) maximo = v[i];
          printf("Maximo calculado por el hilo %d\n", omp_get_thread_num()); }
        #pragma omp section
        { for (int i = 0; i < N; i++) norma += v[i] * v[i];
          printf("Norma calculada por el hilo %d\n", omp_get_thread_num()); }
    }
    printf("suma = %.4f, maximo = %.4f, norma = %.4f\n",
           suma, maximo, sqrt(norma));
    return 0;
}
