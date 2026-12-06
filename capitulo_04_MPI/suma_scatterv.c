/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.7.3. Suma de un vector con reparto por bloques irregulares
   Listado 4.13 (repositorio: introduccion-computacion-paralela) */

/* suma_scatterv.c - Suma de un vector repartido por bloques con Scatterv */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, n = 1000003;            /* n no es multiplo de p */
    double *v = NULL;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int *cuenta = malloc(size * sizeof(int));
    int *despl  = malloc(size * sizeof(int));
    for (int r = 0, ini = 0; r < size; r++) {   /* bloques equilibrados */
        cuenta[r] = n / size + (r < n % size ? 1 : 0);
        despl[r] = ini;
        ini += cuenta[r];
    }
    if (rank == 0) {                              /* solo P0 tiene el vector */
        v = malloc(n * sizeof(double));
        for (int i = 0; i < n; i++) v[i] = 1.0 / (i + 1.0);
    }
    double *trozo = malloc(cuenta[rank] * sizeof(double));
    MPI_Scatterv(v, cuenta, despl, MPI_DOUBLE, trozo, cuenta[rank], MPI_DOUBLE,
                 0, MPI_COMM_WORLD);

    double parcial = 0.0, total = 0.0;
    for (int i = 0; i < cuenta[rank]; i++) parcial += trozo[i];
    MPI_Reduce(&parcial, &total, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    printf("P%d: %d elementos, suma parcial = %.6f\n",
           rank, cuenta[rank], parcial);
    if (rank == 0) printf("Suma total (serie armonica H_n) = %.6f\n", total);
    free(trozo); free(cuenta); free(despl); free(v);
    MPI_Finalize();
    return 0;
}
