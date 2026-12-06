/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.2.4. Práctica 4: Esquema maestro-trabajador con reparto
     dinámico
   Listado 8.4 (repositorio: introduccion-computacion-paralela) */

/* p4_maestro_trabajador.c - Practica 4: bolsa de trabajo dinamica.
   El maestro reparte intervalos y los trabajadores cuentan primos. */
#include <stdio.h>
#include <mpi.h>
#define LIMITE   3000000L          /* contar primos menores que LIMITE */
#define BLOQUE   50000L            /* tamano de cada tarea */
#define TAG_TAREA 1
#define TAG_FIN   2

static int es_primo(long n)
{
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (long d = 3; d * d <= n; d += 2) if (n % d == 0) return 0;
    return 1;
}

int main(int argc, char *argv[])
{
    int rank, p;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    double t0 = MPI_Wtime();
    if (rank == 0) {                                     /* ---- maestro ---- */
        long siguiente = 0, total = 0, cuenta;
        int activos = 0, tareas[64] = {0};
        MPI_Status st;
        for (int w = 1; w < p; w++) {           /* una tarea a cada uno */
            MPI_Send(&siguiente, 1, MPI_LONG, w, TAG_TAREA, MPI_COMM_WORLD);
            siguiente += BLOQUE;  activos++;
        }
        while (activos > 0) {
            MPI_Recv(&cuenta, 1, MPI_LONG, MPI_ANY_SOURCE, MPI_ANY_TAG,
                     MPI_COMM_WORLD, &st);
            total += cuenta;  tareas[st.MPI_SOURCE]++;
            if (siguiente < LIMITE) {                    /* mas trabajo */
                MPI_Send(&siguiente, 1, MPI_LONG, st.MPI_SOURCE, TAG_TAREA,
                         MPI_COMM_WORLD);
                siguiente += BLOQUE;
            } else {                                     /* orden de terminar */
                MPI_Send(&siguiente, 1, MPI_LONG, st.MPI_SOURCE, TAG_FIN,
                         MPI_COMM_WORLD);
                activos--;
            }
        }
        printf("Primos < %ld: %ld en %.3f s\n", LIMITE, total,
               MPI_Wtime() - t0);
        for (int w = 1; w < p; w++)
            printf("  trabajador %d: %d tareas\n", w, tareas[w]);
    } else {                                             /* -- trabajador -- */
        long ini;
        MPI_Status st;
        for (;;) {
            MPI_Recv(&ini, 1, MPI_LONG, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &st);
            if (st.MPI_TAG == TAG_FIN) break;
            long cuenta = 0;
            long fin = (ini + BLOQUE < LIMITE) ? ini + BLOQUE : LIMITE;
            for (long n = ini; n < fin; n++) cuenta += es_primo(n);
            MPI_Send(&cuenta, 1, MPI_LONG, 0, TAG_TAREA, MPI_COMM_WORLD);
        }
    }
    MPI_Finalize();
    return 0;
}
