/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.2.1. Variables compartidas y privadas
   Listado 5.3 (repositorio: introduccion-computacion-paralela) */

/* alcance.c - Efecto de las clausulas shared, private y firstprivate */
#include <stdio.h>
#include <omp.h>

int main(void)
{
    int a = 10, b = 20, c = 30;
    omp_set_num_threads(4);

    #pragma omp parallel shared(a) private(b) firstprivate(c)
    {
        int id = omp_get_thread_num();   /* declarada dentro: privada */
        b = id;          /* private: copia sin inicializar, se asigna aqui */
        c = c + id;      /* firstprivate: copia inicializada con 30 */
        if (id == 0) a = 99;  /* shared: una unica variable para todos */
        #pragma omp barrier
        printf("Hilo %d: a = %d, b = %d, c = %d\n", id, a, b, c);
    }
    /* Tras la region: a conserva el cambio; b y c, su valor original */
    printf("Fuera: a = %d, b = %d, c = %d\n", a, b, c);
    return 0;
}
