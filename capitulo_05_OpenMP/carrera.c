/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 5. Programación en Memoria Compartida: OpenMP
   Sección: 5.2.2. Condiciones de carrera
   Listado 5.4 (repositorio: introduccion-computacion-paralela) */

/* carrera.c - Condicion de carrera en un histograma compartido */
#include <stdio.h>
#include <omp.h>
#define N 10000000

int main(void)
{
    long hist_mal[4] = {0}, hist_bien[4] = {0}, suma = 0;

    /* INCORRECTO: varios hilos incrementan a la vez las mismas casillas */
    #pragma omp parallel for
    for (int i = 0; i < N; i++)
        hist_mal[i % 4]++;

    /* CORRECTO: cada incremento se realiza de forma atomica */
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        #pragma omp atomic
        hist_bien[i % 4]++;
    }

    /* CORRECTO Y EFICIENTE para un escalar: copias privadas + combinacion */
    #pragma omp parallel for reduction(+:suma)
    for (int i = 0; i < N; i++)
        suma += i % 4;

    printf("Esperado en cada casilla: %d\n", N / 4);
    printf("Sin proteccion: %ld %ld %ld %ld\n",
           hist_mal[0], hist_mal[1], hist_mal[2], hist_mal[3]);
    printf("Con atomic:     %ld %ld %ld %ld\n",
           hist_bien[0], hist_bien[1], hist_bien[2], hist_bien[3]);
    printf("Suma con reduction: %ld (esperado %ld)\n", suma, 6L * (N / 4));
    return 0;
}
