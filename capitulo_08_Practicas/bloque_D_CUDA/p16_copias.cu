/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.5.1. Práctica 16: Primer kernel y coste de las copias
   Listado 8.16 (repositorio: introduccion-computacion-paralela) */

/* p16_copias.cu - Practica 16: primer kernel y coste de las copias entre
   la CPU y la GPU para tamanos crecientes de vector */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef NMAX
#define NMAX (1 << 26)              /* 67 millones de floats (256 MB) */
#endif

__global__ void suma(const float *a, const float *b, float *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) c[i] = a[i] + b[i];
}

int main(void)
{
    size_t maxb = (size_t)NMAX * sizeof(float);
    float *a = (float *)malloc(maxb), *b = (float *)malloc(maxb);
    float *c = (float *)malloc(maxb);
    for (int i = 0; i < NMAX; i++) { a[i] = 1.0f; b[i] = 2.0f; }
    float *da, *db, *dc;
    CHECK(cudaMalloc(&da, maxb)); CHECK(cudaMalloc(&db, maxb));
    CHECK(cudaMalloc(&dc, maxb));
    cudaEvent_t e[4];
    for (int k = 0; k < 4; k++) cudaEventCreate(&e[k]);
    suma<<<1, 32>>>(da, db, dc, 32);       /* calentamiento de la GPU */
    CHECK(cudaDeviceSynchronize());

    printf("%10s %8s %9s %9s %9s %8s %9s\n", "n", "MB", "ida(ms)",
           "kernel", "vuelta", "%copias", "PCIe GB/s");
    for (int n = 1 << 16; n <= NMAX; n *= 4) {
        size_t bytes = (size_t)n * sizeof(float);
        cudaEventRecord(e[0]);
        CHECK(cudaMemcpy(da, a, bytes, cudaMemcpyHostToDevice));
        CHECK(cudaMemcpy(db, b, bytes, cudaMemcpyHostToDevice));
        cudaEventRecord(e[1]);
        suma<<<(n + 255) / 256, 256>>>(da, db, dc, n);
        CHECK(cudaGetLastError());
        cudaEventRecord(e[2]);
        CHECK(cudaMemcpy(c, dc, bytes, cudaMemcpyDeviceToHost));
        cudaEventRecord(e[3]);
        cudaEventSynchronize(e[3]);
        float ida, ker, vuelta;
        cudaEventElapsedTime(&ida, e[0], e[1]);
        cudaEventElapsedTime(&ker, e[1], e[2]);
        cudaEventElapsedTime(&vuelta, e[2], e[3]);
        for (int i = 0; i < n; i++)
            if (c[i] != 3.0f) { printf("Error en c[%d]\n", i); return 1; }
        float total = ida + ker + vuelta;
        printf("%10d %8.1f %9.3f %9.3f %9.3f %7.1f%% %9.2f\n", n,
               3.0 * bytes / 1e6, ida, ker, vuelta,
               100.0f * (ida + vuelta) / total,
               3.0 * bytes / ((ida + vuelta) * 1e6));
    }
    cudaFree(da); cudaFree(db); cudaFree(dc); free(a); free(b); free(c);
    return 0;
}
