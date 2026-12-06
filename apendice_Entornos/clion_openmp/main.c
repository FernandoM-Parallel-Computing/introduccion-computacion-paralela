#include <omp.h>
#include <stdio.h>

int main(void) {
    // Fijamos 4 hilos para la región paralela
    omp_set_num_threads(4);

    // Iniciamos el bloque paralelo con OpenMP
#pragma omp parallel
    {
        int id_hilo = omp_get_thread_num();
        int total_hilos = omp_get_num_threads();

        printf("Hola mundo desde el hilo %d de %d\n", id_hilo, total_hilos);
    }

    return 0;
}
