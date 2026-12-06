/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.6.2. Multiplicación de matrices ingenua y por bloques
   Listado 7.7 (repositorio: introduccion-computacion-paralela) */

/* matmul_cuda.cu - Producto de matrices C = A*B en la GPU: version
   ingenua y version por bloques (tiling) con memoria compartida */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef N
#define N 1024                 /* matrices N x N, N multiplo de TILE */
#endif
#define TILE 16                /* bloques de 16 x 16 = 256 hilos */

__global__ void matmul_ingenua(const float *A, const float *B, float *C, int n)
{
    int fila = blockIdx.y * blockDim.y + threadIdx.y;
    int col  = blockIdx.x * blockDim.x + threadIdx.x;
    if (fila < n && col < n) {
        float suma = 0.0f;
        for (int k = 0; k < n; k++)          /* todo desde memoria global */
            suma += A[fila * n + k] * B[k * n + col];
        C[fila * n + col] = suma;
    }
}

__global__ void matmul_tiles(const float *A, const float *B, float *C, int n)
{
    __shared__ float As[TILE][TILE], Bs[TILE][TILE];
    int tx = threadIdx.x, ty = threadIdx.y;
    int fila = blockIdx.y * TILE + ty, col = blockIdx.x * TILE + tx;
    float suma = 0.0f;
    for (int t = 0; t < n / TILE; t++) {     /* recorre los bloques de k */
        As[ty][tx] = A[fila * n + t * TILE + tx];     /* carga cooperativa */
        Bs[ty][tx] = B[(t * TILE + ty) * n + col];
        __syncthreads();                     /* bloques completos */
        for (int k = 0; k < TILE; k++)       /* reutiliza la compartida */
            suma += As[ty][k] * Bs[k][tx];
        __syncthreads();                     /* antes de sobrescribirlos */
    }
    C[fila * n + col] = suma;
}

int main(void)
{
    size_t bytes = (size_t)N * N * sizeof(float);
    float *A = (float *)malloc(bytes), *B = (float *)malloc(bytes);
    float *C1 = (float *)malloc(bytes), *C2 = (float *)malloc(bytes);
    for (int i = 0; i < N * N; i++) {
        A[i] = (float)(i % 7) - 3.0f;
        B[i] = (float)(i % 5) - 2.0f;
    }
    float *dA, *dB, *dC;
    CHECK(cudaMalloc(&dA, bytes)); CHECK(cudaMalloc(&dB, bytes));
    CHECK(cudaMalloc(&dC, bytes));
    CHECK(cudaMemcpy(dA, A, bytes, cudaMemcpyHostToDevice));
    CHECK(cudaMemcpy(dB, B, bytes, cudaMemcpyHostToDevice));

    dim3 hilos(TILE, TILE), bloques(N / TILE, N / TILE);
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    float ms1, ms2;
    double gflop = 2.0 * N * N * (double)N / 1e9;

    cudaEventRecord(e0);
    matmul_ingenua<<<bloques, hilos>>>(dA, dB, dC, N);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    cudaEventElapsedTime(&ms1, e0, e1);
    CHECK(cudaMemcpy(C1, dC, bytes, cudaMemcpyDeviceToHost));

    cudaEventRecord(e0);
    matmul_tiles<<<bloques, hilos>>>(dA, dB, dC, N);
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    cudaEventElapsedTime(&ms2, e0, e1);
    CHECK(cudaMemcpy(C2, dC, bytes, cudaMemcpyDeviceToHost));

    double err = 0.0;               /* comprobacion de una fila en la CPU */
    for (int j = 0; j < N; j++) {
        double ref = 0.0;
        for (int k = 0; k < N; k++) ref += (double)A[k] * B[k * N + j];
        err = fmax(err, fmax(fabs(C1[j] - ref), fabs(C2[j] - ref)));
    }
    double dif = 0.0;               /* ambas versiones deben coincidir */
    for (int i = 0; i < N * N; i++) dif = fmax(dif, fabs(C1[i] - C2[i]));
    printf("N = %d, error fila 0: %.1e, diferencia ingenua-tiles: %.1e\n",
           N, err, dif);
    printf("Ingenua: %8.2f ms  %7.1f GFLOP/s\n", ms1, gflop / (ms1 / 1e3));
    printf("Tiles:   %8.2f ms  %7.1f GFLOP/s\n", ms2, gflop / (ms2 / 1e3));
    cudaFree(dA); cudaFree(dB); cudaFree(dC);
    free(A); free(B); free(C1); free(C2);
    return 0;
}
