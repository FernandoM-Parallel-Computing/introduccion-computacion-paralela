/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.7.2. Cálculo de π por integración numérica
   Listado 4.12 (repositorio: introduccion-computacion-paralela) */

/* pi_mpi.c - Calculo de pi por integracion numerica con Bcast y Reduce */
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    long n = 0;
    double pi_local = 0.0, pi = 0.0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) n = 100000000L;                 /* numero de rectangulos */
    MPI_Bcast(&n, 1, MPI_LONG, 0, MPI_COMM_WORLD); /* todos conocen n */

    double t0 = MPI_Wtime();
    double h = 1.0 / (double)n;
    for (long i = rank; i < n; i += size) {        /* reparto ciclico */
        double x = h * ((double)i + 0.5);          /* punto medio */
        pi_local += 4.0 / (1.0 + x * x);
    }
    pi_local *= h;

    MPI_Reduce(&pi_local, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    double t = MPI_Wtime() - t0;

    if (rank == 0)
        printf("pi ~ %.12f  (error %.2e)  con %d procesos en %.3f s\n",
               pi, pi - 3.141592653589793, size, t);
    MPI_Finalize();
    return 0;
}
