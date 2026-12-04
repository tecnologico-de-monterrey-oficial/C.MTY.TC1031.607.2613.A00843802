//Isis Krystal Agramon Leal
//A00843802

#ifndef HashTable_h
#define HashTable_h

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <iomanip>
#include <algorithm>
using namespace std;

// Funciones hash
int funcionHash(string student, int m, int tipo = 0){
    if(tipo == 0){
        return stoi(student.substr(1)) % m;
    }

    int hash = 0;
    int base = 31;

    if(tipo == 2){
        base = 37;
    }

    for(char c : student){
        hash = (hash * base + c) % m;
    }

    return hash;
}

// Tabla por encadenamiento
class TablaEncadenamiento{
private:
    vector<list<string>> tabla;
    int m;
    int n;
    int tipo;

public:
    TablaEncadenamiento(int tam, int funcion = 0);

    bool insertar(string student, int &index, int &comparaciones);
    bool buscar(string student, int &comparaciones);
    bool eliminar(string student);

    void imprimir(ostream &salida);
    void estadisticas(ostream &salida);
    void rehash(int nuevoM);

    int vacias();
    int listaMasLarga();
};

TablaEncadenamiento::TablaEncadenamiento(int tam, int funcion){
    m = tam;
    n = 0;
    tipo = funcion;
    tabla.resize(m);
}

bool TablaEncadenamiento::insertar(string student, int &index, int &comparaciones){
    index = funcionHash(student, m, tipo);
    comparaciones = 0;

    for(const string &dato : tabla[index]){
        comparaciones++;

        if(dato == student){
            return false;
        }
    }

    tabla[index].push_back(student);
    n++;

    return true;
}

bool TablaEncadenamiento::buscar(string student, int &comparaciones){
    int index = funcionHash(student, m, tipo);
    comparaciones = 0;

    for(const string &dato : tabla[index]){
        comparaciones++;

        if(dato == student){
            return true;
        }
    }

    return false;
}

bool TablaEncadenamiento::eliminar(string student){
    int index = funcionHash(student, m, tipo);

    for(auto it = tabla[index].begin(); it != tabla[index].end(); it++){
        if(*it == student){
            tabla[index].erase(it);
            n--;

            return true;
        }
    }

    return false;
}

void TablaEncadenamiento::imprimir(ostream &salida){
    for(int i = 0; i < m; i++){
        salida << "[" << i << "] ";

        if(tabla[i].empty()){
            salida << "-";
        }else{
            for(auto it = tabla[i].begin(); it != tabla[i].end(); it++){
                if(it != tabla[i].begin()){
                    salida << " -> ";
                }

                salida << *it;
            }
        }

        salida << endl;
    }
}

int TablaEncadenamiento::vacias(){
    int total = 0;

    for(int i = 0; i < m; i++){
        if(tabla[i].empty()){
            total++;
        }
    }

    return total;
}

int TablaEncadenamiento::listaMasLarga(){
    int mayor = 0;

    for(int i = 0; i < m; i++){
        mayor = max(mayor, (int)tabla[i].size());
    }

    return mayor;
}

void TablaEncadenamiento::estadisticas(ostream &salida){
    int colisiones = 0;
    int totalComparaciones = 0;
    int comparaciones;

    for(int i = 0; i < m; i++){
        if(tabla[i].size() > 1){
            colisiones += tabla[i].size() - 1;
        }

        for(const string &student : tabla[i]){
            buscar(student, comparaciones);
            totalComparaciones += comparaciones;
        }
    }

    double promedio = 0;

    if(n > 0){
        promedio = (double)totalComparaciones / n;
    }

    salida << fixed << setprecision(2);
    salida << "Numero de alumnos: " << n << endl;
    salida << "Tamano de la tabla: " << m << endl;
    salida << "Factor de carga: " << (double)n / m << endl;
    salida << "Casillas vacias: " << vacias() << endl;
    salida << "Colisiones: " << colisiones << endl;
    salida << "Lista mas larga: " << listaMasLarga() << endl;
    salida << "Promedio de comparaciones: " << promedio << endl;
}

void TablaEncadenamiento::rehash(int nuevoM){
    vector<list<string>> anterior = tabla;

    m = nuevoM;
    n = 0;

    tabla.clear();
    tabla.resize(m);

    int index;
    int comparaciones;

    for(const list<string> &lista : anterior){
        for(const string &student : lista){
            insertar(student, index, comparaciones);
        }
    }
}

// Estados de las casillas
enum Estado{
    VACIA,
    OCUPADA,
    BORRADA
};

struct Casilla{
    string student;
    Estado estado = VACIA;
};

// Tabla por sondeo lineal
class TablaSondeoLineal{
private:
    vector<Casilla> tabla;
    int m;
    int n;
    int tipo;
    bool lapidas;

public:
    TablaSondeoLineal(int tam, bool usarLapidas = true, int funcion = 0);

    bool insertar(string student, int &index, int &sondeos);
    int buscar(string student, int &sondeos);
    bool eliminar(string student);

