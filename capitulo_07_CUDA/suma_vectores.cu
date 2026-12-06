/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.4.1. Memoria explícita: cudaMalloc y cudaMemcpy
   Listado 7.4 (repositorio: introduccion-computacion-paralela) */

/* suma_vectores.cu - Suma de vectores c = a + b en la GPU con el flujo
   completo: reservar, copiar, lanzar el kernel, copiar de vuelta, liberar */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N (1 << 24)                  /* 16 777 216 elementos (64 MB) */
#endif

__global__ void suma(const float *a, const float *b, float *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;   /* indice global */
    if (i < n)                    /* el ultimo bloque puede sobrar */
        c[i] = a[i] + b[i];
}

int main(void)
{
    size_t bytes = N * sizeof(float);
    float *a = (float *)malloc(bytes), *b = (float *)malloc(bytes);
    float *c = (float *)malloc(bytes);
    for (int i = 0; i < N; i++) {
        a[i] = sinf(i) * sinf(i);
        b[i] = cosf(i) * cosf(i);
    }

    float *d_a, *d_b, *d_c;                       /* 1. reservar en la GPU */
    CHECK(cudaMalloc(&d_a, bytes));
    CHECK(cudaMalloc(&d_b, bytes));
    CHECK(cudaMalloc(&d_c, bytes));

    cudaEvent_t t0, t1, t2, t3;
    cudaEventCreate(&t0); cudaEventCreate(&t1);
    cudaEventCreate(&t2); cudaEventCreate(&t3);

    cudaEventRecord(t0);                          /* 2. copiar CPU -> GPU */
    CHECK(cudaMemcpy(d_a, a, bytes, cudaMemcpyHostToDevice));
    CHECK(cudaMemcpy(d_b, b, bytes, cudaMemcpyHostToDevice));
    cudaEventRecord(t1);
    int hilos = 256;                              /* 3. lanzar el kernel */
    int bloques = (N + hilos - 1) / hilos;
    suma<<<bloques, hilos>>>(d_a, d_b, d_c, N);
    CHECK(cudaGetLastError());
    cudaEventRecord(t2);                          /* 4. copiar GPU -> CPU */
    CHECK(cudaMemcpy(c, d_c, bytes, cudaMemcpyDeviceToHost));
    cudaEventRecord(t3);
    cudaEventSynchronize(t3);

    double err = 0.0;                     /* sin^2 + cos^2 = 1 */
    for (int i = 0; i < N; i++) err = fmax(err, fabs(c[i] - 1.0));
    float ms_ida, ms_ker, ms_vuelta;
    cudaEventElapsedTime(&ms_ida, t0, t1);
    cudaEventElapsedTime(&ms_ker, t1, t2);
    cudaEventElapsedTime(&ms_vuelta, t2, t3);
    printf("%d bloques de %d hilos, error maximo %.1e\n", bloques, hilos, err);
    printf("Copia CPU->GPU: %7.2f ms\n", ms_ida);
    printf("Kernel:         %7.2f ms\n", ms_ker);
    printf("Copia GPU->CPU: %7.2f ms\n", ms_vuelta);

    cudaFree(d_a); cudaFree(d_b); cudaFree(d_c);  /* 5. liberar */
    free(a); free(b); free(c);
    return 0;
}
