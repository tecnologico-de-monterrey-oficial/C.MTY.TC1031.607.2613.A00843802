//Isis Krystal Agramon Leal
//A00843802

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "Graph4.h"
#include "Ruta.h"
#include "Utils.h"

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

int main(){
    Graph grafo;
    vector<Ruta> rutas;

    if(!cargarArchivo("EuropeCities2026.csv", rutas, grafo)){
        return 1;
    }

    return 0;
}
