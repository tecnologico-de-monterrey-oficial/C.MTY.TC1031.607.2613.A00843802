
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

    // Prueba del rehash
    cout << endl;
    cout << "ESTADISTICAS INICIALES" << endl;
    tabla.estadisticas(cout);

    tabla.insertar("berlin", 5);
    tabla.insertar("lisboa", 6);
    tabla.insertar("helsinki", 7);

    cout << endl;
    cout << "ANTES DEL REHASH" << endl;
    tabla.estadisticas(cout);

    // La novena ciudad provoca el rehash
    tabla.insertar("sevilla", 8);

    cout << endl;
    cout << "DESPUES DEL REHASH" << endl;
    tabla.imprimir(cout);

    cout << endl;
    tabla.estadisticas(cout);

    // Verificamos que se conserven los indices
    cout << endl;
    cout << "Busqueda de madrid: ";
    cout << tabla.buscar("madrid", comparaciones) << endl;

    cout << "Busqueda de malaga: ";
    cout << tabla.buscar("malaga", comparaciones) << endl;

    cout << "Busqueda de sevilla: ";
    cout << tabla.buscar("sevilla", comparaciones) << endl;

    return 0;
}
