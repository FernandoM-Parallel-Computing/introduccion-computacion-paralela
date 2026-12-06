/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 8. Prácticas de Computación Paralela
   Sección: 8.5.4. Práctica 19: Producto de matrices con tiling
   Listado 8.19 (repositorio: introduccion-computacion-paralela) */

/* p19_matmul_tiling.cu - Practica 19: producto de matrices ingenuo y por
   bloques (tiling) para varios tamanos, con rendimiento en GFLOP/s */
#include <cstdio>
#include <cstdlib>
#include <cmath>

#define CHECK(llamada) do { cudaError_t e_ = (llamada);                  \
    if (e_ != cudaSuccess) { fprintf(stderr, "Error CUDA '%s' en %s:%d\n", \
        cudaGetErrorString(e_), __FILE__, __LINE__); exit(1); } } while (0)

#ifndef TILE
#define TILE 16
#endif
#ifndef NMAX
#define NMAX 2048
#endif

__global__ void ingenua(const float *A, const float *B, float *C, int n)
{
    int f = blockIdx.y * blockDim.y + threadIdx.y;
    int c = blockIdx.x * blockDim.x + threadIdx.x;
    if (f < n && c < n) {
        float s = 0.0f;
        for (int k = 0; k < n; k++) s += A[f * n + k] * B[k * n + c];
        C[f * n + c] = s;
    }
}

__global__ void tiles(const float *A, const float *B, float *C, int n)
{
    __shared__ float As[TILE][TILE], Bs[TILE][TILE];
    int tx = threadIdx.x, ty = threadIdx.y;
    int f = blockIdx.y * TILE + ty, c = blockIdx.x * TILE + tx;
    float s = 0.0f;
    for (int t = 0; t < n / TILE; t++) {
        As[ty][tx] = A[f * n + t * TILE + tx];
        Bs[ty][tx] = B[(t * TILE + ty) * n + c];
        __syncthreads();
        for (int k = 0; k < TILE; k++) s += As[ty][k] * Bs[k][tx];
        __syncthreads();
    }
    C[f * n + c] = s;
}

/* ejecuta un kernel REPS veces y devuelve el tiempo medio en ms */
static float medir(int version, const float *A, const float *B, float *C,
                   int n)
{
    const int REPS = 3;
    dim3 hilos(TILE, TILE), bloques(n / TILE, n / TILE);
    cudaEvent_t e0, e1;
    cudaEventCreate(&e0); cudaEventCreate(&e1);
    cudaEventRecord(e0);
    for (int r = 0; r < REPS; r++) {
        if (version == 0) ingenua<<<bloques, hilos>>>(A, B, C, n);
        else              tiles<<<bloques, hilos>>>(A, B, C, n);
    }
    cudaEventRecord(e1);
    CHECK(cudaGetLastError()); CHECK(cudaEventSynchronize(e1));
    float ms;
    cudaEventElapsedTime(&ms, e0, e1);
    cudaEventDestroy(e0); cudaEventDestroy(e1);
    return ms / REPS;
}

int main(void)
{
    size_t maxb = (size_t)NMAX * NMAX * sizeof(float);
    float *A = (float *)malloc(maxb), *B = (float *)malloc(maxb);
    float *C1 = (float *)malloc(maxb), *C2 = (float *)malloc(maxb);
    float *dA, *dB, *dC;
    CHECK(cudaMalloc(&dA, maxb)); CHECK(cudaMalloc(&dB, maxb));
    CHECK(cudaMalloc(&dC, maxb));
    printf("TILE = %d\n%6s %12s %12s %9s %10s\n", TILE, "n",
           "ingenua GF/s", "tiles GF/s", "mejora", "diferencia");
    for (int n = 256; n <= NMAX; n *= 2) {
        size_t bytes = (size_t)n * n * sizeof(float);
        for (int i = 0; i < n * n; i++) {
            A[i] = (float)(i % 7) - 3.0f;
            B[i] = (float)(i % 5) - 2.0f;
        }
        CHECK(cudaMemcpy(dA, A, bytes, cudaMemcpyHostToDevice));
        CHECK(cudaMemcpy(dB, B, bytes, cudaMemcpyHostToDevice));
        float t1 = medir(0, dA, dB, dC, n);
        CHECK(cudaMemcpy(C1, dC, bytes, cudaMemcpyDeviceToHost));
        float t2 = medir(1, dA, dB, dC, n);
        CHECK(cudaMemcpy(C2, dC, bytes, cudaMemcpyDeviceToHost));
        double dif = 0.0;
        for (int i = 0; i < n * n; i++) dif = fmax(dif, fabs(C1[i] - C2[i]));
        double gf = 2.0 * n * n * (double)n / 1e9;
        printf("%6d %12.1f %12.1f %8.2fx %10.1e\n", n, gf / (t1 / 1e3),
               gf / (t2 / 1e3), t1 / t2, dif);
    }
    cudaFree(dA); cudaFree(dB); cudaFree(dC);
    free(A); free(B); free(C1); free(C2);
    return 0;
}
