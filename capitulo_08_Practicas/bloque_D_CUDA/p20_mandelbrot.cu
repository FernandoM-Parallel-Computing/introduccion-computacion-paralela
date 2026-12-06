/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.5.5. Práctica 20: El conjunto de Mandelbrot en la GPU
   Listado 8.20 (repositorio: introduccion-computacion-paralela) */

/* p20_mandelbrot.cu - Practica 20: conjunto de Mandelbrot en la GPU con
   un hilo por pixel; compara float y double y la version de la CPU */
#include <cstdio>
#include <cstdlib>
#include <ctime>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef W
#define W 1200                       /* mismos parametros que la Practica 9 */
#endif
#ifndef H
#define H 800
#endif
#define MAXIT 2000

template <typename T>                /* el mismo kernel en float y double */
__global__ void mandel(unsigned char *img)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    if (x >= W || y >= H) return;
    T cr = (T)-2.2 + (T)3.2 * x / W, ci = (T)-0.4 + (T)1.6 * y / H;
    T zr = 0, zi = 0;
    int k = 0;
    while (k < MAXIT && zr * zr + zi * zi < (T)4) {
        T t = zr * zr - zi * zi + cr;
        zi = (T)2 * zr * zi + ci;
        zr = t;
        k++;
    }
    img[y * W + x] = (k == MAXIT) ? 0 : (unsigned char)(255 - (k * 8) % 256);
}

static void mandel_cpu(unsigned char *img)       /* referencia secuencial */
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            double cr = -2.2 + 3.2 * x / W, ci = -0.4 + 1.6 * y / H;
            double zr = 0.0, zi = 0.0;
            int k = 0;
            while (k < MAXIT && zr * zr + zi * zi < 4.0) {
                double t = zr * zr - zi * zi + cr;
                zi = 2.0 * zr * zi + ci;
                zr = t;
                k++;
            }
            img[y * W + x] = (k == MAXIT) ? 0
                           : (unsigned char)(255 - (k * 8) % 256);
        }
}

int main(void)
{
    unsigned char *cpu = (unsigned char *)malloc(W * H);
    unsigned char *gpu_f = (unsigned char *)malloc(W * H);
    unsigned char *gpu_d = (unsigned char *)malloc(W * H);
    unsigned char *dimg;
    CHECK(cudaMalloc(&dimg, W * H));
    dim3 hilos(16, 16), bloques((W + 15) / 16, (H + 15) / 16);
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    float ms_f, ms_d;

    mandel<float><<<bloques, hilos>>>(dimg);           /* calentamiento */
    cudaEventRecord(e0);
    mandel<float><<<bloques, hilos>>>(dimg);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    cudaEventElapsedTime(&ms_f, e0, e1);
    CHECK(cudaMemcpy(gpu_f, dimg, W * H, cudaMemcpyDeviceToHost));

    cudaEventRecord(e0);
    mandel<double><<<bloques, hilos>>>(dimg);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    cudaEventElapsedTime(&ms_d, e0, e1);
    CHECK(cudaMemcpy(gpu_d, dimg, W * H, cudaMemcpyDeviceToHost));

    clock_t c0 = clock();
    mandel_cpu(cpu);
    double ms_cpu = 1000.0 * (clock() - c0) / CLOCKS_PER_SEC;

    int dif_f = 0, dif_d = 0;
    for (int i = 0; i < W * H; i++) {
        dif_f += gpu_f[i] != cpu[i];
        dif_d += gpu_d[i] != cpu[i];
    }
    printf("CPU (1 nucleo, double): %9.1f ms\n", ms_cpu);
    printf("GPU float:  %9.2f ms  aceleracion %6.0fx  pixeles distintos %d\n",
           ms_f, ms_cpu / ms_f, dif_f);
    printf("GPU double: %9.2f ms  aceleracion %6.0fx  pixeles distintos %d\n",
           ms_d, ms_cpu / ms_d, dif_d);
    FILE *f = fopen("mandelbrot_gpu.pgm", "wb");
    fprintf(f, "P5\n%d %d\n255\n", W, H);
    fwrite(gpu_d, 1, W * H, f);
    fclose(f);
    printf("Imagen guardada en mandelbrot_gpu.pgm\n");
    cudaFree(dimg); free(cpu); free(gpu_f); free(gpu_d);
    return 0;
}
