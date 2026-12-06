/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.4.3. Memoria unificada
   Listado 7.5 (repositorio: introduccion-computacion-paralela) */

/* saxpy_unificada.cu - SAXPY (y = a*x + y) con memoria unificada:
   un solo puntero valido en la CPU y en la GPU, sin cudaMemcpy */
#include <cstdio>
#include <cmath>

#ifndef N
#define N (1 << 24)
#endif

__global__ void saxpy(int n, float a, const float *x, float *y)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) y[i] = a * x[i] + y[i];
}

int main(void)
{
    float *x, *y;
    cudaMallocManaged(&x, N * sizeof(float));   /* memoria unificada */
    cudaMallocManaged(&y, N * sizeof(float));
    for (int i = 0; i < N; i++) { x[i] = 1.0f; y[i] = 2.0f; }  /* en la CPU */

    int hilos = 256, bloques = (N + hilos - 1) / hilos;
    saxpy<<<bloques, hilos>>>(N, 3.0f, x, y);              /* en la GPU */
    cudaError_t err = cudaDeviceSynchronize();   /* imprescindible */
    if (err != cudaSuccess) {
        printf("Error CUDA: %s\n", cudaGetErrorString(err));
        return 1;
    }
    float max_err = 0.0f;                         /* de nuevo en la CPU */
    for (int i = 0; i < N; i++) max_err = fmaxf(max_err, fabsf(y[i] - 5.0f));
    printf("y[0] = %.1f, error maximo = %.1e\n", y[0], max_err);
    cudaFree(x); cudaFree(y);
    return 0;
}
