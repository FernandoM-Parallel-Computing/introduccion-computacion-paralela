/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de MPI
   Listado 10.2 (repositorio: introduccion-computacion-paralela) */

/* r2_parimpar_mpi.c - Reto 2: ordenacion por transposicion par-impar.
   Cada proceso ordena su bloque y, en p fases, intercambia con un vecino
   y se queda con la mitad menor o mayor de la mezcla. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>
#define NLOC 100000

static int cmp(const void *a, const void *b)
{ int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }

/* Mezcla los bloques a y b (ordenados) y deja en a la mitad pedida */
static void mezclar(int *a, const int *b, int n, int menores, int *tmp)
{
    if (menores) {
        for (int i = 0, j = 0, k = 0; k < n; k++)
            tmp[k] = (j >= n || (i < n && a[i] <= b[j])) ? a[i++] : b[j++];
    } else {
        for (int i = n - 1, j = n - 1, k = n - 1; k >= 0; k--)
            tmp[k] = (j < 0 || (i >= 0 && a[i] >= b[j])) ? a[i--] : b[j--];
    }
    memcpy(a, tmp, n * sizeof(int));
}

int main(int argc, char *argv[])
{
    int rank, p;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int *a = malloc(NLOC * sizeof(int)), *b = malloc(NLOC * sizeof(int));
    int *tmp = malloc(NLOC * sizeof(int));
    srand(17 + rank);
    for (int i = 0; i < NLOC; i++) a[i] = rand() % 1000000;
    qsort(a, NLOC, sizeof(int), cmp);                   /* orden local */

    for (int fase = 0; fase < p; fase++) {
        /* fase par: parejas (0,1),(2,3)...; impar: (1,2),(3,4)... */
        int socio = (fase % 2 == rank % 2) ? rank + 1 : rank - 1;
        if (socio < 0 || socio >= p) continue;          /* sin pareja */
        MPI_Sendrecv(a, NLOC, MPI_INT, socio, 0, b, NLOC, MPI_INT, socio, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        mezclar(a, b, NLOC, rank < socio, tmp);
    }
    /* Comprobacion: bloque ordenado y frontera con el vecino derecho */
    int ok = 1, primero_der;
    for (int i = 1; i < NLOC; i++) if (a[i - 1] > a[i]) ok = 0;
    int izq = rank > 0 ? rank - 1 : MPI_PROC_NULL;
    int der = rank < p - 1 ? rank + 1 : MPI_PROC_NULL;
    MPI_Sendrecv(&a[0], 1, MPI_INT, izq, 1, &primero_der, 1, MPI_INT, der, 1,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    if (rank < p - 1 && a[NLOC - 1] > primero_der) ok = 0;
    int todo_ok;
    MPI_Reduce(&ok, &todo_ok, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);
    if (rank == 0) printf("%d procesos x %d datos: %s\n", p, NLOC,
                          todo_ok ? "ordenado globalmente" : "ERROR");
    free(a); free(b); free(tmp);
    MPI_Finalize();
    return 0;
}
