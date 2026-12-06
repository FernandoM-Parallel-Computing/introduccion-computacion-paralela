/* Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
   Capítulo 7. Programación de GPU con CUDA
   Sección: 7.3.4. Consulta de las características de la GPU
   Listado 7.3 (repositorio: introduccion-computacion-paralela) */

/* info_gpu.cu - Consulta de las caracteristicas de la GPU disponible */
#include <cstdio>

int main(void)
{
    int n = 0;
    if (cudaGetDeviceCount(&n) != cudaSuccess || n == 0) {
        printf("No se ha encontrado ninguna GPU con CUDA\n");
        return 1;
    }
    cudaDeviceProp p;
    cudaGetDeviceProperties(&p, 0);
    printf("GPU 0: %s\n", p.name);
    printf("  Capacidad de computo (compute capability): %d.%d\n",
           p.major, p.minor);
    printf("  Multiprocesadores (SM):          %d\n", p.multiProcessorCount);
    printf("  Memoria global:                  %.1f GB\n",
           p.totalGlobalMem / 1e9);
    printf("  Memoria compartida por bloque:   %zu KB\n",
           p.sharedMemPerBlock / 1024);
    printf("  Maximo de hilos por bloque:      %d\n", p.maxThreadsPerBlock);
    printf("  Tamano del warp:                 %d hilos\n", p.warpSize);
    return 0;
}
