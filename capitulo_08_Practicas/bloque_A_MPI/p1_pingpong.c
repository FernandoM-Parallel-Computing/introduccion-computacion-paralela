/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.2.1. Práctica 1: Comunicación punto a punto y medida de
     latencia y ancho de banda
   Listado 8.1 (repositorio: introduccion-computacion-paralela) */

/* p1_pingpong.c - Practica 1: latencia y ancho de banda con un ping-pong */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define REPS 200

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (size != 2) {
        if (rank == 0) printf("Esta practica se ejecuta con 2 procesos\n");
        MPI_Finalize();
        return 1;
    }
    char *buf = malloc(1 << 22);                     /* hasta 4 MB */
    if (rank == 0) printf("%10s %14s %14s\n", "bytes", "tiempo (us)", "MB/s");

    for (int m = 1; m <= (1 << 22); m *= 4) {
        MPI_Barrier(MPI_COMM_WORLD);
        double t0 = MPI_Wtime();
        for (int r = 0; r < REPS; r++) {
            if (rank == 0) {                         /* ping */
                MPI_Send(buf, m, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
                MPI_Recv(buf, m, MPI_CHAR, 1, 0, MPI_COMM_WORLD,
                         MPI_STATUS_IGNORE);
            } else {                                 /* pong */
                MPI_Recv(buf, m, MPI_CHAR, 0, 0, MPI_COMM_WORLD,
                         MPI_STATUS_IGNORE);
                MPI_Send(buf, m, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
            }
        }
        double t = (MPI_Wtime() - t0) / (2.0 * REPS);   /* un solo sentido */
        if (rank == 0)
            printf("%10d %14.2f %14.1f\n", m, t * 1e6, m / t / 1e6);
    }
    free(buf);
    MPI_Finalize();
    return 0;
}
