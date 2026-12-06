/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.7.1. Paso de testigo en anillo
   Listado 4.11 (repositorio: introduccion-computacion-paralela) */

/* testigo_anillo.c - Un testigo recorre el anillo de procesos varias vueltas */
#include <stdio.h>
#include <mpi.h>
#define VUELTAS 3

int main(int argc, char *argv[])
{
    int rank, size, testigo = 0;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int sig = (rank + 1) % size, ant = (rank - 1 + size) % size;

    double t0 = MPI_Wtime();
    for (int v = 0; v < VUELTAS; v++) {
        if (rank == 0) {
            testigo++;                               /* P0 inicia la vuelta */
            MPI_Send(&testigo, 1, MPI_INT, sig, 0, MPI_COMM_WORLD);
            MPI_Recv(&testigo, 1, MPI_INT, ant, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            printf("Vuelta %d completada: testigo = %d\n", v + 1, testigo);
        } else {
            MPI_Recv(&testigo, 1, MPI_INT, ant, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            testigo++;                               /* cada proceso suma 1 */
            MPI_Send(&testigo, 1, MPI_INT, sig, 0, MPI_COMM_WORLD);
        }
    }
    double t = MPI_Wtime() - t0;
    if (rank == 0)
        printf("%d vueltas en %.6f s (%.2f us por mensaje)\n",
               VUELTAS, t, 1e6 * t / (VUELTAS * size));
    MPI_Finalize();
    return 0;
}
