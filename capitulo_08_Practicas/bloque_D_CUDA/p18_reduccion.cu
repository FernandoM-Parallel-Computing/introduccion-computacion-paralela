/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.5.3. Práctica 18: Reducción paralela, de las atómicas a la
     memoria compartida
   Listado 8.18 (repositorio: introduccion-computacion-paralela) */

/* p18_reduccion.cu - Practica 18: tres versiones de la suma de un vector
   de enteros en la GPU, de la mas ingenua a la mas eficiente */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N (1 << 24)
#endif
#define HILOS 256

/* V1: cada hilo suma su elemento al total con una operacion atomica */
__global__ void v1_atomica(const int *x, int *total, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) atomicAdd(total, x[i]);
}

/* V2: arbol en memoria compartida y una atomica por bloque */
__global__ void v2_compartida(const int *x, int *total, int n)
{
    __shared__ int s[HILOS];
    int t = threadIdx.x, i = blockIdx.x * blockDim.x + t;
    s[t] = (i < n) ? x[i] : 0;
    __syncthreads();
    for (int paso = blockDim.x / 2; paso > 0; paso /= 2) {
        if (t < paso) s[t] += s[t + paso];
        __syncthreads();
    }
    if (t == 0) atomicAdd(total, s[0]);
}

/* V3: como V2, pero cada hilo acumula antes muchos elementos recorriendo
   el vector con un paso igual al numero total de hilos (grid-stride) */
__global__ void v3_acumula(const int *x, int *total, int n)
{
    __shared__ int s[HILOS];
    int t = threadIdx.x, suma = 0;
    int salto = blockDim.x * gridDim.x;          /* hilos de toda la malla */
    for (int i = blockIdx.x * blockDim.x + t; i < n; i += salto)
        suma += x[i];
    s[t] = suma;
    __syncthreads();
    for (int paso = blockDim.x / 2; paso > 0; paso /= 2) {
        if (t < paso) s[t] += s[t + paso];
        __syncthreads();
    }
    if (t == 0) atomicAdd(total, s[0]);
}

int main(void)
{
    int *x = (int *)malloc(N * sizeof(int));
    long long esperado = 0;
    for (int i = 0; i < N; i++) { x[i] = i % 10; esperado += x[i]; }
    int *dx, *dtotal, total;
    CHECK(cudaMalloc(&dx, N * sizeof(int)));
    CHECK(cudaMalloc(&dtotal, sizeof(int)));
    CHECK(cudaMemcpy(dx, x, N * sizeof(int), cudaMemcpyHostToDevice));
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    const char *nombre[3] = {"V1 atomica global", "V2 compartida",
                             "V3 acumula + compartida"};
    int bloques = (N + HILOS - 1) / HILOS;
    for (int v = 0; v < 3; v++) {
        CHECK(cudaMemset(dtotal, 0, sizeof(int)));
        cudaEventRecord(e0);
        if (v == 0) v1_atomica<<<bloques, HILOS>>>(dx, dtotal, N);
        if (v == 1) v2_compartida<<<bloques, HILOS>>>(dx, dtotal, N);
        if (v == 2) v3_acumula<<<160, HILOS>>>(dx, dtotal, N); /* 4 x 40 SM */
        cudaEventRecord(e1);
        CHECK(cudaGetLastError());
        CHECK(cudaMemcpy(&total, dtotal, sizeof(int), cudaMemcpyDeviceToHost));
        float ms;
        cudaEventElapsedTime(&ms, e0, e1);
        printf("%-24s suma = %d (%s)  %8.3f ms  %6.1f GB/s\n", nombre[v],
               total, total == esperado ? "ok" : "ERROR", ms,
               N * 4.0 / (ms * 1e6));
    }
    cudaFree(dx); cudaFree(dtotal); free(x);
    return 0;
}
