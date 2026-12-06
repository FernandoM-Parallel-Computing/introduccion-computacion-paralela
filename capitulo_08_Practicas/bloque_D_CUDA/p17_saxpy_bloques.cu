/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.5.2. Práctica 17: SAXPY, ancho de banda efectivo y tamaño
     de bloque
   Listado 8.17 (repositorio: introduccion-computacion-paralela) */

/* p17_saxpy_bloques.cu - Practica 17: SAXPY, ancho de banda efectivo y
   efecto del tamano de bloque */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N (1 << 25)                 /* 33,5 millones de elementos */
#endif
#define REPS 20

__global__ void saxpy(int n, float a, const float *x, float *y)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) y[i] = a * x[i] + y[i];
}

int main(void)
{
    cudaDeviceProp p;
    int reloj_khz, bus_bits;          /* CUDA 13: se consultan como atributos */
    CHECK(cudaGetDeviceProperties(&p, 0));
    CHECK(cudaDeviceGetAttribute(&reloj_khz, cudaDevAttrMemoryClockRate, 0));
    CHECK(cudaDeviceGetAttribute(&bus_bits,
                                 cudaDevAttrGlobalMemoryBusWidth, 0));
    /* pico teorico: 2 transferencias por ciclo (DDR) x anchura del bus */
    double pico = 2.0 * reloj_khz * 1e3 * (bus_bits / 8) / 1e9;
    printf("%s: ancho de banda teorico %.0f GB/s\n", p.name, pico);

    size_t bytes = (size_t)N * sizeof(float);
    float *x = (float *)malloc(bytes), *y = (float *)malloc(bytes);
    for (int i = 0; i < N; i++) { x[i] = 1.0f; y[i] = 0.0f; }
    float *dx, *dy;
    CHECK(cudaMalloc(&dx, bytes)); CHECK(cudaMalloc(&dy, bytes));
    CHECK(cudaMemcpy(dx, x, bytes, cudaMemcpyHostToDevice));
    CHECK(cudaMemcpy(dy, y, bytes, cudaMemcpyHostToDevice));
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);

    printf("%8s %9s %10s %10s\n", "hilos", "bloques", "t (ms)", "GB/s");
    for (int hilos = 32; hilos <= 1024; hilos *= 2) {
        int bloques = (N + hilos - 1) / hilos;
        saxpy<<<bloques, hilos>>>(N, 1.0f, dx, dy);      /* calentamiento */
        cudaEventRecord(e0);
        for (int r = 0; r < REPS; r++)
            saxpy<<<bloques, hilos>>>(N, 1.0f, dx, dy);
        cudaEventRecord(e1);
        CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
        float ms;
        cudaEventElapsedTime(&ms, e0, e1);
        ms /= REPS;
        /* SAXPY lee x e y y escribe y: 3 accesos de 4 bytes por elemento */
        printf("%8d %9d %10.3f %10.1f\n", hilos, bloques, ms,
               3.0 * bytes / (ms * 1e6));
    }
    /* comprobacion: y = numero de llamadas (6 tamanos x (REPS + 1)) */
    CHECK(cudaMemcpy(y, dy, bytes, cudaMemcpyDeviceToHost));
    printf("y[0] = %.0f (esperado %d)\n", y[0], 6 * (REPS + 1));
    cudaFree(dx); cudaFree(dy); free(x); free(y);
    return 0;
}
