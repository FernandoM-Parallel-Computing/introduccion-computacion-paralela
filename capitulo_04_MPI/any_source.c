/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.3.3. La estructura MPI_Status
   Listado 4.7 (repositorio: introduccion-computacion-paralela) */

/* any_source.c - El proceso 0 recibe resultados en orden de llegada */
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank != 0) {
        long resultado = 0;               /* trabajo de coste variable */
        for (long i = 1; i <= 2000000L * rank; i++) resultado += i % 7;
        MPI_Send(&resultado, 1, MPI_LONG, 0, rank, MPI_COMM_WORLD);
    } else {
        for (int k = 1; k < size; k++) {
            long r;
            MPI_Status st;
            MPI_Recv(&r, 1, MPI_LONG, MPI_ANY_SOURCE, MPI_ANY_TAG,
                     MPI_COMM_WORLD, &st);
            printf("Recibido de P%d (etiqueta %d): %ld\n",
                   st.MPI_SOURCE, st.MPI_TAG, r);
        }
    }
    MPI_Finalize();
    return 0;
}
