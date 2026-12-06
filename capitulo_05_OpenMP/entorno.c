/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.5. Rutinas de tiempo de ejecución y variables de entorno
   Listado 5.9 (repositorio: introduccion-computacion-paralela) */

/* entorno.c - Rutinas de consulta y control del entorno OpenMP */
#include <stdio.h>
#include <omp.h>

int main(void)
{
    printf("Procesadores disponibles : %d\n", omp_get_num_procs());
    printf("Hilos maximos por defecto: %d\n", omp_get_max_threads());
    printf("Dentro de region paralela: %d\n", omp_in_parallel());

    omp_set_num_threads(3);           /* prioridad sobre OMP_NUM_THREADS */
    #pragma omp parallel
    {
        #pragma omp single                  /* solo un hilo imprime */
        printf("Equipo de %d hilos (en paralelo: %d)\n",
               omp_get_num_threads(), omp_in_parallel());
    }

    #pragma omp parallel num_threads(2)   /* la clausula tiene prioridad */
    {
        #pragma omp master
        printf("Region con num_threads: %d hilos\n", omp_get_num_threads());
    }
    printf("Resolucion del reloj: %.1e s\n", omp_get_wtick());
    return 0;
}
