//Isis Krystal Agramon Leal
//A00843802

#ifndef HashTable4_h
#define HashTable4_h

#include <iostream>
#include <string>
#include <vector>
#include <list>

using namespace std;

// Datos de cada ciudad
struct EntradaHash{
    string ciudad;
    int indice;
};

// Funciones hash
inline int funcionHash(const string &ciudad, int m, int tipo = 0){
    if(ciudad.empty()){
        return 0;
    }

    // Funcion del primer caracter
    if(tipo == 1){
        return static_cast<unsigned char>(ciudad[0]) % m;
    }

    // Funcion polinomial con metodo de Horner
    int hash = 0;
    int base = 31;

    for(unsigned char c : ciudad){
        hash = (hash * base + c) % m;
    }

    return hash;
}

// Tabla por encadenamiento
class TablaEncadenamiento{
private:
    vector<list<EntradaHash>> tabla;
    int m;
    int n;
    int tipo;

public:
    TablaEncadenamiento(int funcion = 0);

    bool insertar(string ciudad, int indice);
    int buscar(string ciudad, int &comparaciones);
    void imprimir(ostream &salida);
};

// Constructor
inline TablaEncadenamiento::TablaEncadenamiento(int funcion){
    m = 11;
    n = 0;
    tipo = funcion;

    tabla.resize(m);
}

// Inserta una ciudad y su indice
inline bool TablaEncadenamiento::insertar(string ciudad, int indice){
    int index = funcionHash(ciudad, m, tipo);

    for(const EntradaHash &dato : tabla[index]){
        if(dato.ciudad == ciudad){
            return false;
        }
    }

    tabla[index].push_back({ciudad, indice});
    n++;

    return true;
}

// Busca una ciudad y regresa su indice
inline int TablaEncadenamiento::buscar(string ciudad, int &comparaciones){
    int index = funcionHash(ciudad, m, tipo);
    comparaciones = 0;

    for(const EntradaHash &dato : tabla[index]){
        comparaciones++;

        if(dato.ciudad == ciudad){
            return dato.indice;
        }
    }

    return -1;
}

// Imprime la tabla
inline void TablaEncadenamiento::imprimir(ostream &salida){
    for(int i = 0; i < m; i++){
        salida << "[" << i << "] ";

        if(tabla[i].empty()){
            salida << "-";
        }else{
            for(auto it = tabla[i].begin(); it != tabla[i].end(); it++){
                if(it != tabla[i].begin()){
                    salida << " -> ";
                }

                salida << it->ciudad;
                salida << " (" << it->indice << ")";
            }
        }

        salida << endl;
    }
}

#endif
