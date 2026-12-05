//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "Graph4.h"
#include "Ruta.h"
#include "Utils.h"
#include "Sort4.h"

using namespace std;

// Separa los campos de un renglon
vector<string> separarCampos(string renglon){
    vector<string> campos;
    string campo = "";

    for(char c : renglon){
        if(c == ','){
            campos.push_back(limpiar(campo));
            campo = "";
        }else{
            campo += c;
        }
    }

    // Agregamos el ultimo campo aunque este vacio
    campos.push_back(limpiar(campo));

    return campos;
}

// Valida un renglon del archivo
bool validarRuta(const vector<string> &campos,
                 Ruta &ruta, string &motivo){

    if(campos.size() != 6){
        motivo = "Numero incorrecto de campos";
        return false;
    }

    ruta.origen = campos[0];
    ruta.destino = campos[1];

    if(ruta.origen.empty() || ruta.destino.empty()){
        motivo = "Ciudad de origen o destino vacia";
        return false;
    }

    if(normalizar(ruta.origen) == normalizar(ruta.destino)){
        motivo = "Origen y destino son la misma ciudad";
        return false;
    }

    if(!validarMedio(campos[2], campos[3],
                     ruta.tiempoTren, ruta.distanciaTren)){

        motivo = "Tiempo o distancia de tren invalido";
        return false;
    }

    if(!validarMedio(campos[4], campos[5],
                     ruta.tiempoCarro, ruta.distanciaCarro)){

        motivo = "Tiempo o distancia de carro invalido";
        return false;
    }

    if(ruta.tiempoTren == -1 && ruta.tiempoCarro == -1){
        motivo = "No existe ningun medio de transporte";
        return false;
    }

    return true;
}

// Lee el archivo y construye el grafo
bool cargarArchivo(string nombreArchivo,
                   vector<Ruta> &rutas, Graph &grafo){

    ifstream archivo(nombreArchivo);

    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo" << endl;
        return false;
    }

    string renglon;

    int linea = 1;
    int leidos = 0;
    int validos = 0;
    int descartados = 0;

    // Ignoramos el encabezado
    getline(archivo, renglon);

    cout << "LECTURA DEL ARCHIVO" << endl;
    cout << endl;

    while(getline(archivo, renglon)){
        linea++;
        leidos++;

        vector<string> campos = separarCampos(renglon);

        Ruta ruta;
        string motivo;

        // Validamos antes de agregar ciudades
        if(!validarRuta(campos, ruta, motivo)){
            cout << "Linea " << linea;
            cout << ": " << motivo << endl;

            descartados++;
            continue;
        }

        string origenNormalizado = normalizar(ruta.origen);
        string destinoNormalizado = normalizar(ruta.destino);

        int comparaciones;

        int origen = grafo.buscarCiudad(
            origenNormalizado, comparaciones
        );

        int destino = grafo.buscarCiudad(
            destinoNormalizado, comparaciones
        );

        // Validamos si la conexion ya existe
        if(origen != -1 && destino != -1){
            if(grafo.existeArista(origen, destino)){
                cout << "Linea " << linea;
                cout << ": Conexion duplicada" << endl;

                descartados++;
                continue;
            }
        }

        // Agregamos las ciudades del renglon valido
        origen = grafo.agregarCiudad(
            ruta.origen, origenNormalizado
        );

        destino = grafo.agregarCiudad(
            ruta.destino, destinoNormalizado
        );

        // Creamos la arista dirigida
        Arista arista;

        arista.destino = destino;
        arista.tiempoTren = ruta.tiempoTren;
        arista.distanciaTren = ruta.distanciaTren;
        arista.tiempoCarro = ruta.tiempoCarro;
        arista.distanciaCarro = ruta.distanciaCarro;

        grafo.agregarArista(origen, arista);

        rutas.push_back(ruta);

        validos++;
    }

    archivo.close();

    cout << endl;
    cout << "RESUMEN DE CARGA" << endl;
    cout << "Renglones leidos: " << leidos << endl;
    cout << "Renglones validos: " << validos << endl;
    cout << "Renglones descartados: " << descartados << endl;

    cout << "Numero de ciudades: ";
    cout << grafo.cantidadCiudades() << endl;

    cout << "Numero de conexiones: ";
    cout << grafo.cantidadAristas() << endl;

    cout << endl;
    cout << "ESTADISTICAS DE LA TABLA HASH" << endl;

    grafo.estadisticasHash(cout);

    return true;
}

