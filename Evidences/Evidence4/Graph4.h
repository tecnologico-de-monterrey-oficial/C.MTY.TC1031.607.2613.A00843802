//Isis Krystal Agramon Leal
//A00843802

#ifndef Graph4_h
#define Graph4_h

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <stack>

#include "Ruta.h"
#include "HashTable4.h"
#include "Sort4.h"
#include "Heap4.h"

using namespace std;

// Elemento que se guarda en el heap
struct NodoDijkstra{
    int vertice;
    long long costo;

    bool operator>(const NodoDijkstra &otro) const{
        if(costo == otro.costo){
            return vertice > otro.vertice;
        }

        return costo > otro.costo;
    }

    bool operator<(const NodoDijkstra &otro) const{
        return otro > *this;
    }
};

// Informacion de la ruta encontrada
struct ResultadoDijkstra{
    bool encontrado = false;

    vector<int> camino;

    long long distancia = 0;
    long long tiempo = 0;

    int tramos = 0;

    long long pushes = 0;
    long long pops = 0;
    long long descartados = 0;
    long long relajaciones = 0;
};

class Graph{
private:
    vector<string> ciudades;
    vector<vector<Arista>> adjList;

    TablaEncadenamiento tabla;

    int numAristas;

    bool vecinosOrdenados;

    string formatoMedio(int tiempo, int distancia);

    void dfsRecursivo(int actual,
                      vector<bool> &visitados,
                      vector<int> &recorrido);

public:
    Graph();

    int agregarCiudad(string ciudad, string normalizada);
    int buscarCiudad(string normalizada, int &comparaciones);

    bool agregarArista(int origen, Arista arista);
    bool existeArista(int origen, int destino);

    int cantidadCiudades();
    int cantidadAristas();

    void imprimir();
    void estadisticasHash(ostream &salida);

    vector<string> obtenerCiudades();
    vector<string> ciudadesOrdenadas(long long &comparaciones);

    vector<int> indicesOrdenados();
    void ordenarVecinos();
    void imprimirAdyacencias(ostream &salida);

    vector<int> BFS(int inicio, vector<int> &niveles);
    vector<int> DFS(int inicio);

    void imprimirNoAlcanzables(
        const vector<int> &recorrido,
        ostream &salida
    );

    string obtenerNombre(int indice);

    string formatoTiempo(long long minutos);

    ResultadoDijkstra dijkstra(
        int origen,
        int destino,
        bool tren,
        bool porTiempo
    );

    void imprimirResultado(
        const ResultadoDijkstra &resultado,
        int origen,
        int destino,
        bool tren,
        bool porTiempo,
        ostream &salida
    );
};

// Constructor
inline Graph::Graph(){
    numAristas = 0;
    vecinosOrdenados = false;
}

// Agrega una ciudad al grafo
inline int Graph::agregarCiudad(string ciudad, string normalizada){
    int comparaciones;

    int indice = tabla.buscar(normalizada, comparaciones);

    if(indice != -1){
        return indice;
    }

    indice = ciudades.size();

    ciudades.push_back(ciudad);

    adjList.push_back(vector<Arista>());

    tabla.insertar(normalizada, indice);

    return indice;
}

// Busca una ciudad mediante la tabla hash
inline int Graph::buscarCiudad(string normalizada, int &comparaciones){
    return tabla.buscar(normalizada, comparaciones);
}

// Valida si existe una conexion
inline bool Graph::existeArista(int origen, int destino){
    if(origen < 0 || origen >= cantidadCiudades()){
        return false;
    }

    for(const Arista &arista : adjList[origen]){
        if(arista.destino == destino){
            return true;
        }
    }

    return false;
}

// Agrega una conexion dirigida
inline bool Graph::agregarArista(int origen, Arista arista){
    if(origen < 0 || origen >= cantidadCiudades()){
        return false;
    }

    if(arista.destino < 0 || arista.destino >= cantidadCiudades()){
        return false;
    }

    if(origen == arista.destino){
        return false;
    }

    if(existeArista(origen, arista.destino)){
        return false;
    }

    adjList[origen].push_back(arista);

    numAristas++;

    vecinosOrdenados = false;

    return true;
}

// Regresa el numero de ciudades
inline int Graph::cantidadCiudades(){
    return ciudades.size();
}

// Regresa el numero de conexiones
inline int Graph::cantidadAristas(){
    return numAristas;
}

// Imprime las conexiones del grafo
inline void Graph::imprimir(){
    for(int i = 0; i < cantidadCiudades(); i++){
        cout << ciudades[i] << " -> ";

        if(adjList[i].empty()){
            cout << "-";
        }

        for(int j = 0; j < adjList[i].size(); j++){
            if(j > 0){
                cout << ", ";
            }

            cout << ciudades[adjList[i][j].destino];
        }

        cout << endl;
    }
}

// Muestra las estadisticas de la tabla hash
inline void Graph::estadisticasHash(ostream &salida){
    tabla.estadisticas(salida);
}

