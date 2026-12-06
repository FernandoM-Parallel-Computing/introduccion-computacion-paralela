# Libro: Introducción a la Computación Paralela (F. J. Moutinho, 2026)
# Capítulo 6. Computación Paralela y Concurrente en Python
# Sección: 6.3.2. Memoria compartida y cerrojos
# Listado 6.5 (repositorio: introduccion-computacion-paralela)

# lock_contador.py - Memoria compartida con Value y exclusion mutua con Lock
import multiprocessing as mp


def incrementar(contador, veces, cerrojo):
    for _ in range(veces):
        if cerrojo is None:
            contador.value += 1              # leer-sumar-escribir: carrera
        else:
            with cerrojo:                    # seccion critica
                contador.value += 1


def ejecutar(usar_cerrojo):
    contador = mp.Value("i", 0, lock=False)  # entero compartido, sin cerrojo
    cerrojo = mp.Lock() if usar_cerrojo else None
    procs = [mp.Process(target=incrementar, args=(contador, 50_000, cerrojo))
             for _ in range(4)]
    for p in procs:
        p.start()
    for p in procs:
        p.join()
    return contador.value


if __name__ == "__main__":
    print("Esperado:      200000")
    print(f"Sin cerrojo:   {ejecutar(False)}")
    print(f"Con cerrojo:   {ejecutar(True)}")
