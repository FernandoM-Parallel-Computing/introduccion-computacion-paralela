/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.3.3. El primer programa: hola desde la GPU
   Listado 7.1 (repositorio: introduccion-computacion-paralela) */

/* hola_cuda.cu - Primer programa CUDA: cada hilo de la GPU se presenta.
   Compilar en Colab:  !nvcc -arch=sm_75 hola_cuda.cu -o hola_cuda   */
#include <cstdio>

__global__ void hola(void)                  /* kernel: se ejecuta en la GPU */
{
    int global = blockIdx.x * blockDim.x + threadIdx.x;
    printf("Hola desde el hilo %d del bloque %d (hilo global %d)\n",
           threadIdx.x, blockIdx.x, global);
}

int main(void)
{
    printf("Hola desde la CPU (host)\n");
    hola<<<2, 4>>>();              /* malla de 2 bloques de 4 hilos */
    cudaError_t err = cudaGetLastError();      /* error de lanzamiento */
    if (err == cudaSuccess)
        err = cudaDeviceSynchronize();        /* espera a la GPU */
    if (err != cudaSuccess) {
        printf("Error CUDA: %s\n", cudaGetErrorString(err));
        return 1;
    }
    printf("La GPU ha terminado\n");
    return 0;
}
