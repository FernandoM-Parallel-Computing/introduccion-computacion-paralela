/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.3.4. Práctica 9: Planificación de bucles irregulares con el
     conjunto de Mandelbrot
   Listado 8.9 (repositorio: introduccion-computacion-paralela) */

/* p9_mandelbrot.c - Practica 9: conjunto de Mandelbrot con distintas
   planificaciones (schedule) y escritura de la imagen en formato PGM */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define W 1200
#define H 800
#define MAXIT 2000

static unsigned char img[H][W];

static int iteraciones(double cr, double ci)
{
    double zr = 0.0, zi = 0.0;
    int k = 0;
    while (k < MAXIT && zr * zr + zi * zi < 4.0) {
        double t = zr * zr - zi * zi + cr;
        zi = 2.0 * zr * zi + ci;
        zr = t;
        k++;
    }
    return k;
}

static double generar(omp_sched_t tipo, int trozo)
{
    omp_set_schedule(tipo, trozo);      /* lo usa schedule(runtime) */
    double t0 = omp_get_wtime();
    #pragma omp parallel for schedule(runtime)
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int k = iteraciones(-2.2 + 3.2 * x / W, -0.4 + 1.6 * y / H);
            img[y][x] = (k == MAXIT) ? 0 : (unsigned char)(255 - (k * 8) % 256);
        }
    return omp_get_wtime() - t0;
}

int main(void)
{
    printf("%d hilos\n", omp_get_max_threads());
    printf("static     : %.3f s\n", generar(omp_sched_static, 0));
    printf("static, 1  : %.3f s\n", generar(omp_sched_static, 1));
    printf("dynamic, 4 : %.3f s\n", generar(omp_sched_dynamic, 4));
    printf("guided     : %.3f s\n", generar(omp_sched_guided, 0));
    FILE *f = fopen("mandelbrot.pgm", "wb");   /* escala de grises */
    fprintf(f, "P5\n%d %d\n255\n", W, H);
    fwrite(img, 1, sizeof(img), f);
    fclose(f);
    printf("Imagen guardada en mandelbrot.pgm\n");
    return 0;
}