// Regresa los nombres originales
inline vector<string> Graph::obtenerCiudades(){
    return ciudades;
}

// Ordena una copia de las ciudades
inline vector<string> Graph::ciudadesOrdenadas(
    long long &comparaciones){

    vector<string> resultado = ciudades;

    ordenar(resultado, compararCiudades, comparaciones);

    return resultado;
}

// Ordena los indices segun el nombre de cada ciudad
inline vector<int> Graph::indicesOrdenados(){
    vector<int> indices;

    for(int i = 0; i < cantidadCiudades(); i++){
        indices.push_back(i);
    }

    long long comparaciones;

    ordenar(indices,
        [this](int a, int b){
            return compararCiudades(ciudades[a], ciudades[b]);
        },
        comparaciones
    );

    return indices;
}

// Ordena los vecinos de cada ciudad
inline void Graph::ordenarVecinos(){
    if(vecinosOrdenados){
        return;
    }

    long long comparaciones;

    for(int i = 0; i < cantidadCiudades(); i++){
        ordenar(adjList[i],
            [this](const Arista &a, const Arista &b){
                return compararCiudades(
                    ciudades[a.destino],
                    ciudades[b.destino]
                );
            },
            comparaciones
        );
    }

    vecinosOrdenados = true;
}

// Convierte los minutos al formato h:mm
inline string Graph::formatoTiempo(long long minutos){
    if(minutos < 0){
        return "-";
    }

    long long horas = minutos / 60;
    int restantes = minutos % 60;

    string resultado = to_string(horas) + ":";

    if(restantes < 10){
        resultado += "0";
    }

    resultado += to_string(restantes);

    return resultado;
}

// Regresa la informacion de un medio de transporte
inline string Graph::formatoMedio(int tiempo, int distancia){
    if(tiempo == -1 || distancia == -1){
        return "-";
    }

    return formatoTiempo(tiempo) + " "
        + to_string(distancia) + " km";
}

// Imprime la lista de adyacencias ordenada
inline void Graph::imprimirAdyacencias(ostream &salida){
    vector<int> indices = indicesOrdenados();

    ordenarVecinos();

    for(int origen : indices){
        salida << ciudades[origen] << " -> ";

        if(adjList[origen].empty()){
            salida << "-";
        }

        for(int j = 0; j < adjList[origen].size(); j++){
            const Arista &arista = adjList[origen][j];

            if(j > 0){
                salida << ", ";
            }

            salida << ciudades[arista.destino];

            salida << " (tren ";
            salida << formatoMedio(
                arista.tiempoTren,
                arista.distanciaTren
            );

            salida << " | carro ";
            salida << formatoMedio(
                arista.tiempoCarro,
                arista.distanciaCarro
            );

            salida << ")";
        }

        salida << endl;
    }
}

// Regresa el nombre original de una ciudad
inline string Graph::obtenerNombre(int indice){
    return ciudades[indice];
}

// Recorrido por amplitud
inline vector<int> Graph::BFS(int inicio,
                              vector<int> &niveles){

    vector<int> recorrido;

    niveles.assign(cantidadCiudades(), -1);

    if(inicio < 0 || inicio >= cantidadCiudades()){
        return recorrido;
    }

    ordenarVecinos();

    queue<int> pendientes;

    pendientes.push(inicio);
    niveles[inicio] = 0;

    while(!pendientes.empty()){
        int actual = pendientes.front();

        pendientes.pop();

        recorrido.push_back(actual);

        for(const Arista &arista : adjList[actual]){
            int vecino = arista.destino;

            if(niveles[vecino] == -1){
                niveles[vecino] = niveles[actual] + 1;

                pendientes.push(vecino);
            }
        }
    }

    return recorrido;
}

// Funcion auxiliar del recorrido DFS
inline void Graph::dfsRecursivo(
    int actual,
    vector<bool> &visitados,
    vector<int> &recorrido){

    visitados[actual] = true;

    recorrido.push_back(actual);

    for(const Arista &arista : adjList[actual]){
        int vecino = arista.destino;

        if(!visitados[vecino]){
            dfsRecursivo(vecino, visitados, recorrido);
        }
    }
}

// Recorrido por profundidad
inline vector<int> Graph::DFS(int inicio){
    vector<int> recorrido;

    if(inicio < 0 || inicio >= cantidadCiudades()){
        return recorrido;
    }

    ordenarVecinos();

    vector<bool> visitados(cantidadCiudades(), false);

    dfsRecursivo(inicio, visitados, recorrido);

    return recorrido;
}

// Muestra las ciudades que no fueron alcanzadas
inline void Graph::imprimirNoAlcanzables(
    const vector<int> &recorrido,
    ostream &salida){

    vector<bool> visitados(cantidadCiudades(), false);

    for(int indice : recorrido){
        visitados[indice] = true;
    }

    vector<int> indices = indicesOrdenados();

    bool primero = true;

    salida << "No alcanzables: ";

    for(int indice : indices){
        if(!visitados[indice]){
            if(!primero){
                salida << ", ";
            }

            salida << ciudades[indice];

            primero = false;
        }
    }

    if(primero){
        salida << "-";
    }

    salida << endl;
}

