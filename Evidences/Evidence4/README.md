
# Evidencia 4 - Estructuras de Datos de Red y de Conjuntos

**Nombre:** Isis Krystal Agramón Leal  
**Matrícula:** A00843802  
**Grupo:** 607  
**Fecha:** 6 de diciembre de 2026

## Descripción

El programa permite consultar las conexiones entre diferentes ciudades de Europa y encontrar las rutas más cortas y rápidas en tren y carro, utilizando la información del archivo EuropeCities2026.csv.

Se implementó un grafo dirigido y ponderado, una tabla hash con encadenamiento, Merge Sort, los recorridos BFS y DFS y el algoritmo de Dijkstra con un heap propio.

## Archivos del programa

| Archivo | Descripción |
|---|---|
| evidencia4.cpp | Programa principal, lectura del archivo y menú. |
| Graph4.h | Grafo, recorridos y algoritmo de Dijkstra. |
| HashTable4.h | Tabla hash con encadenamiento y rehash. |
| Heap4.h | Heap utilizado en Dijkstra. |
| Sort4.h | Implementación de Merge Sort. |
| Ruta.h | Estructuras de rutas y aristas. |
| Utils.h | Normalización y validación de datos. |
| tests.cpp | Pruebas de las estructuras y experimento hash. |
| EuropeCities2026.csv | Archivo de conexiones entre ciudades. |

## Compilación y ejecución

Desde la carpeta Evidence4, ejecutar los siguientes comandos:

```powershell
g++ evidencia4.cpp -o evidencia4
.\evidencia4.exe
```

Para ejecutar las pruebas individuales:

```powershell
g++ tests.cpp -o tests
.\tests.exe
```

## Opciones del programa

1. Ciudades en orden alfabético.
2. Lista de adyacencias.
3. Recorridos BFS y DFS.
4. Rutas entre dos ciudades.
5. Salir.

## Resultados de la lectura del archivo

| Concepto | Resultado |
|---|---:|
| Renglones leídos | 237 |
| Renglones válidos | 230 |
| Renglones descartados | 7 |
| Ciudades | 85 |
| Conexiones dirigidas | 230 |

Los renglones inválidos fueron reportados y descartados antes de construir el grafo.

## Ordenamiento de ciudades

Se utilizó Merge Sort para ordenar las 85 ciudades.

| Ciudad | Con normalización | Sin normalización |
|---|---:|---:|
| Málaga | 46 | 50 |
| Östersund | 54 | 85 |

Se realizaron 432 comparaciones con normalización y 429 sin normalización.

## Archivos de salida

- output602-1.out: ciudades en orden alfabético.
- output602-2.out: lista de adyacencias.
- output602-3.out: recorrido BFS.
- output602-4.out: recorrido DFS.

Ciudad de inicio utilizada para los recorridos: Madrid.

## Pruebas obligatorias

### 1. Lisboa a Helsinki

| Ruta | Distancia | Tiempo | Tramos |
|---|---:|---:|---:|
| Tren más corta | 4691 km | 63:50 | 15 |
| Tren más rápida | 5642 km | 46:51 | 14 |
| Carro más corta | 5207 km | 55:57 | 11 |
| Carro más rápida | 5207 km | 55:57 | 11 |

Salida de consola:

```text
En tren, la ruta mas corta y la mas rapida son diferentes.
Diferencia de distancia: 951 km
Diferencia de tiempo: 1019 minutos
En carro, la ruta mas corta y la mas rapida son iguales.
El tren es mas rapido.
Diferencia: 9:06
```

### 2. Barcelona a Sevilla

| Ruta | Distancia | Tiempo |
|---|---:|---:|
| Tren más corta | 550 km | 5:40 |
| Tren más rápida | 1099 km | 5:20 |
| Carro más corta | 994 km | 9:49 |
| Carro más rápida | 994 km | 9:49 |

```text
En tren, la ruta mas corta y la mas rapida son diferentes.
Diferencia de distancia: 549 km
Diferencia de tiempo: 20 minutos
En carro, la ruta mas corta y la mas rapida son iguales.
El tren es mas rapido.
Diferencia: 4:29
```

