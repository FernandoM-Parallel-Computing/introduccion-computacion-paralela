/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.4.2. Operaciones no bloqueantes
   Listado 4.8 (repositorio: introduccion-computacion-paralela) */

/* no_bloqueante.c - Intercambio con vecinos solapando calculo y comunicacion */
#include <stdio.h>
#include <mpi.h>
#define N 1000000

static double local[N];

int main(int argc, char *argv[])
{
    int rank, size;
    double de_izq, de_der, suma = 0.0;
    MPI_Request req[4];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int izq = (rank - 1 + size) % size, der = (rank + 1) % size;
    for (int i = 0; i < N; i++) local[i] = rank + 1.0;

    /* 1. Iniciar recepciones y envios de los valores frontera */
    MPI_Irecv(&de_izq, 1, MPI_DOUBLE, izq, 0, MPI_COMM_WORLD, &req[0]);
    MPI_Irecv(&de_der, 1, MPI_DOUBLE, der, 1, MPI_COMM_WORLD, &req[1]);
    MPI_Isend(&local[0],     1, MPI_DOUBLE, izq, 1, MPI_COMM_WORLD, &req[2]);
    MPI_Isend(&local[N - 1], 1, MPI_DOUBLE, der, 0, MPI_COMM_WORLD, &req[3]);

    /* 2. Calculo interior que no depende de los vecinos (solapamiento) */
    for (int i = 1; i < N - 1; i++) suma += local[i];

    /* 3. Esperar a que terminen las cuatro operaciones */
    MPI_Waitall(4, req, MPI_STATUSES_IGNORE);
    suma += de_izq + de_der;      /* ahora ya se pueden usar los datos */

    printf("P%d: suma interior + fronteras = %.1f\n", rank, suma);
    MPI_Finalize();
    return 0;
}
