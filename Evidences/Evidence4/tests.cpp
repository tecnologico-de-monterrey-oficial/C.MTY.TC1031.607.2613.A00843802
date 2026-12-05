//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include "HashTable4.h"
#include "Graph4.h"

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

    // Pruebas del grafo
    cout << endl;
    cout << "PRUEBA DEL GRAFO" << endl;

    Graph grafo;

    int madrid = grafo.agregarCiudad("Madrid", "madrid");
    int barcelona = grafo.agregarCiudad("Barcelona", "barcelona");
    int malaga = grafo.agregarCiudad("Málaga", "malaga");
    int paris = grafo.agregarCiudad("París", "paris");

    // Destino, tiempo tren, distancia tren,
    // tiempo carro, distancia carro

    grafo.agregarArista(madrid, {barcelona, 150, 620, 360, 625});
    grafo.agregarArista(barcelona, {madrid, 160, 630, 370, 625});
    grafo.agregarArista(madrid, {malaga, 180, 530, 320, 540});
    grafo.agregarArista(barcelona, {paris, 390, 1030, 600, 1040});
    grafo.agregarArista(malaga, {paris, -1, -1, 1080, 1800});

    grafo.imprimir();

    

    cout << endl;
    cout << "Ciudades: " << grafo.cantidadCiudades() << endl;
    cout << "Aristas: " << grafo.cantidadAristas() << endl;

    cout << "Madrid -> Malaga: ";
    cout << grafo.existeArista(madrid, malaga) << endl;

    cout << "Malaga -> Madrid: ";
    cout << grafo.existeArista(malaga, madrid) << endl;

    cout << "Conexion duplicada: ";
    cout << grafo.agregarArista(madrid, {malaga, 180, 530, 320, 540}) << endl;

    cout << "Busqueda de malaga: ";
    cout << grafo.buscarCiudad("malaga", comparaciones) << endl;

    return 0;
}
