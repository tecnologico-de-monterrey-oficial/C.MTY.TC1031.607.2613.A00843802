//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

#include "HashTable4.h"
#include "Graph4.h"
#include "Sort4.h"

#define PRUEBAS
#include "evidencia4.cpp"

using namespace std;

// Compara las dos funciones hash
void experimentoHash(){
    Graph grafoCSV;
    vector<Ruta> rutas;

    cout << endl;
    cout << "========================================" << endl;
    cout << "Experimento de funciones hash" << endl;
    cout << "========================================" << endl;

    string prediccionPolinomial;
    string prediccionPrimerCaracter;

    // Realizamos las predicciones antes del experimento
    cout << endl;
    cout << "Predicciones del experimento" << endl;

    cout << "Lista mas larga esperada con hash polinomial: ";

    if(!getline(cin, prediccionPolinomial)){
        return;
    }

    cout << "Lista mas larga esperada con primer caracter: ";

    if(!getline(cin, prediccionPrimerCaracter)){
        return;
    }

    cout << endl;

    // Cargamos las ciudades validas del archivo
    if(!cargarArchivo("EuropeCities2026.csv",
                      rutas, grafoCSV)){
        return;
    }

    vector<string> ciudades = grafoCSV.obtenerCiudades();

    if(ciudades.empty()){
        cout << "No hay ciudades para el experimento" << endl;
        return;
    }

    // Creamos las tablas con diferentes funciones hash
    TablaEncadenamiento polinomial(0);
    TablaEncadenamiento primerCaracter(1);

    // Insertamos las mismas ciudades en ambas tablas
    for(int i = 0; i < ciudades.size(); i++){
        string clave = normalizar(ciudades[i]);

        polinomial.insertar(clave, i);

        primerCaracter.insertar(clave, i);
    }

    long long totalPolinomial = 0;
    long long totalPrimerCaracter = 0;

    int comparaciones;

    bool busquedasCorrectas = true;

    // Buscamos todas las ciudades en ambas tablas
    for(int i = 0; i < ciudades.size(); i++){
        string clave = normalizar(ciudades[i]);

        int indicePolinomial =
            polinomial.buscar(clave, comparaciones);

        totalPolinomial += comparaciones;

        int indicePrimerCaracter =
            primerCaracter.buscar(clave, comparaciones);

        totalPrimerCaracter += comparaciones;

        if(indicePolinomial != i ||
           indicePrimerCaracter != i){

            busquedasCorrectas = false;
        }
    }

    // Calculamos las comparaciones promedio
    double promedioPolinomial =
        (double)totalPolinomial / ciudades.size();

    double promedioPrimerCaracter =
        (double)totalPrimerCaracter / ciudades.size();

    cout << fixed << setprecision(2);

    cout << endl;
    cout << "Hash polinomial base 31" << endl;
    cout << endl;

    polinomial.estadisticas(cout);

    cout << "Comparaciones totales de busqueda: ";
    cout << totalPolinomial << endl;

    cout << "Promedio de comparaciones por busqueda exitosa: ";
    cout << promedioPolinomial << endl;

    cout << endl;
    cout << "Hash por primer caracter" << endl;
    cout << endl;

    primerCaracter.estadisticas(cout);

    cout << "Comparaciones totales de busqueda: ";
    cout << totalPrimerCaracter << endl;

    cout << "Promedio de comparaciones por busqueda exitosa: ";
    cout << promedioPrimerCaracter << endl;

    cout << endl;
    cout << "Predicciones y resultados" << endl;

    cout << "Prediccion hash polinomial: ";
    cout << prediccionPolinomial << endl;

    cout << "Lista mas larga real: ";
    cout << polinomial.listaMasLarga() << endl;

    cout << endl;

    cout << "Prediccion primer caracter: ";
    cout << prediccionPrimerCaracter << endl;

    cout << "Lista mas larga real: ";
    cout << primerCaracter.listaMasLarga() << endl;

    cout << endl;
    cout << "Comparacion de funciones hash" << endl;

    if(promedioPolinomial < promedioPrimerCaracter){
        cout << "La funcion polinomial necesita menos ";
        cout << "comparaciones en promedio." << endl;

    }else if(promedioPrimerCaracter < promedioPolinomial){
        cout << "La funcion por primer caracter necesita ";
        cout << "menos comparaciones en promedio." << endl;

    }else{
        cout << "Ambas funciones tienen el mismo ";
        cout << "promedio de comparaciones." << endl;
    }

    cout << "Diferencia de comparaciones promedio: ";
    cout << promedioPrimerCaracter - promedioPolinomial;
    cout << endl;

    if(busquedasCorrectas){
        cout << "Validacion de busquedas: Correcta" << endl;
    }else{
        cout << "Validacion de busquedas: Incorrecta" << endl;
    }
}

