/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de CUDA
   Listado 10.15 (repositorio: introduccion-computacion-paralela) */

/* r15_pi_cuda.cu - Reto R15: estimacion de pi por Monte Carlo en la GPU
   con un generador independiente por hilo y reduccion por bloques */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#define HILOS 256
#ifndef BLOQUES
#define BLOQUES 1024
#endif
#ifndef PUNTOS
#define PUNTOS 4096                    /* puntos por hilo */
#endif

__device__ unsigned xorshift(unsigned &s)  /* generador rapido de 32 bits */
{
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    return s;
}

__global__ void contar(unsigned long long *dentro)
{
    __shared__ unsigned cuenta[HILOS];
    int t = threadIdx.x, id = blockIdx.x * blockDim.x + t;
    unsigned s = 2463534242u ^ (id * 2654435761u);  /* semilla distinta */
    if (s == 0) s = 1;
    unsigned c = 0;
    for (int k = 0; k < PUNTOS; k++) {
        float x = xorshift(s) * 2.3283064e-10f;   /* / 2^32 -> [0, 1) */
        float y = xorshift(s) * 2.3283064e-10f;
        c += (x * x + y * y < 1.0f);
    }
    cuenta[t] = c;
    __syncthreads();
    for (int paso = HILOS / 2; paso > 0; paso /= 2) {
        if (t < paso)
            cuenta[t] += cuenta[t + paso];
        __syncthreads();
    }
    if (t == 0)
        atomicAdd(dentro, (unsigned long long)cuenta[0]);
}

int main(void)
{
    unsigned long long *d_dentro, dentro = 0;
    CHECK(cudaMalloc(&d_dentro, sizeof(dentro)));
    CHECK(cudaMemset(d_dentro, 0, sizeof(dentro)));
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    cudaEventRecord(e0);
    contar<<<BLOQUES, HILOS>>>(d_dentro);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError());
    CHECK(cudaMemcpy(&dentro, d_dentro, sizeof(dentro),
                     cudaMemcpyDeviceToHost));
    float ms;
    cudaEventElapsedTime(&ms, e0, e1);
    double total = (double)BLOQUES * HILOS * PUNTOS;
    double pi = 4.0 * dentro / total;
    printf("%.0f puntos, pi = %.6f (error %.1e) en %.2f ms\n",
           total, pi, pi - 3.14159265358979, ms);
    printf("%.2f miles de millones de puntos por segundo\n",
           total / (ms * 1e6));
    cudaFree(d_dentro);
    return 0;
}
