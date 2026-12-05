//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include "HashTable4.h"

using namespace std;

int main(){
    TablaEncadenamiento tabla;
    int comparaciones;

    tabla.insertar("madrid", 0);
    tabla.insertar("barcelona", 1);
    tabla.insertar("malaga", 2);
    tabla.insertar("paris", 3);
    tabla.insertar("roma", 4);

    cout << "PRUEBA DE TABLA HASH" << endl;
    tabla.imprimir(cout);

    cout << endl;
    cout << "Busqueda de malaga: ";
    cout << tabla.buscar("malaga", comparaciones) << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    cout << endl;
    cout << "Busqueda de tokio: ";
    cout << tabla.buscar("tokio", comparaciones) << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    cout << endl;
    cout << "Insercion duplicada: ";
    cout << tabla.insertar("madrid", 5) << endl;

    return 0;
}
