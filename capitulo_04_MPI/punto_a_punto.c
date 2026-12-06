/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.2.3. Envío y recepción punto a punto
   Listado 4.6 (repositorio: introduccion-computacion-paralela) */

/* punto_a_punto.c - El proceso 0 envia un vector al proceso 1 */
#include <stdio.h>
#include <mpi.h>
#define N 8

int main(int argc, char *argv[])
{
    int rank, size, recibidos;
    double v[N];
    MPI_Status estado;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (size < 2) {
        if (rank == 0) printf("Ejecute con al menos 2 procesos\n");
        MPI_Finalize();
        return 1;
    }
    if (rank == 0) {
        for (int i = 0; i < N; i++) v[i] = 1.5 * i;
        /* destino: proceso 1; etiqueta: 99 */
        MPI_Send(v, N, MPI_DOUBLE, 1, 99, MPI_COMM_WORLD);
        printf("P0: enviados %d valores al proceso 1\n", N);
    } else if (rank == 1) {
        MPI_Recv(v, N, MPI_DOUBLE, 0, 99, MPI_COMM_WORLD, &estado);
        MPI_Get_count(&estado, MPI_DOUBLE, &recibidos);
        printf("P1: recibidos %d valores de P%d (etiqueta %d); v[%d] = %.1f\n",
               recibidos, estado.MPI_SOURCE, estado.MPI_TAG, N - 1, v[N - 1]);
    }
    MPI_Finalize();
    return 0;
}
