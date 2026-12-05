
//Isis Krystal Agramon Leal
//A00843802

#ifndef Sort4_h
#define Sort4_h

#include <vector>
#include <string>
#include "Utils.h"

using namespace std;

// Compara los nombres normalizados
inline bool compararCiudades(const string &a, const string &b){
    string nombreA = normalizar(a);
    string nombreB = normalizar(b);

    if(nombreA == nombreB){
        return a < b;
    }

    return nombreA < nombreB;
}

// Combina dos partes ordenadas
template <class T, class Comparador>
void merge(vector<T> &datos, int inicio, int medio,
           int fin, Comparador comparar, long long &comparaciones){

    vector<T> izquierda;
    vector<T> derecha;

    for(int i = inicio; i <= medio; i++){
        izquierda.push_back(datos[i]);
    }

    for(int i = medio + 1; i <= fin; i++){
        derecha.push_back(datos[i]);
    }

    int i = 0;
    int j = 0;
    int k = inicio;

    while(i < izquierda.size() && j < derecha.size()){
        comparaciones++;

        if(comparar(derecha[j], izquierda[i])){
            datos[k] = derecha[j];
            j++;
        }else{
            datos[k] = izquierda[i];
            i++;
        }

        k++;
    }

    while(i < izquierda.size()){
        datos[k] = izquierda[i];
        i++;
        k++;
    }

    while(j < derecha.size()){
        datos[k] = derecha[j];
        j++;
        k++;
    }
}

// Divide el vector recursivamente
template <class T, class Comparador>
void mergeSort(vector<T> &datos, int inicio, int fin,
               Comparador comparar, long long &comparaciones){

    if(inicio >= fin){
        return;
    }

    int medio = inicio + (fin - inicio) / 2;

    mergeSort(datos, inicio, medio, comparar, comparaciones);
    mergeSort(datos, medio + 1, fin, comparar, comparaciones);

    merge(datos, inicio, medio, fin, comparar, comparaciones);
}

// Ordena el vector completo
template <class T, class Comparador>
void ordenar(vector<T> &datos, Comparador comparar,
             long long &comparaciones){

    comparaciones = 0;

    if(!datos.empty()){
        mergeSort(datos, 0, datos.size() - 1,
                  comparar, comparaciones);
    }
}

#endif