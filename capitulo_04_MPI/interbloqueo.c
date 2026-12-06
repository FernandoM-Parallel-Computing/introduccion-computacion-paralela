/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.5.2. Técnicas de prevención
   Listado 4.9 (repositorio: introduccion-computacion-paralela) */

/* interbloqueo.c - Intercambio entre P0 y P1: version segura por orden */
#include <stdio.h>
#include <mpi.h>
#define N 100000          /* mensaje grande: MPI_Send puede bloquearse */

static double a[N], b[N];

int main(int argc, char *argv[])
{
    int rank, otro;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    otro = 1 - rank;                       /* ejecutar con 2 procesos */
    for (int i = 0; i < N; i++) a[i] = rank;

    /* INCORRECTO (puede bloquearse): ambos envian y luego reciben
       MPI_Send(a, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD);
       MPI_Recv(b, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD,
                MPI_STATUS_IGNORE); */

    if (rank == 0) {                       /* CORRECTO: orden asimetrico */
        MPI_Send(a, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD);
        MPI_Recv(b, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
    } else {
        MPI_Recv(b, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
        MPI_Send(a, N, MPI_DOUBLE, otro, 0, MPI_COMM_WORLD);
    }
    printf("P%d recibio datos de P%d: b[0] = %.0f\n", rank, otro, b[0]);
    MPI_Finalize();
    return 0;
}
