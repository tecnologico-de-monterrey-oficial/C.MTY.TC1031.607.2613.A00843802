# Evidencia 3 - Estructuras de Datos Jerárquicas

## Descripción

Este programa utiliza las estructuras de datos Heap y BST para procesar registros de un archivo JSON, validar su información, ordenar los registros y realizar búsquedas de direcciones IP.

## Archivos

- `evidencia3.cpp`: Programa principal.
- `Heap3.h`: Implementación de la estructura Heap.
- `BST3.h`: Implementación del árbol binario de búsqueda.
- `NodeT3.h`: Implementación de los nodos del BST.
- `Log3.h`: Estructura de los registros y generación de la clave compuesta.
- `log607-3.json`: Archivo de entrada.
- `output608-1.out`: Registros ordenados de forma descendente.
- `output608-2.out`: Registros ordenados de forma ascendente.
- `ReflexEvidencia3.pdf`: Documentación, resultados y reflexión personal.

## Compilación

Desde la terminal, dentro de la carpeta Evidence3, ejecutar:

```
g++ evidencia3.cpp -o evidencia3
```

## Ejecución

En Windows:

```
.\evidencia3.exe
```

## Funcionalidades

1. Ordenamiento descendente mediante MaxHeap.
2. Ordenamiento ascendente mediante MinHeap.
3. Identificación de las diez direcciones IP más frecuentes.
4. Búsqueda de una dirección IP y presentación de métricas del BST.
5. Salir del programa.

## Uso de inteligencia artificial

Se utilizó ChatGPT como apoyo para comprender conceptos, realizar la lectura del archivo JSON, identificar errores de compilación y generar algunas partes funcionales del código. Parte de esta asistencia excedió los límites establecidos en las instrucciones de la evidencia.

En el documento ReflexEvidencia3.pdf se describen las solicitudes realizadas, las decisiones tomadas y la corrección de una sugerencia incorrecta.

## Pruebas

Las capturas de la Parte A corresponden a las actividades 2.5 y 2.7 realizadas en clase. No se completaron las pruebas específicas solicitadas para la Parte A de esta evidencia.

## Video demostrativo
[Ver video demostrativo](https://www.youtube.com/watch?v=2rcOzePnRcc)