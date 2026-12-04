# Act 3.2 - Hash Tables

Isis Krystal Agramón Leal

A00843802

## Descripción

En esta actividad se implementaron dos tablas hash utilizando encadenamiento y sondeo lineal para almacenar las matrículas de los estudiantes. Se realizaron operaciones de inserción, búsqueda, eliminación y rehash para comparar el comportamiento de ambos métodos.

## Predicciones

### Paso 1

Considero que el sondeo lineal tendrá un promedio de búsqueda mayor, ya que al tener 28 alumnos en una tabla de 31 posiciones existe un factor de carga elevado. Esto puede ocasionar que se formen bloques de casillas ocupadas y que sea necesario recorrer varias posiciones para encontrar una matrícula.

**Resultado:** La predicción fue correcta. El encadenamiento obtuvo un promedio de 1.54 comparaciones, mientras que el sondeo lineal obtuvo un promedio de 2.82 sondeos.

### Paso 3

Considero que fallarán tres búsquedas de alumnos inscritos al no utilizar lápidas, debido a que las casillas eliminadas pueden interrumpir el recorrido de búsqueda.

**Resultado:** Fallaron cinco búsquedas en lugar de tres. No esperaba que las tres bajas afectaran a todos los alumnos inscritos que se buscaron en este paso.

### Función polinomial base 31

Considero que esta función tendrá más colisiones cuando m = 31, debido a que la base de la función coincide con el tamaño de la tabla. Esto puede provocar que los últimos dígitos tengan mayor influencia en el resultado.

**Resultado:** La predicción fue correcta. Se obtuvieron 21 casillas vacías en encadenamiento, una lista máxima de 7 elementos y un bloque máximo de 28 casillas en sondeo lineal.

Esto ocurre porque al multiplicar por 31 y aplicar módulo 31, el resultado anterior se pierde. Por lo tanto, el resultado final depende únicamente del último carácter de la matrícula.

## Función hash propia

Para mi función hash decidí utilizar una función polinomial con base 37, considerando todos los caracteres de la matrícula, incluyendo la letra A.

La función multiplica el resultado anterior por 37, suma el valor del carácter actual y aplica el módulo correspondiente al tamaño de la tabla.

Elegí 37 porque es un número primo diferente de los tamaños utilizados, 31 y 67. Con esto busqué obtener una mejor distribución de las matrículas y reducir las colisiones.

## Comparación de funciones hash

| Función | m | Vacías E | Vacías S | Lista más larga | Bloque más largo |
|---|---:|---:|---:|---:|---:|
| Número mod m | 31 | 14 | 3 | 4 | 26 |
| Número mod m | 67 | 42 | 39 | 2 | 4 |
| Polinomial base 31 | 31 | 21 | 3 | 7 | 28 |
| Polinomial base 31 | 67 | 42 | 39 | 2 | 6 |
| Polinomial base 37 | 31 | 11 | 3 | 2 | 24 |
| Polinomial base 37 | 67 | 43 | 39 | 3 | 5 |

E: encadenamiento.

S: sondeo lineal.

La función de base 37 obtuvo mejores resultados con m = 31, ya que disminuyó la longitud máxima de las listas de 4 a 2 elementos y el bloque máximo de 26 a 24 casillas.

Sin embargo, con m = 67, la función original obtuvo mejores resultados que mi función.

## Comparación del paso 1 y paso 5

| Estadística | Paso 1 | Paso 5 |
|---|---:|---:|
| Número de alumnos | 28 | 28 |
| Factor de carga | 0.90 | 0.90 |
| Casillas vacías en encadenamiento | 14 | 13 |
| Casillas vacías en sondeo lineal | 3 | 2 |
| Colisiones en encadenamiento | 11 | 10 |
| Colisiones en sondeo lineal | 13 | 13 |
| Casillas borradas | 0 | 1 |
| Promedio de comparaciones | 1.54 | 1.50 |
| Promedio de sondeos | 2.82 | 2.82 |

Aunque se mantuvo el mismo número de alumnos, el promedio de comparaciones en encadenamiento disminuyó ligeramente de 1.54 a 1.50. En sondeo lineal, el promedio se mantuvo en 2.82, pero quedó una lápida y disminuyó el