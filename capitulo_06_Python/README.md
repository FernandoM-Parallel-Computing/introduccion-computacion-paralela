# Capítulo 6. Computación Paralela y Concurrente en Python

Programas de Python 3 que solo usan la biblioteca estándar (multiprocessing, threading, concurrent.futures).

| Listado | Sección del libro | Fichero | Descripción |
|---|---|---|---|
| Listado 6.1 | 6.1.2. El bloqueo global del intérprete (GIL) | [`gil_hilos.py`](gil_hilos.py) | Comparación entre hilos y procesos en una tarea limitada por la CPU |
| Listado 6.2 | 6.2.1. Creación de procesos con Process | [`procesos_basico.py`](procesos_basico.py) | Creación de tres procesos hijos con multiprocessing.Process y espera a su finalización |
| Listado 6.3 | 6.2.3. Paralelismo de datos con Pool | [`pool_map.py`](pool_map.py) | Cuenta de los números primos hasta dos millones con Pool.map y medida de la aceleración |
| Listado 6.4 | 6.3.1. Colas: el patrón productor-consumidor | [`productor_consumidor.py`](productor_consumidor.py) | Productor y tres consumidores comunicados mediante colas, con centinelas para indicar el final del trabajo |
| Listado 6.5 | 6.3.2. Memoria compartida y cerrojos | [`lock_contador.py`](lock_contador.py) | Condición de carrera sobre un entero compartido entre cuatro procesos y su corrección con un cerrojo |
| Listado 6.6 | 6.4. Ejecución asíncrona de alto nivel con concurrent.futures | [`futures_demo.py`](futures_demo.py) | Envío de tareas de duración variable a un ProcessPoolExecutor y procesamiento de los resultados en orden de finalización con as_completed |
| Listado 6.7 | 6.5. Criterios de selección: tareas intensivas de CPU frente a operaciones de E/S | [`io_hilos.py`](io_hilos.py) | Tareas limitadas por la entrada/salida: ocho descargas simuladas, secuenciales y con un grupo de ocho hilos |
| Listado 6.8 | 6.6.1. Cálculo de π por Monte Carlo con un grupo de procesos | [`pi_pool.py`](pi_pool.py) | Estimación de π por Monte Carlo con un grupo de procesos y generadores independientes |
| Listado 6.9 | 6.6.2. Multiplicación de matrices por bloques de filas | [`matmul_pool.py`](matmul_pool.py) | Multiplicación de matrices en Python puro con un grupo de procesos, inicializador y reparto cíclico de filas |

## Cómo compilar y ejecutar

**gil_hilos.py**
```
python gil_hilos.py   (python3 en Linux)
```

**procesos_basico.py**
```
python procesos_basico.py   (python3 en Linux)
```

**pool_map.py**
```
python pool_map.py   (python3 en Linux)
```

**productor_consumidor.py**
```
python productor_consumidor.py   (python3 en Linux)
```

**lock_contador.py**
```
python lock_contador.py   (python3 en Linux)
```

**futures_demo.py**
```
python futures_demo.py   (python3 en Linux)
```

**io_hilos.py**
```
python io_hilos.py   (python3 en Linux)
```

**pi_pool.py**
```
python pi_pool.py   (python3 en Linux)
```

**matmul_pool.py**
```
python matmul_pool.py   (python3 en Linux)
```
