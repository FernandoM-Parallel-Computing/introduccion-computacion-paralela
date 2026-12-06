/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 4. Programación con Paso de Mensajes: MPI
   Sección: 4.2. Estructura de un programa MPI en C y las seis rutinas
     esenciales
   Listado 4.1 (repositorio: introduccion-computacion-paralela) */

/* hola_mpi.c - Primer programa MPI: cada proceso se identifica */
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, len;
    char nombre[MPI_MAX_PROCESSOR_NAME];

    MPI_Init(&argc, &argv);                  /* 1. iniciar el entorno MPI */
    MPI_Comm_size(MPI_COMM_WORLD, &size);    /* 2. numero total de procesos */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);    /* 3. identificador (rango) */
    MPI_Get_processor_name(nombre, &len);

    printf("Hola desde el proceso %d de %d (equipo: %s)\n", rank, size, nombre);

    MPI_Finalize();                          /* 4. cerrar el entorno MPI */
    return 0;
}
