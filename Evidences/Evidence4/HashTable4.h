//Isis Krystal Agramon Leal
//A00843802

#ifndef HashTable4_h
#define HashTable4_h

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <iomanip>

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
    int rehashes;

    bool esPrimo(int numero);
    int siguientePrimo(int numero);
    void rehash();

public:
    TablaEncadenamiento(int funcion = 0);

    bool insertar(string ciudad, int indice);
    int buscar(string ciudad, int &comparaciones);
    void imprimir(ostream &salida);

    int vacias();
    int listaMasLarga();
    double factorCarga();
    double promedioComparaciones();
    void estadisticas(ostream &salida);
};

// Constructor
inline TablaEncadenamiento::TablaEncadenamiento(int funcion){
    m = 11;
    n = 0;
    tipo = funcion;
    rehashes = 0;

    tabla.resize(m);
}

// Valida si un numero es primo
inline bool TablaEncadenamiento::esPrimo(int numero){
    if(numero < 2){
        return false;
    }

    for(int i = 2; i <= numero / i; i++){
        if(numero % i == 0){
            return false;
        }
    }

    return true;
}

// Encuentra el siguiente numero primo
inline int TablaEncadenamiento::siguientePrimo(int numero){
    while(!esPrimo(numero)){
        numero++;
    }

    return numero;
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

    // Validamos el factor de carga
    if(factorCarga() > 0.75){
        rehash();
    }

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

// Calcula el factor de carga
inline double TablaEncadenamiento::factorCarga(){
    return (double)n / m;
}

// Cuenta las casillas vacias
inline int TablaEncadenamiento::vacias(){
    int total = 0;

    for(int i = 0; i < m; i++){
        if(tabla[i].empty()){
            total++;
        }
    }

    return total;
}

// Encuentra la lista mas larga
inline int TablaEncadenamiento::listaMasLarga(){
    int mayor = 0;

    for(int i = 0; i < m; i++){
        if((int)tabla[i].size() > mayor){
            mayor = tabla[i].size();
        }
    }

    return mayor;
}

// Calcula el promedio de comparaciones
inline double TablaEncadenamiento::promedioComparaciones(){
    if(n == 0){
        return 0;
    }

    long long total = 0;

    for(int i = 0; i < m; i++){
        long long cantidad = tabla[i].size();

        total += cantidad * (cantidad + 1) / 2;
    }

    return (double)total / n;
}

// Aumenta el tamano de la tabla
inline void TablaEncadenamiento::rehash(){
    vector<list<EntradaHash>> anterior = tabla;

    m = siguientePrimo(2 * m);

    tabla.clear();
    tabla.resize(m);

    // Recalculamos la posicion de cada ciudad
    for(const list<EntradaHash> &lista : anterior){
        for(const EntradaHash &dato : lista){
            int index = funcionHash(dato.ciudad, m, tipo);

            tabla[index].push_back(dato);
        }
    }

    rehashes++;
}

// Muestra las estadisticas
inline void TablaEncadenamiento::estadisticas(ostream &salida){
    salida << fixed << setprecision(2);

    salida << "Numero de ciudades: " << n << endl;
    salida << "Tamano de la tabla: " << m << endl;
    salida << "Factor de carga: " << factorCarga() << endl;
    salida << "Casillas vacias: " << vacias() << endl;
    salida << "Lista mas larga: " << listaMasLarga() << endl;
    salida << "Numero de rehashes: " << rehashes << endl;
    salida << "Promedio de comparaciones: ";
    salida << promedioComparaciones() << endl;
}

#endif
