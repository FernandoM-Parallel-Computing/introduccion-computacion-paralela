/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de MPI
   Listado 10.4 (repositorio: introduccion-computacion-paralela) */

/* r4_histograma_mpi.c - Reto 4: histograma distribuido. Cada proceso
   genera sus datos, calcula un histograma local y se suman con Reduce. */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define CLASES 8

int main(int argc, char *argv[])
{
    int rank, p;
    long n_total = 0, local[CLASES] = {0}, global[CLASES];
    double minimo = 0.0, maximo = 0.0;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    if (rank == 0) { n_total = 8000000; minimo = 0.0; maximo = 1.0; }
    /* 1. Difundir los parametros del histograma */
    MPI_Bcast(&n_total, 1, MPI_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&minimo, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(&maximo, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    /* 2. Cada proceso genera y clasifica su parte (media de 2 uniformes) */
    long n_loc = n_total / p + (rank < n_total % p);
    srand(1000 + rank);
    double ancho = (maximo - minimo) / CLASES;
    for (long i = 0; i < n_loc; i++) {
        double u1 = (double)rand() / RAND_MAX, u2 = (double)rand() / RAND_MAX;
        double x = 0.5 * (u1 + u2);
        int c = (int)((x - minimo) / ancho);
        if (c == CLASES) c = CLASES - 1;
        local[c]++;
    }
    /* 3. Sumar los histogramas locales elemento a elemento */
    MPI_Reduce(local, global, CLASES, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        long suma = 0;
        for (int c = 0; c < CLASES; c++) {
            printf("[%.3f, %.3f) %8ld ", minimo + c * ancho,
                   minimo + (c + 1) * ancho, global[c]);
            for (long k = 0; k < global[c] * 60 / n_total; k++) putchar('#');
            putchar('\n');
            suma += global[c];
        }
        printf("Total: %ld datos (esperado %ld)\n", suma, n_total);
    }
    MPI_Finalize();
    return 0;
}
