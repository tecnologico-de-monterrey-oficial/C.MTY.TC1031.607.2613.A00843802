//Isis Krystal Agramon Leal
//A00843802

#ifndef Graph4_h
#define Graph4_h

#include <iostream>
#include <string>
#include <vector>
#include "Ruta.h"
#include "HashTable4.h"
#include "Sort4.h"

using namespace std;

class Graph{
private:
    vector<string> ciudades;
    vector<vector<Arista>> adjList;

    TablaEncadenamiento tabla;

    int numAristas;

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
};

// Constructor
inline Graph::Graph(){
    numAristas = 0;
}

// Agrega una ciudad al grafo
inline int Graph::agregarCiudad(string ciudad, string normalizada){
    int comparaciones;

    int indice = tabla.buscar(normalizada, comparaciones);

    // Si la ciudad ya existe regresamos su indice
    if(indice != -1){
        return indice;
    }

    indice = ciudades.size();

    ciudades.push_back(ciudad);

    // Creamos su lista de adyacencias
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

    // Evitamos conexiones duplicadas
    if(existeArista(origen, arista.destino)){
        return false;
    }

    adjList[origen].push_back(arista);
    numAristas++;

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

// Regresa los nombres originales de las ciudades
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

#endif
