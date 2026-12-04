//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

#include "HashTable.h"

// Mostrar resultados en pantalla y en el archivo
void mostrar(stringstream &texto, ofstream &archivo){
    cout << texto.str();
    archivo << texto.str();

    texto.str("");
    texto.clear();
}

int main(){
    ifstream archivo("Students.csv");

    if(!archivo.is_open()){
        cout << "No se pudo abrir Students.csv" << endl;
        return 1;
    }

    vector<string> estudiantes;
    string student;

    while(getline(archivo, student)){
        if(!student.empty() && student.back() == '\r'){
            student.pop_back();
        }

        if(!student.empty()){
            estudiantes.push_back(student);
        }
    }

    archivo.close();

    ofstream encadenamiento("encadenamiento.out");
    ofstream sondeo("sondeo.out");

    if(!encadenamiento.is_open() || !sondeo.is_open()){
        cout << "No se pudieron crear los archivos de salida" << endl;
        return 1;
    }

    TablaEncadenamiento tabla1(31);
    TablaSondeoLineal tabla2(31);
    TablaSondeoLineal sinLapidas(31, false);

    stringstream texto1;
    stringstream texto2;

    int index;
    int comparaciones;
    int sondeos;

    // Paso 1. Cargar las matriculas
    for(const string &student : estudiantes){
        tabla1.insertar(student, index, comparaciones);
        tabla2.insertar(student, index, sondeos);
        sinLapidas.insertar(student, index, sondeos);
    }

    texto1 << "\nENCADENAMIENTO" << endl;
    texto1 << "Paso 1. Carga inicial" << endl;
    tabla1.imprimir(texto1);

    texto1 << "\nEstadisticas" << endl;
    tabla1.estadisticas(texto1);

    texto2 << "\nSONDEO LINEAL" << endl;
    texto2 << "Paso 1. Carga inicial" << endl;
    tabla2.imprimir(texto2);

    texto2 << "\nEstadisticas" << endl;
    tabla2.estadisticas(texto2);

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Paso 2. Bajas
    vector<string> bajas = {
        "A01287161",
        "A01287044",
        "A00844802"
    };

    texto1 << "\nPaso 2. Bajas" << endl;
    texto2 << "\nPaso 2. Bajas" << endl;

    for(const string &student : bajas){
        bool eliminado1 = tabla1.eliminar(student);
        bool eliminado2 = tabla2.eliminar(student);

        sinLapidas.eliminar(student);

        texto1 << student << ": ";
        texto1 << (eliminado1 ? "Eliminado" : "No encontrado");
        texto1 << endl;

        texto2 << student << ": ";
        texto2 << (eliminado2 ? "Eliminado" : "No encontrado");
        texto2 << endl;
    }

    texto1 << endl;
    tabla1.imprimir(texto1);

    texto2 << endl;
    tabla2.imprimir(texto2);

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Paso 3. Busquedas
    vector<string> busquedas = {
        "A01724225",
        "A00846007",
        "A00844457",
        "A00845422",
        "A00843645",
        "A01287161"
    };

    texto1 << "\nPaso 3. Busquedas" << endl;
    texto2 << "\nPaso 3. Busquedas" << endl;

    for(const string &student : busquedas){
        bool encontrado = tabla1.buscar(student, comparaciones);

        texto1 << student << ": ";
        texto1 << (encontrado ? "Encontrado" : "No encontrado");
        texto1 << " | Comparaciones: " << comparaciones << endl;

        index = tabla2.buscar(student, sondeos);

        texto2 << student << ": ";

        if(index != -1){
            texto2 << "Encontrado en [" << index << "]";
        }else{
            texto2 << "No encontrado";
        }

        texto2 << " | Sondeos: " << sondeos << endl;
    }

    // Comparacion sin lapidas
    texto2 << "\nBusquedas sin lapidas" << endl;

    int fallas = 0;

    for(const string &student : busquedas){
        int sondeosOriginales;

        int original = tabla2.buscar(student, sondeosOriginales);
        index = sinLapidas.buscar(student, sondeos);

        texto2 << student << ": ";

        if(index != -1){
            texto2 << "Encontrado en [" << index << "]";
        }else{
            texto2 << "No encontrado";
        }

        texto2 << " | Sondeos: " << sondeos << endl;

        if(original != -1 && index == -1){
            fallas++;
        }
    }

    texto2 << "Busquedas que fallaron por no usar lapidas: ";
    texto2 << fallas << endl;

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Paso 4. Altas
    vector<string> altas = {
        "A00846007",
        "A01700026",
        "A01287161",
        "A01700009"
    };

    texto1 << "\nPaso 4. Altas" << endl;
    texto2 << "\nPaso 4. Altas" << endl;

    for(const string &student : altas){
        bool insertado1 = tabla1.insertar(
            student, index, comparaciones
        );

        texto1 << student << ": ";
        texto1 << (insertado1 ? "Insertado" : "Rechazado");
        texto1 << " | Casilla: " << index;
        texto1 << " | Comparaciones: " << comparaciones;
        texto1 << endl;

        bool insertado2 = tabla2.insertar(
            student, index, sondeos
        );

        texto2 << student << ": ";
        texto2 << (insertado2 ? "Insertado" : "Rechazado");
        texto2 << " | Casilla: " << index;
        texto2 << " | Sondeos: " << sondeos;
        texto2 << endl;
    }

    texto1 << "\nTabla despues de las altas" << endl;
    tabla1.imprimir(texto1);

    texto2 << "\nTabla despues de las altas" << endl;
    tabla2.imprimir(texto2);

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Paso 5. Estadisticas
    texto1 << "\nPaso 5. Estadisticas" << endl;
    tabla1.estadisticas(texto1);

    texto2 << "\nPaso 5. Estadisticas" << endl;
    tabla2.estadisticas(texto2);

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Paso 6. Rehash
    tabla1.rehash(67);
    tabla2.rehash(67);

    texto1 << "\nPaso 6. Rehash a 67" << endl;
    tabla1.imprimir(texto1);

    texto1 << "\nEstadisticas" << endl;
    tabla1.estadisticas(texto1);

    texto2 << "\nPaso 6. Rehash a 67" << endl;
    tabla2.imprimir(texto2);

    texto2 << "\nEstadisticas" << endl;
    tabla2.estadisticas(texto2);

    mostrar(texto1, encadenamiento);
    mostrar(texto2, sondeo);

    // Comparacion de funciones hash
    string funciones[] = {
        "Numero mod m",
        "Polinomial base 31",
        "Polinomial base 37"
    };

    int tamanos[] = {31, 67};

    stringstream resultados;

    resultados << "\nCOMPARACION DE FUNCIONES HASH" << endl;

    resultados << left;
    resultados << setw(24) << "Funcion";
    resultados << setw(6) << "m";
    resultados << setw(12) << "Vacias E";
    resultados << setw(12) << "Vacias S";
    resultados << setw(15) << "Lista mayor";
    resultados << setw(15) << "Bloque mayor";
    resultados << endl;

    for(int tipo = 0; tipo < 3; tipo++){
        for(int tam : tamanos){
            TablaEncadenamiento prueba1(tam, tipo);
            TablaSondeoLineal prueba2(tam, true, tipo);

            for(const string &student : estudiantes){
                prueba1.insertar(student, index, comparaciones);
                prueba2.insertar(student, index, sondeos);
            }

            resultados << setw(24) << funciones[tipo];
            resultados << setw(6) << tam;
            resultados << setw(12) << prueba1.vacias();
            resultados << setw(12) << prueba2.vacias();
            resultados << setw(15) << prueba1.listaMasLarga();
            resultados << setw(15) << prueba2.bloqueMasLargo();
            resultados << endl;
        }
    }

    cout << resultados.str();
    encadenamiento << resultados.str();
    sondeo << resultados.str();

    encadenamiento.close();
    sondeo.close();

    cout << "\nArchivos generados correctamente" << endl;

    return 0;
}