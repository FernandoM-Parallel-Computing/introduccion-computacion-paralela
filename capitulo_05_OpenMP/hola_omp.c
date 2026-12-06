/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.1.3. Directivas, cláusulas y compilación
   Listado 5.1 (repositorio: introduccion-computacion-paralela) */

/* hola_omp.c - Primera region paralela con OpenMP */
#include <stdio.h>
#include <omp.h>

int main(void)
{
    printf("Hilo maestro: antes de la region paralela\n");

    #pragma omp parallel              /* fork: se crea un equipo de hilos */
    {
        int id = omp_get_thread_num();      /* identificador del hilo */
        int nh = omp_get_num_threads();     /* hilos del equipo */
        printf("Hola desde el hilo %d de %d\n", id, nh);
    }                                 /* join: barrera implicita */

    printf("Hilo maestro: despues de la region paralela\n");
    return 0;
}
