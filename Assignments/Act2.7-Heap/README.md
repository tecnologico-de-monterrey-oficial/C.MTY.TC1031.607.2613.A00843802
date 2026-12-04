# Act 2.7 - Árbol Heap: Fila Priorizada

Isis Krystal Agramón Leal - A00843802

## Desarrollo
Se utiliza un vector dinámico para implementar un MaxHeap y un MinHeap. El MaxHeap da prioridad al valor mayor y el MinHeap al menor. El menú permite insertar, eliminar, consultar el tope, verificar si está vacío y consultar el tamaño. Heap Sort utiliza las extracciones de ambos heaps para ordenar una lista de ejemplo.

## Complejidad
- push y pop: O(log n).
- top, empty y size: O(1).
- Constructor con lista: O(n).
- Heap Sort: O(n log n), con memoria auxiliar O(n).

## Compilación
```bash
g++ Heap-test.cpp -o Heap-test
```

## Uso de inteligencia artificial y reflexión
Para esta actividad no utilicé GitHub Copilot, pero sí utilicé
ChatGPT como herramienta de apoyo para estudiar, comprender
el funcionamiento de los Heaps y resolver dudas durante
el desarrollo. Esto me permitió reforzar los conocimientos
vistos en clase y repasar para el examen.