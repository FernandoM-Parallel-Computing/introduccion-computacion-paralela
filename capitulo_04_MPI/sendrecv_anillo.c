/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.5.2. Técnicas de prevención
   Listado 4.10 (repositorio: introduccion-computacion-paralela) */

/* sendrecv_anillo.c - Desplazamiento circular seguro con MPI_Sendrecv */
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, recibido;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int derecha   = (rank + 1) % size;          /* vecino al que envio */
    int izquierda = (rank - 1 + size) % size;   /* vecino del que recibo */
    int valor = 100 + rank;

    /* Envio y recepcion combinados: MPI evita el interbloqueo */
    MPI_Sendrecv(&valor,    1, MPI_INT, derecha,   0,
                 &recibido, 1, MPI_INT, izquierda, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    printf("P%d: envio %d a P%d y recibio %d de P%d\n",
           rank, valor, derecha, recibido, izquierda);
    MPI_Finalize();
    return 0;
}
