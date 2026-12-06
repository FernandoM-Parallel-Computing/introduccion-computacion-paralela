/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de MPI
   Listado 10.1 (repositorio: introduccion-computacion-paralela) */

/* r1_prefijo_mpi.c - Reto 1: suma prefija (acumulada) de un vector
   distribuido. Cada proceso: prefijo local + desplazamiento con MPI_Exscan */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define NLOC 5                         /* elementos por proceso */

int main(int argc, char *argv[])
{
    int rank, p;
    long v[NLOC], suma_local = 0, desplazamiento = 0;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    for (int i = 0; i < NLOC; i++) v[i] = rank * NLOC + i + 1;  /* 1,2,3.. */

    /* 1. Prefijo local y suma total del bloque */
    for (int i = 1; i < NLOC; i++) v[i] += v[i - 1];
    suma_local = v[NLOC - 1];

    /* 2. Suma de los bloques anteriores (el proceso 0 no recibe nada) */
    MPI_Exscan(&suma_local, &desplazamiento, 1, MPI_LONG, MPI_SUM,
               MPI_COMM_WORLD);
    if (rank == 0) desplazamiento = 0;

    /* 3. Corregir el prefijo local */
    for (int i = 0; i < NLOC; i++) v[i] += desplazamiento;

    long ultimo = rank * NLOC + NLOC;          /* ultimo indice global */
    printf("P%d: prefijo[%ld] = %ld (esperado %ld)\n",
           rank, ultimo, v[NLOC - 1], ultimo * (ultimo + 1) / 2);
    MPI_Finalize();
    return 0;
}
