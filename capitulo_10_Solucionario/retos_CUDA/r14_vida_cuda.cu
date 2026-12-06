/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 10. Solucionario Comentado
   Sección: Retos de CUDA
   Listado 10.14 (repositorio: introduccion-computacion-paralela) */

/* r14_vida_cuda.cu - Reto R14: juego de la vida en la GPU, con la misma
   rejilla inicial que el Reto R6 para poder comparar el resultado */
#include <cstdio>
#include <cstdlib>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N 1000
#endif
#ifndef GENERACIONES
#define GENERACIONES 200
#endif
#define M (N + 2)                        /* rejilla con borde de ceros */

__global__ void paso(const unsigned char *a, unsigned char *b)
{
    int j = blockIdx.x * blockDim.x + threadIdx.x + 1;  /* 1..N */
    int i = blockIdx.y * blockDim.y + threadIdx.y + 1;
    if (i > N || j > N) return;
    int v = a[(i-1)*M + j-1] + a[(i-1)*M + j] + a[(i-1)*M + j+1]
          + a[i*M + j-1]                      + a[i*M + j+1]
          + a[(i+1)*M + j-1] + a[(i+1)*M + j] + a[(i+1)*M + j+1];
    b[i*M + j] = (v == 3) || (a[i*M + j] && v == 2);
}

int main(void)
{
    size_t bytes = (size_t)M * M;
    unsigned char *a = (unsigned char *)calloc(bytes, 1);
    unsigned s = 7u;                     /* misma secuencia que el Reto R6 */
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {
            s = 1664525u * s + 1013904223u;
            a[i * M + j] = (s >> 28) < 4;
        }
    unsigned char *da, *db;
    CHECK(cudaMalloc(&da, bytes)); CHECK(cudaMalloc(&db, bytes));
    CHECK(cudaMemcpy(da, a, bytes, cudaMemcpyHostToDevice));
    CHECK(cudaMemcpy(db, a, bytes, cudaMemcpyHostToDevice));  /* bordes */
    dim3 hilos(32, 8), bloques((N + 31) / 32, (N + 7) / 8);
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    cudaEventRecord(e0);
    for (int g = 0; g < GENERACIONES; g++) {
        paso<<<bloques, hilos>>>(da, db);
        unsigned char *t = da; da = db; db = t;  /* intercambio de punteros */
    }
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    float ms;
    cudaEventElapsedTime(&ms, e0, e1);
    CHECK(cudaMemcpy(a, da, bytes, cudaMemcpyDeviceToHost));
    long vivas = 0;
    for (size_t k = 0; k < bytes; k++) vivas += a[k];
    printf("%d generaciones en %.2f ms, %ld celulas vivas\n",
           GENERACIONES, ms, vivas);
    cudaFree(da); cudaFree(db); free(a);
    return 0;
}
