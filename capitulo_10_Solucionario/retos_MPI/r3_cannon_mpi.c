/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de MPI
   Listado 10.3 (repositorio: introduccion-computacion-paralela) */

/* r3_cannon_mpi.c - Reto 3: algoritmo de Cannon en una malla q x q.
   Cada proceso guarda un bloque de A, B y C; los bloques de A rotan
   hacia la izquierda y los de B hacia arriba en cada uno de los q pasos. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, p, n = (argc > 1) ? atoi(argv[1]) : 480;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int q = (int)(sqrt((double)p) + 0.5);
    if (q * q != p || n % q != 0) {
        if (rank == 0)
            printf("p debe ser un cuadrado y n multiplo de sqrt(p)\n");
        MPI_Finalize();
        return 1;
    }
    int b = n / q, fila = rank / q, col = rank % q, nb = b * b;
    double *A = malloc(nb * sizeof(double)), *B = malloc(nb * sizeof(double));
    double *C = calloc(nb, sizeof(double)), *tmp = malloc(nb * sizeof(double));
    /* Bloques: A(i,j) = i + j global, B = identidad -> C debe ser igual a A */
    for (int i = 0; i < b; i++)
        for (int j = 0; j < b; j++) {
            int gi = fila * b + i, gj = col * b + j;
            A[i * b + j] = gi + gj;
            B[i * b + j] = (gi == gj) ? 1.0 : 0.0;
        }
    #define RANGO(f, c) ((((f) + q) % q) * q + (((c) + q) % q))
    /* Alineamiento inicial: A se desplaza 'fila' posiciones a la izquierda,
       B se desplaza 'col' posiciones hacia arriba */
    MPI_Sendrecv(A, nb, MPI_DOUBLE, RANGO(fila, col - fila), 0, tmp, nb,
                 MPI_DOUBLE, RANGO(fila, col + fila), 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
    double *t = A; A = tmp; tmp = t;
    MPI_Sendrecv(B, nb, MPI_DOUBLE, RANGO(fila - col, col), 1, tmp, nb,
                 MPI_DOUBLE, RANGO(fila + col, col), 1, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);
    t = B; B = tmp; tmp = t;
    for (int paso = 0; paso < q; paso++) {
        for (int i = 0; i < b; i++)                  /* C += A * B (local) */
            for (int k = 0; k < b; k++)
                for (int j = 0; j < b; j++)
                    C[i * b + j] += A[i * b + k] * B[k * b + j];
        MPI_Sendrecv(A, nb, MPI_DOUBLE, RANGO(fila, col - 1), 2, tmp, nb,
                     MPI_DOUBLE, RANGO(fila, col + 1), 2, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);          /* A: rotar a la izquierda */
        t = A; A = tmp; tmp = t;
        MPI_Sendrecv(B, nb, MPI_DOUBLE, RANGO(fila - 1, col), 3, tmp, nb,
                     MPI_DOUBLE, RANGO(fila + 1, col), 3, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);          /* B: rotar hacia arriba */
        t = B; B = tmp; tmp = t;
    }
    double err = 0.0, err_max;           /* C debe ser igual a A original */
    for (int i = 0; i < b; i++)
        for (int j = 0; j < b; j++)
            err = fmax(err, fabs(C[i * b + j] - (fila * b + i + col * b + j)));
    MPI_Reduce(&err, &err_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    if (rank == 0)
        printf("Cannon n=%d, malla %dx%d: error maximo = %g\n",
               n, q, q, err_max);
    free(A); free(B); free(C); free(tmp);
    MPI_Finalize();
    return 0;
}
