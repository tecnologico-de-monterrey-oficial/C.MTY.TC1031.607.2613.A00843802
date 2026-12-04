//Isis Krystal Agramón Leal
//A00843802
#include <iostream>
#include <vector>
#include <limits>
#include <cstdlib>
#include "Heap.h"
#include "MinHeap.h"
using namespace std;

int leerEntero() {
    int dato;
    while (!(cin >> dato)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingresa un entero: ";
    }
    return dato;
}

// Ordenamos utilizando las filas priorizadas
void heapSort(vector<int> list) {
    MinHeap<int> minHeap(list);
    Heap<int> maxHeap(list);
    cout << "Ascendente: ";
    while (!minHeap.empty()) {
        cout << minHeap.pop() << " ";
    }
    cout << "\nDescendente: ";
    while (!maxHeap.empty()) {
        cout << maxHeap.pop() << " ";
    }
    cout << endl;
}

template <typename H>
void menuHeap(H &heap) {
    int opcion;
    do {
        cout << "\n1. Insertar\n2. Eliminar tope\n3. Consultar tope\n";
        cout << "4. Verificar si esta vacio\n5. Obtener tamano\n";
        cout << "6. Imprimir\n7. Regresar\nOpcion: ";
        opcion = leerEntero();
        switch (opcion) {
            case 1:
                cout << "Dato: ";
                heap.push(leerEntero());
                break;
            case 2:
                if (heap.empty()) cout << "Heap vacio" << endl;
                else cout << "Eliminado: " << heap.pop() << endl;
                break;
            case 3:
                if (heap.empty()) cout << "Heap vacio" << endl;
                else cout << "Tope: " << heap.top() << endl;
                break;
            case 4:
                cout << (heap.empty() ? "Esta vacio" : "No esta vacio") << endl;
                break;
            case 5:
                cout << "Tamano: " << heap.size() << endl;
                break;
            case 6:
                heap.print();
                break;
            case 7:
                break;
            default:
                cout << "Opcion invalida" << endl;
        }
    } while (opcion != 7);
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    vector<int> list{30, 50, 20, 90, 40, 80, 70};
    int opcion;
    do {
        cout << "\n1. MaxHeap\n2. MinHeap\n3. Heap Sort\n4. Salir\nOpcion: ";
        opcion = leerEntero();
        switch (opcion) {
            case 1: menuHeap(maxHeap); break;
            case 2: menuHeap(minHeap); break;
            case 3: heapSort(list); break;
            case 4: break;
            default: cout << "Opcion invalida" << endl;
        }
    } while (opcion != 4);
    return 0;
}