// Muestra las ciudades ordenadas
void mostrarCiudades(Graph &grafo){
    string prediccionMalaga;
    string prediccionOstersund;
    string prediccionNormalizacion;

    long long comparaciones;

    cout << endl;
    cout << "ORDENAMIENTO DE CIUDADES" << endl;

    cout << "En que posicion crees que quedara Malaga? ";
    getline(cin, prediccionMalaga);

    cout << "En que posicion crees que quedara Ostersund? ";
    getline(cin, prediccionOstersund);

    cout << "Que pasaria si comparamos los nombres sin normalizar? ";
    getline(cin, prediccionNormalizacion);

    vector<string> ciudades =
        grafo.ciudadesOrdenadas(comparaciones);

    ofstream archivo("output602-1.out");

    if(!archivo.is_open()){
        cout << "No se pudo crear el archivo" << endl;
        return;
    }

    cout << endl;
    cout << "Algoritmo: Merge Sort" << endl;
    cout << "Numero de ciudades: " << ciudades.size() << endl;
    cout << "Comparaciones: " << comparaciones << endl;
    cout << endl;

    int posicionMalaga = -1;
    int posicionOstersund = -1;

    for(int i = 0; i < ciudades.size(); i++){
        cout << i + 1 << ". " << ciudades[i] << endl;

        archivo << ciudades[i] << endl;

        if(normalizar(ciudades[i]) == "malaga"){
            posicionMalaga = i + 1;
        }

        if(normalizar(ciudades[i]) == "ostersund"){
            posicionOstersund = i + 1;
        }
    }

    archivo.close();

    cout << endl;
    cout << "PREDICCIONES Y RESULTADOS" << endl;

    cout << "Prediccion de Malaga: ";
    cout << prediccionMalaga << endl;

    if(posicionMalaga != -1){
        cout << "Posicion real de Malaga: ";
        cout << posicionMalaga << endl;
    }else{
        cout << "Malaga no existe en el grafo" << endl;
    }

    cout << "Prediccion de Ostersund: ";
    cout << prediccionOstersund << endl;

    if(posicionOstersund != -1){
        cout << "Posicion real de Ostersund: ";
        cout << posicionOstersund << endl;
    }else{
        cout << "Ostersund no existe en el grafo" << endl;
    }

    // Comparamos con un ordenamiento sin normalizacion
    vector<string> originales = grafo.obtenerCiudades();

    long long comparacionesOriginales;

    ordenar(originales,
        [](const string &a, const string &b){
            return a < b;
        },
        comparacionesOriginales
    );

    cout << endl;
    cout << "ORDENAMIENTO SIN NORMALIZACION" << endl;

    cout << "Prediccion: ";
    cout << prediccionNormalizacion << endl;

    for(int i = 0; i < originales.size(); i++){
        string nombre = normalizar(originales[i]);

        if(nombre == "malaga" || nombre == "ostersund"){
            cout << originales[i] << ": posicion ";
            cout << i + 1 << endl;
        }
    }

    cout << "Comparaciones sin normalizacion: ";
    cout << comparacionesOriginales << endl;

    cout << endl;
    cout << "Archivo output602-1.out generado" << endl;
}


// Muestra y guarda la lista de adyacencias
void mostrarAdyacencias(Graph &grafo){
    ofstream archivo("output602-2.out");

    if(!archivo.is_open()){
        cout << "No se pudo crear el archivo" << endl;
        return;
    }

    cout << endl;
    cout << "LISTA DE ADYACENCIAS" << endl;
    cout << endl;

    grafo.imprimirAdyacencias(cout);

    grafo.imprimirAdyacencias(archivo);

    archivo.close();

    cout << endl;
    cout << "ESTADISTICAS DE LA TABLA HASH" << endl;

    grafo.estadisticasHash(cout);

    cout << endl;
    cout << "Archivo output602-2.out generado" << endl;
}


// Programa principal
int main(){
    Graph grafo;
    vector<Ruta> rutas;

    if(!cargarArchivo("EuropeCities2026.csv", rutas, grafo)){
        return 1;
    }

    mostrarCiudades(grafo);

    mostrarAdyacencias(grafo);

    return 0;
}