### 3. Sevilla a Barcelona

| Ruta | Distancia | Tiempo |
|---|---:|---:|
| Tren más corta | 550 km | 5:40 |
| Tren más rápida | 1099 km | 5:05 |
| Carro más corta | 993 km | 10:16 |
| Carro más rápida | 1056 km | 9:20 |

```text
En tren, la ruta mas corta y la mas rapida son diferentes.
Diferencia de distancia: 549 km
Diferencia de tiempo: 35 minutos
En carro, la ruta mas corta y la mas rapida son diferentes.
Diferencia de distancia: 63 km
Diferencia de tiempo: 56 minutos
El tren es mas rapido.
Diferencia: 4:15
```

Al comparar ambos sentidos se observa que las distancias, los tiempos y las rutas pueden cambiar debido a que el grafo es dirigido.

### 4. Madrid a Dubrovnik

```text
No hay ruta en tren de Madrid a Dubrovnik

Ruta mas corta en carro
Distancia total: 2719 km
Tiempo total: 32:22
Numero de tramos: 10

Ruta mas rapida en carro
Distancia total: 2719 km
Tiempo total: 32:22
Numero de tramos: 10

Solo existe una ruta en carro.
```

### 5. Madrid a Reykjavik

```text
No hay ruta en tren de Madrid a Reykjavik
No hay ruta en carro de Madrid a Reykjavik
No existe una ruta por ningun medio.
```

### 6. Ciudad inexistente: Graz

Graz aparece en un renglón inválido que no contiene los seis campos requeridos.

```text
Ciudad de origen: Graz
La ciudad Graz no existe. Intenta nuevamente.
```

El programa permite ingresar otra ciudad sin terminar la ejecución.

### 7. Caso adicional: Madrid a Helsinki

| Ruta | Distancia | Tiempo |
|---|---:|---:|
| Tren más corta | 4069 km | 35:22 |
| Tren más rápida | 4619 km | 34:56 |
| Carro más corta | 4265 km | 46:42 |
| Carro más rápida | 4265 km | 46:42 |

```text
En tren, la ruta mas corta y la mas rapida son diferentes.
Diferencia de distancia: 550 km
Diferencia de tiempo: 26 minutos
En carro, la ruta mas corta y la mas rapida son iguales.
El tren es mas rapido.
Diferencia: 11:46
```

## Experimento de funciones hash

Se comparó la función hash polinomial de base 31 con una función que utiliza únicamente el primer carácter del nombre de la ciudad.

| Concepto | Polinomial | Primer carácter |
|---|---:|---:|
| Número de ciudades | 85 | 85 |
| Tamaño final | 197 | 197 |
| Factor de carga | 0.43 | 0.43 |
| Casillas vacías | 127 | 176 |
| Lista más larga esperada | 4 | 10 |
| Lista más larga real | 3 | 15 |
| Número de rehashes | 4 | 4 |
| Comparaciones totales | 102 | 310 |
| Comparaciones promedio | 1.20 | 3.65 |

La función polinomial presentó una mejor distribución de las ciudades y necesitó menos comparaciones durante las búsquedas.

## Pruebas individuales

En tests.cpp se realizaron pruebas de:

- Inserción y búsqueda en la tabla hash.
- Manejo de colisiones y duplicados.
- Rehash.
- Grafo dirigido.
- Merge Sort.
- Lista de adyacencias.
- Recorridos BFS y DFS.
- Dijkstra.
- Relajación de aristas y eliminación perezosa.

Resultados de la validación:

```text
Ruta mas corta: Correcta
Ruta mas rapida: Correcta
Ruta inexistente: Correcta
Validacion de busquedas: Correcta
```

## Evidencias de funcionamiento

Las capturas completas de las pruebas, rutas, predicciones, contadores y resultados se encuentran en el siguiente documento:

[Pruebas de funcionamiento](./PruebasEvidencia4.pdf)

## Reflexión individual

[Reflexión de la Evidencia 4](./ReflexEvidencia4.pdf)

## Video explicativo

https://youtu.be/MxCxxUjzF58