// Algoritmo de Dijkstra
inline ResultadoDijkstra Graph::dijkstra(
    int origen,
    int destino,
    bool tren,
    bool porTiempo){

    ResultadoDijkstra resultado;

    int n = cantidadCiudades();

    if(origen < 0 || origen >= n ||
       destino < 0 || destino >= n){
        return resultado;
    }

    ordenarVecinos();

    const long long INF = numeric_limits<long long>::max();

    // Guardamos el menor costo conocido
    vector<long long> costos(n, INF);

    // Guardamos el vertice anterior de cada ciudad
    vector<int> anteriores(n, -1);

    // Guardamos los kilometros y minutos acumulados
    vector<long long> distancias(n, 0);
    vector<long long> tiempos(n, 0);

    // MinHeap de la evidencia anterior
    Heap<NodoDijkstra> pendientes(
        [](const NodoDijkstra &a, const NodoDijkstra &b) {
            return a < b;
        }
    );
    costos[origen] = 0;

    pendientes.push({origen, 0});

    resultado.pushes++;

    while(!pendientes.empty()){
        NodoDijkstra nodo = pendientes.top();

        pendientes.pop();

        resultado.pops++;

        int actual = nodo.vertice;

        // Eliminacion perezosa
        if(nodo.costo != costos[actual]){
            resultado.descartados++;
            continue;
        }

        for(const Arista &arista : adjList[actual]){
            int vecino = arista.destino;

            int tiempo;
            int distancia;

            // Seleccionamos el medio de transporte
            if(tren){
                tiempo = arista.tiempoTren;
                distancia = arista.distanciaTren;
            }else{
                tiempo = arista.tiempoCarro;
                distancia = arista.distanciaCarro;
            }

            // Ignoramos conexiones que no existen
            if(tiempo < 0 || distancia < 0){
                continue;
            }

            // Seleccionamos la metrica
            long long peso;

            if(porTiempo){
                peso = tiempo;
            }else{
                peso = distancia;
            }

            if(costos[actual] > INF - peso){
                continue;
            }

            long long nuevoCosto = costos[actual] + peso;

            // Relajacion de la arista
            if(nuevoCosto < costos[vecino]){
                costos[vecino] = nuevoCosto;

                anteriores[vecino] = actual;

                distancias[vecino] =
                    distancias[actual] + distancia;

                tiempos[vecino] =
                    tiempos[actual] + tiempo;

                pendientes.push({vecino, nuevoCosto});

                resultado.pushes++;
                resultado.relajaciones++;
            }
        }
    }

    // Validamos si existe una ruta
    if(costos[destino] == INF){
        return resultado;
    }

    resultado.encontrado = true;

    resultado.distancia = distancias[destino];
    resultado.tiempo = tiempos[destino];

    // Reconstruimos el camino desde el destino
    stack<int> caminoInvertido;

    int actual = destino;

    while(actual != -1){
        caminoInvertido.push(actual);

        actual = anteriores[actual];
    }

    // Guardamos el camino desde el origen
    while(!caminoInvertido.empty()){
        resultado.camino.push_back(
            caminoInvertido.top()
        );

        caminoInvertido.pop();
    }

    resultado.tramos = resultado.camino.size() - 1;

    return resultado;
}

// Imprime el resultado de Dijkstra
inline void Graph::imprimirResultado(
    const ResultadoDijkstra &resultado,
    int origen,
    int destino,
    bool tren,
    bool porTiempo,
    ostream &salida){

    string medio;

    if(tren){
        medio = "tren";
    }else{
        medio = "carro";
    }

    salida << endl;

    if(porTiempo){
        salida << "Ruta mas rapida en " << medio << endl;
    }else{
        salida << "Ruta mas corta en " << medio << endl;
    }

    if(!resultado.encontrado){
        salida << "No hay ruta en " << medio;
        salida << " de " << ciudades[origen];
        salida << " a " << ciudades[destino] << endl;
    }else{
        salida << "Ruta: ";

        for(int i = 0; i < resultado.camino.size(); i++){
            if(i > 0){
                salida << " -> ";
            }

            salida << ciudades[resultado.camino[i]];
        }

        salida << endl;

        salida << "Distancia total: ";
        salida << resultado.distancia << " km" << endl;

        salida << "Tiempo total: ";
        salida << formatoTiempo(resultado.tiempo) << endl;

        salida << "Numero de tramos: ";
        salida << resultado.tramos << endl;
    }

    salida << "Push: " << resultado.pushes << endl;
    salida << "Pop: " << resultado.pops << endl;

    salida << "Pop descartados: ";
    salida << resultado.descartados << endl;

    salida << "Relajaciones: ";
    salida << resultado.relajaciones << endl;
}

#endif