// Programa principal de pruebas
int main(){

    // Prueba de la tabla hash
    TablaEncadenamiento tabla;

    int comparaciones;

    cout << "Prueba de tabla hash" << endl;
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
    cout << "Estadisticas de la tabla hash" << endl;

    tabla.estadisticas(cout);

    // Prueba del rehash
    cout << endl;
    cout << "Prueba de rehash" << endl;

    tabla.insertar("berlin", 5);
    tabla.insertar("lisboa", 6);
    tabla.insertar("helsinki", 7);

    cout << endl;
    cout << "Antes del rehash" << endl;

    tabla.estadisticas(cout);

    tabla.insertar("sevilla", 8);

    cout << endl;
    cout << "Despues del rehash" << endl;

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
    cout << "Prueba del grafo dirigido" << endl;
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
    cout << "Prueba de Merge Sort" << endl;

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
    cout << "Ciudades ordenadas del grafo" << endl;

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
    cout << "Prueba de lista de adyacencias" << endl;
    cout << endl;

    grafo.imprimirAdyacencias(cout);

    cout << endl;
    cout << "Indice de madrid: ";
    cout << grafo.buscarCiudad("madrid", comparaciones) << endl;

    cout << "Indice de malaga: ";
    cout << grafo.buscarCiudad("malaga", comparaciones) << endl;

    // Prueba del recorrido BFS
    cout << endl;
    cout << "Prueba de BFS desde Madrid" << endl;

    vector<int> niveles;

    vector<int> recorridoBFS = grafo.BFS(madrid, niveles);

    for(int indice : recorridoBFS){
        cout << "Nivel " << niveles[indice] << ": ";
        cout << grafo.obtenerNombre(indice) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoBFS, cout);

    // Prueba del recorrido DFS
    cout << endl;
    cout << "Prueba de DFS desde Madrid" << endl;

    vector<int> recorridoDFS = grafo.DFS(madrid);

    for(int i = 0; i < recorridoDFS.size(); i++){
        cout << i + 1 << ". ";
        cout << grafo.obtenerNombre(recorridoDFS[i]) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoDFS, cout);

    // Prueba de ciudades no alcanzables
    cout << endl;
    cout << "Prueba de BFS desde Paris" << endl;

    recorridoBFS = grafo.BFS(paris, niveles);

    for(int indice : recorridoBFS){
        cout << "Nivel " << niveles[indice] << ": ";
        cout << grafo.obtenerNombre(indice) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoBFS, cout);

    cout << endl;
    cout << "Prueba de DFS desde Paris" << endl;

    recorridoDFS = grafo.DFS(paris);

    for(int i = 0; i < recorridoDFS.size(); i++){
        cout << i + 1 << ". ";
        cout << grafo.obtenerNombre(recorridoDFS[i]) << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoDFS, cout);

    // Prueba de Dijkstra
    cout << endl;
    cout << "Prueba de Dijkstra: Madrid a Paris" << endl;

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
    cout << "Prueba de ruta inexistente" << endl;

    ResultadoDijkstra sinRuta =
        grafo.dijkstra(paris, madrid, true, false);

    grafo.imprimirResultado(
        sinRuta, paris, madrid, true, false, cout
    );

    // Grafo para probar diferentes rutas
    cout << endl;
    cout << "Prueba de relajacion y eliminacion perezosa";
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
    cout << "Validacion de resultados" << endl;

    vector<int> caminoCorto = {a, c, b, d};
    vector<int> caminoRapido = {a, b, d};

    if(corta.encontrado &&
       corta.distancia == 7 &&
       corta.tiempo == 50 &&
       corta.camino == caminoCorto &&
       corta.descartados == 2){

        cout << "Ruta mas corta: Correcta" << endl;
    }else{
        cout << "Ruta mas corta: Incorrecta" << endl;
    }

    if(rapida.encontrado &&
       rapida.tiempo == 20 &&
       rapida.distancia == 12 &&
       rapida.camino == caminoRapido){

        cout << "Ruta mas rapida: Correcta" << endl;
    }else{
        cout << "Ruta mas rapida: Incorrecta" << endl;
    }

    if(!sinRuta.encontrado){
        cout << "Ruta inexistente: Correcta" << endl;
    }else{
        cout << "Ruta inexistente: Incorrecta" << endl;
    }

    // Experimento de funciones hash con el CSV
    experimentoHash();

    return 0;
}