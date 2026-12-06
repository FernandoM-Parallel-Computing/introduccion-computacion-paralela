/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.2.5. Práctica 5: Ecuación del calor con intercambio de
     fronteras
   Listado 8.5 (repositorio: introduccion-computacion-paralela) */

/* p5_calor.c - Practica 5: ecuacion del calor 1D (metodo de Jacobi) con
   intercambio de celdas fantasma (halo) y criterio de parada global */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, p, N = (argc > 1) ? atoi(argv[1]) : 400;   /* puntos totales */
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int nloc = N / p + (rank < N % p);     /* puntos de este proceso */
    double *u = calloc(nloc + 2, sizeof(double));   /* +2 celdas fantasma */
    double *un = calloc(nloc + 2, sizeof(double));
    int izq = (rank > 0) ? rank - 1 : -1, der = (rank < p - 1) ? rank + 1 : -1;
    if (rank == 0)     u[0] = un[0] = 100.0;          /* extremo caliente */
    if (rank == p - 1) u[nloc + 1] = un[nloc + 1] = 0.0;  /* extremo frio */

    double dif = 1.0;
    int it = 0;
    while (dif > 1e-4 && it < 500000) {
        /* 1. intercambio de fronteras con los vecinos (si existen) */
        if (izq >= 0)
            MPI_Sendrecv(&u[1], 1, MPI_DOUBLE, izq, 0, &u[0], 1, MPI_DOUBLE,
                         izq, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        if (der >= 0)
            MPI_Sendrecv(&u[nloc], 1, MPI_DOUBLE, der, 0, &u[nloc + 1], 1,
                         MPI_DOUBLE, der, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        /* 2. actualizacion de Jacobi y maxima diferencia local */
        double dloc = 0.0;
        for (int i = 1; i <= nloc; i++) {
            un[i] = 0.5 * (u[i - 1] + u[i + 1]);
            dloc = fmax(dloc, fabs(un[i] - u[i]));
        }
        for (int i = 1; i <= nloc; i++) u[i] = un[i];
        /* 3. cada 100 iteraciones, comprobar la convergencia global */
        if (++it % 100 == 0)
            MPI_Allreduce(&dloc, &dif, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
    }
    if (rank == 0)
        printf("p = %d: %d iteraciones, diferencia final %.1e, u[1] = %.3f\n",
               p, it, dif, u[1]);
    free(u); free(un);
    MPI_Finalize();
    return 0;
}
