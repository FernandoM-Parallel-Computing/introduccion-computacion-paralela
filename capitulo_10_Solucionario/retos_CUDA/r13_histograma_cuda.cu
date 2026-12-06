/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de CUDA
   Listado 10.13 (repositorio: introduccion-computacion-paralela) */

/* r13_histograma_cuda.cu - Reto R13: histograma de 256 clases de un
   vector de bytes con atomicas en memoria global y en memoria compartida */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N (1 << 26)                     /* 64 MB de datos */
#endif
#define CLASES 256

__global__ void hist_global(const unsigned char *x, unsigned *h, int n)
{
    int salto = blockDim.x * gridDim.x;
    for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < n; i += salto)
        atomicAdd(&h[x[i]], 1u);         /* todos compiten en la global */
}

__global__ void hist_compartida(const unsigned char *x, unsigned *h, int n)
{
    __shared__ unsigned hl[CLASES];      /* histograma local del bloque */
    for (int c = threadIdx.x; c < CLASES; c += blockDim.x) hl[c] = 0;
    __syncthreads();
    int salto = blockDim.x * gridDim.x;
    for (int i = blockIdx.x * blockDim.x + threadIdx.x; i < n; i += salto)
        atomicAdd(&hl[x[i]], 1u);        /* atomicas en la compartida */
    __syncthreads();
    for (int c = threadIdx.x; c < CLASES; c += blockDim.x)
        atomicAdd(&h[c], hl[c]);         /* una suma por clase y bloque */
}

int main(void)
{
    unsigned char *x = (unsigned char *)malloc(N);
    unsigned ref[CLASES] = {0}, h[CLASES];
    unsigned s = 12345u;
    for (int i = 0; i < N; i++) {        /* datos con forma triangular */
        s = 1664525u * s + 1013904223u;
        unsigned a = s >> 24;
        s = 1664525u * s + 1013904223u;
        x[i] = (unsigned char)((a + (s >> 24)) / 2);
        ref[x[i]]++;
    }
    unsigned char *dx; unsigned *dh;
    CHECK(cudaMalloc(&dx, N));
    CHECK(cudaMalloc(&dh, CLASES * sizeof(unsigned)));
    CHECK(cudaMemcpy(dx, x, N, cudaMemcpyHostToDevice));
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    for (int v = 0; v < 2; v++) {
        CHECK(cudaMemset(dh, 0, CLASES * sizeof(unsigned)));
        cudaEventRecord(e0);
        if (v == 0) hist_global<<<160, 256>>>(dx, dh, N);
        else        hist_compartida<<<160, 256>>>(dx, dh, N);
        cudaEventRecord(e1);
        CHECK(cudaGetLastError());
        CHECK(cudaMemcpy(h, dh, sizeof(h), cudaMemcpyDeviceToHost));
        float ms;
        cudaEventElapsedTime(&ms, e0, e1);
        int ok = 1;
        for (int c = 0; c < CLASES; c++) ok &= (h[c] == ref[c]);
        printf("%-10s %8.3f ms  %s  (clase 127: %u)\n",
               v ? "compartida" : "global", ms,
               ok ? "correcto" : "ERROR", h[127]);
    }
    cudaFree(dx); cudaFree(dh); free(x);
    return 0;
}