    void imprimir(ostream &salida);
    void estadisticas(ostream &salida);
    void rehash(int nuevoM);

    int vacias();
    int borradas();
    int bloqueMasLargo();
};

TablaSondeoLineal::TablaSondeoLineal(int tam, bool usarLapidas, int funcion){
    m = tam;
    n = 0;
    tipo = funcion;
    lapidas = usarLapidas;

    tabla.resize(m);
}

bool TablaSondeoLineal::insertar(string student, int &index, int &sondeos){
    int h = funcionHash(student, m, tipo);
    int primeraBorrada = -1;

    sondeos = 0;
    index = -1;

    for(int i = 0; i < m; i++){
        int posicion = (h + i) % m;
        sondeos++;

        if(tabla[posicion].estado == OCUPADA){
            if(tabla[posicion].student == student){
                index = posicion;
                return false;
            }
        }

        if(tabla[posicion].estado == BORRADA){
            if(primeraBorrada == -1){
                primeraBorrada = posicion;
            }
        }

        if(tabla[posicion].estado == VACIA){
            if(primeraBorrada != -1){
                index = primeraBorrada;
            }else{
                index = posicion;
            }

            tabla[index].student = student;
            tabla[index].estado = OCUPADA;
            n++;

            return true;
        }
    }

    // Reutilizar una lapida si no existen casillas vacias
    if(primeraBorrada != -1){
        index = primeraBorrada;

        tabla[index].student = student;
        tabla[index].estado = OCUPADA;
        n++;

        return true;
    }

    return false;
}

int TablaSondeoLineal::buscar(string student, int &sondeos){
    int h = funcionHash(student, m, tipo);
    sondeos = 0;

    for(int i = 0; i < m; i++){
        int index = (h + i) % m;
        sondeos++;

        if(tabla[index].estado == VACIA){
            return -1;
        }

        if(tabla[index].estado == OCUPADA){
            if(tabla[index].student == student){
                return index;
            }
        }
    }

    return -1;
}

bool TablaSondeoLineal::eliminar(string student){
    int sondeos;
    int index = buscar(student, sondeos);

    if(index == -1){
        return false;
    }

    tabla[index].student = "";

    if(lapidas){
        tabla[index].estado = BORRADA;
    }else{
        tabla[index].estado = VACIA;
    }

    n--;

    return true;
}

void TablaSondeoLineal::imprimir(ostream &salida){
    for(int i = 0; i < m; i++){
        salida << "[" << i << "] ";

        if(tabla[i].estado == VACIA){
            salida << "VACIA";
        }else if(tabla[i].estado == BORRADA){
            salida << "BORRADA";
        }else{
            salida << tabla[i].student;
            salida << " (h=";
            salida << funcionHash(tabla[i].student, m, tipo);
            salida << ")";
        }

        salida << endl;
    }
}

int TablaSondeoLineal::vacias(){
    int total = 0;

    for(int i = 0; i < m; i++){
        if(tabla[i].estado == VACIA){
            total++;
        }
    }

    return total;
}

int TablaSondeoLineal::borradas(){
    int total = 0;

    for(int i = 0; i < m; i++){
        if(tabla[i].estado == BORRADA){
            total++;
        }
    }

    return total;
}

int TablaSondeoLineal::bloqueMasLargo(){
    int mayor = 0;
    int actual = 0;

    // Considerar bloques que continuan al inicio de la tabla
    for(int i = 0; i < 2 * m; i++){
        int index = i % m;

        if(tabla[index].estado != VACIA){
            actual++;
            mayor = max(mayor, actual);
        }else{
            actual = 0;
        }
    }

    return min(mayor, m);
}

void TablaSondeoLineal::estadisticas(ostream &salida){
    int colisiones = 0;
    int totalSondeos = 0;
    int sondeos;

    for(int i = 0; i < m; i++){
        if(tabla[i].estado == OCUPADA){
            int h = funcionHash(tabla[i].student, m, tipo);

            if(h != i){
                colisiones++;
            }

            buscar(tabla[i].student, sondeos);
            totalSondeos += sondeos;
        }
    }

    double promedio = 0;

    if(n > 0){
        promedio = (double)totalSondeos / n;
    }

    salida << fixed << setprecision(2);
    salida << "Numero de alumnos: " << n << endl;
    salida << "Tamano de la tabla: " << m << endl;
    salida << "Factor de carga: " << (double)n / m << endl;
    salida << "Casillas vacias: " << vacias() << endl;
    salida << "Colisiones: " << colisiones << endl;
    salida << "Casillas borradas: " << borradas() << endl;
    salida << "Bloque mas largo: " << bloqueMasLargo() << endl;
    salida << "Promedio de sondeos: " << promedio << endl;
}

void TablaSondeoLineal::rehash(int nuevoM){
    vector<Casilla> anterior = tabla;

    m = nuevoM;
    n = 0;

    tabla.clear();
    tabla.resize(m);

    int index;
    int sondeos;

    for(const Casilla &casilla : anterior){
        if(casilla.estado == OCUPADA){
            insertar(casilla.student, index, sondeos);
        }
    }
}

#endif