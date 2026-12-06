/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.6.1. Reducción paralela con memoria compartida
   Listado 7.6 (repositorio: introduccion-computacion-paralela) */

/* reduccion.cu - Suma de un vector en la GPU con memoria compartida:
   cada bloque reduce sus datos en arbol y la CPU suma los parciales */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N (1 << 24)
#endif
#define HILOS 256                   /* potencia de 2 */

__global__ void reducir(const float *x, float *parcial, int n)
{
    __shared__ float s[HILOS];      /* compartida por el bloque */
    int t = threadIdx.x;
    int i = blockIdx.x * blockDim.x + t;
    s[t] = (i < n) ? x[i] : 0.0f;   /* cada hilo carga un dato */
    __syncthreads();
    for (int paso = blockDim.x / 2; paso > 0; paso /= 2) {
        if (t < paso)               /* la mitad activa suma la otra mitad */
            s[t] += s[t + paso];
        __syncthreads();            /* todos esperan antes del paso siguiente */
    }
    if (t == 0)                     /* el hilo 0 escribe el parcial */
        parcial[blockIdx.x] = s[0];
}

int main(void)
{
    int bloques = (N + HILOS - 1) / HILOS;
    float *x = (float *)malloc(N * sizeof(float));
    float *parcial = (float *)malloc(bloques * sizeof(float));
    for (int i = 0; i < N; i++) x[i] = (float)(i % 10);   /* suma exacta */

    float *d_x, *d_parcial;
    CHECK(cudaMalloc(&d_x, N * sizeof(float)));
    CHECK(cudaMalloc(&d_parcial, bloques * sizeof(float)));
    CHECK(cudaMemcpy(d_x, x, N * sizeof(float), cudaMemcpyHostToDevice));

    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    cudaEventRecord(e0);
    reducir<<<bloques, HILOS>>>(d_x, d_parcial, N);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError());
    CHECK(cudaMemcpy(parcial, d_parcial, bloques * sizeof(float),
                     cudaMemcpyDeviceToHost));
    float ms;
    cudaEventElapsedTime(&ms, e0, e1);

    double gpu = 0.0, cpu = 0.0;
    for (int b = 0; b < bloques; b++) gpu += parcial[b];  /* paso final */
    for (int i = 0; i < N; i++) cpu += x[i];
    printf("Suma GPU = %.0f  Suma CPU = %.0f  (%d parciales)\n",
           gpu, cpu, bloques);
    printf("Kernel: %.3f ms, %.1f GB/s\n", ms, N * 4.0 / (ms * 1e6));
    cudaFree(d_x); cudaFree(d_parcial); free(x); free(parcial);
    return 0;
}
