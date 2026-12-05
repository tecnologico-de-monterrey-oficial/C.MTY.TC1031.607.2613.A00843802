//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include <string>
#include <vector>

#include "HashTable4.h"
#include "Graph4.h"
#include "Sort4.h"

using namespace std;

int main(){

    // Prueba de la tabla hash
    TablaEncadenamiento tabla;

    int comparaciones;

    cout << "PRUEBA DE TABLA HASH" << endl;
    cout << endl;

    tabla.insertar("madrid", 0);
    tabla.insertar("barcelona", 1);
    tabla.insertar("malaga", 2);
    tabla.insertar("paris", 3);
    tabla.insertar("roma", 4);

    tabla.imprimir(cout);

    cout << endl;

    int resultado = tabla.buscar("malaga", comparaciones);

    cout << "Busqueda de malaga: " << resultado << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    resultado = tabla.buscar("tokio", comparaciones);

    cout << "Busqueda de tokio: " << resultado << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    cout << "Insercion duplicada de madrid: ";
    cout << tabla.insertar("madrid", 5) << endl;

    cout << endl;
    cout << "ESTADISTICAS DE LA TABLA HASH" << endl;

    tabla.estadisticas(cout);

    // Prueba del rehash
    cout << endl;
    cout << "PRUEBA DE REHASH" << endl;

    tabla.insertar("berlin", 5);
    tabla.insertar("lisboa", 6);
    tabla.insertar("helsinki", 7);

    cout << endl;
    cout << "ANTES DEL REHASH" << endl;

    tabla.estadisticas(cout);

    tabla.insertar("sevilla", 8);

    cout << endl;
    cout << "DESPUES DEL REHASH" << endl;

    tabla.imprimir(cout);

    cout << endl;

    tabla.estadisticas(cout);

    cout << endl;

    resultado = tabla.buscar("madrid", comparaciones);

    cout << "Busqueda de madrid: " << resultado << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    resultado = tabla.buscar("malaga", comparaciones);

    cout << "Busqueda de malaga: " << resultado << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    resultado = tabla.buscar("sevilla", comparaciones);

    cout << "Busqueda de sevilla: " << resultado << endl;
    cout << "Comparaciones: " << comparaciones << endl;

    // Prueba del grafo dirigido
    cout << endl;
    cout << "PRUEBA DEL GRAFO DIRIGIDO" << endl;
    cout << endl;

    Graph grafo;

    int madrid = grafo.agregarCiudad("Madrid", "madrid");

    int barcelona = grafo.agregarCiudad(
        "Barcelona", "barcelona"
    );

    int malaga = grafo.agregarCiudad("Málaga", "malaga");

    int paris = grafo.agregarCiudad("París", "paris");

    grafo.agregarArista(
        madrid, {barcelona, 150, 620, 360, 625}
    );

    grafo.agregarArista(
        barcelona, {madrid, 160, 630, 370, 625}
    );

    grafo.agregarArista(
        madrid, {malaga, 180, 530, 320, 540}
    );

    grafo.agregarArista(
        barcelona, {paris, 390, 1030, 600, 1040}
    );

    grafo.agregarArista(
        malaga, {paris, -1, -1, 1080, 1800}
    );

    grafo.imprimir();

    cout << endl;

    cout << "Numero de ciudades: ";
    cout << grafo.cantidadCiudades() << endl;

    cout << "Numero de conexiones: ";
    cout << grafo.cantidadAristas() << endl;

    cout << "Existe Madrid -> Malaga: ";
    cout << grafo.existeArista(madrid, malaga) << endl;

    cout << "Existe Malaga -> Madrid: ";
    cout << grafo.existeArista(malaga, madrid) << endl;

    cout << "Insercion de conexion duplicada: ";

    cout << grafo.agregarArista(
        madrid, {barcelona, 150, 620, 360, 625}
    ) << endl;

    cout << "Busqueda de malaga: ";
    cout << grafo.buscarCiudad("malaga", comparaciones) << endl;

    // Prueba de Merge Sort
    cout << endl;
    cout << "PRUEBA DE MERGE SORT" << endl;

    vector<string> nombres = {
        "Östersund",
        "Zaragoza",
        "Málaga",
        "Madrid",
        "Ámsterdam",
        "Barcelona",
        "París"
    };

    long long comparacionesOrdenamiento;

    ordenar(
        nombres,
        compararCiudades,
        comparacionesOrdenamiento
    );

    for(const string &nombre : nombres){
        cout << nombre << endl;
    }

    cout << "Comparaciones: ";
    cout << comparacionesOrdenamiento << endl;

    cout << endl;
    cout << "CIUDADES ORDENADAS DEL GRAFO" << endl;

    vector<string> ordenadas =
        grafo.ciudadesOrdenadas(comparacionesOrdenamiento);

    for(const string &nombre : ordenadas){
        cout << nombre << endl;
    }

    cout << endl;
    cout << "Indice original de malaga: ";
    cout << grafo.buscarCiudad("malaga", comparaciones) << endl;

    // Prueba de la lista de adyacencias
    cout << endl;
    cout << "PRUEBA DE LISTA DE ADYACENCIAS" << endl;
    cout << endl;

    grafo.imprimirAdyacencias(cout);

    cout << endl;
    cout << "Indice de madrid: ";
    cout << grafo.buscarCiudad("madrid", comparaciones) << endl;

    cout << "Indice de malaga: ";
    cout << grafo.buscarCiudad("malaga", comparaciones) << endl;

    // Prueba del recorrido BFS
    cout << endl;
    cout << "PRUEBA DE BFS DESDE MADRID" << endl;

    vector<int> niveles;

    vector<int> recorridoBFS = grafo.BFS(madrid, niveles);

    for(int indice : recorridoBFS){
        cout << "Nivel " << niveles[indice] << ": ";
        cout << grafo.obtenerNombre(indice) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoBFS, cout);

    // Prueba del recorrido DFS
    cout << endl;
    cout << "PRUEBA DE DFS DESDE MADRID" << endl;

    vector<int> recorridoDFS = grafo.DFS(madrid);

    for(int i = 0; i < recorridoDFS.size(); i++){
        cout << i + 1 << ". ";
        cout << grafo.obtenerNombre(recorridoDFS[i]) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoDFS, cout);

    // Prueba de ciudades no alcanzables
    cout << endl;
    cout << "PRUEBA DE BFS DESDE PARIS" << endl;

    recorridoBFS = grafo.BFS(paris, niveles);

    for(int indice : recorridoBFS){
        cout << "Nivel " << niveles[indice] << ": ";
        cout << grafo.obtenerNombre(indice) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoBFS, cout);

    cout << endl;
    cout << "PRUEBA DE DFS DESDE PARIS" << endl;

    recorridoDFS = grafo.DFS(paris);

    for(int i = 0; i < recorridoDFS.size(); i++){
        cout << i + 1 << ". ";
        cout << grafo.obtenerNombre(recorridoDFS[i]) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoDFS, cout);

    // Prueba de Dijkstra
    cout << endl;
    cout << "PRUEBA DE DIJKSTRA: MADRID A PARIS" << endl;

    ResultadoDijkstra trenCorta =
        grafo.dijkstra(madrid, paris, true, false);

    ResultadoDijkstra trenRapida =
        grafo.dijkstra(madrid, paris, true, true);

    ResultadoDijkstra carroCorta =
        grafo.dijkstra(madrid, paris, false, false);

    ResultadoDijkstra carroRapida =
        grafo.dijkstra(madrid, paris, false, true);

    grafo.imprimirResultado(
        trenCorta, madrid, paris, true, false, cout
    );

    grafo.imprimirResultado(
        trenRapida, madrid, paris, true, true, cout
    );

    grafo.imprimirResultado(
        carroCorta, madrid, paris, false, false, cout
    );

    grafo.imprimirResultado(
        carroRapida, madrid, paris, false, true, cout
    );

    // Prueba de una ruta inexistente
    cout << endl;
    cout << "PRUEBA DE RUTA INEXISTENTE" << endl;

    ResultadoDijkstra sinRuta =
        grafo.dijkstra(paris, madrid, true, false);

    grafo.imprimirResultado(
        sinRuta, paris, madrid, true, false, cout
    );

    // Grafo para probar diferentes rutas
    cout << endl;
    cout << "PRUEBA DE RELAJACION Y ELIMINACION PEREZOSA";
    cout << endl;

    Graph grafoPrueba;

    int a = grafoPrueba.agregarCiudad("A", "a");
    int b = grafoPrueba.agregarCiudad("B", "b");
    int c = grafoPrueba.agregarCiudad("C", "c");
    int d = grafoPrueba.agregarCiudad("D", "d");

    grafoPrueba.agregarArista(
        a, {b, 10, 10, 10, 10}
    );

    grafoPrueba.agregarArista(
        a, {c, 20, 2, 20, 2}
    );

    grafoPrueba.agregarArista(
        c, {b, 20, 3, 20, 3}
    );

    grafoPrueba.agregarArista(
        b, {d, 10, 2, 10, 2}
    );

    grafoPrueba.agregarArista(
        c, {d, 5, 20, 5, 20}
    );

    grafoPrueba.imprimirAdyacencias(cout);

    ResultadoDijkstra corta =
        grafoPrueba.dijkstra(a, d, true, false);

    ResultadoDijkstra rapida =
        grafoPrueba.dijkstra(a, d, true, true);

    grafoPrueba.imprimirResultado(
        corta, a, d, true, false, cout
    );

    grafoPrueba.imprimirResultado(
        rapida, a, d, true, true, cout
    );

    cout << endl;
    cout << "VALIDACION DE RESULTADOS" << endl;

    vector<int> caminoCorto = {a, c, b, d};
    vector<int> caminoRapido = {a, b, d};

    if(corta.encontrado &&
       corta.distancia == 7 &&
       corta.tiempo == 50 &&
       corta.camino == caminoCorto &&
       corta.descartados == 2){

        cout << "Ruta mas corta: CORRECTA" << endl;
    }else{
        cout << "Ruta mas corta: INCORRECTA" << endl;
    }

    if(rapida.encontrado &&
       rapida.tiempo == 20 &&
       rapida.distancia == 12 &&
       rapida.camino == caminoRapido){

        cout << "Ruta mas rapida: CORRECTA" << endl;
    }else{
        cout << "Ruta mas rapida: INCORRECTA" << endl;
    }

    if(!sinRuta.encontrado){
        cout << "Ruta inexistente: CORRECTA" << endl;
    }else{
        cout << "Ruta inexistente: INCORRECTA" << endl;
    }

    return 0;
}
