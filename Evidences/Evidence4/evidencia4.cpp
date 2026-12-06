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

    grafo.ordenarVecinos();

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

    if(!getline(cin, prediccionMalaga)){
        return;
    }

    cout << "En que posicion crees que quedara Ostersund? ";

    if(!getline(cin, prediccionOstersund)){
        return;
    }

    cout << "Que pasaria si comparamos los nombres sin normalizar? ";

    if(!getline(cin, prediccionNormalizacion)){
        return;
    }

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

// Solicita una ciudad existente
int pedirCiudad(Graph &grafo, string mensaje){
    string ciudad;

    int indice = -1;
    int comparaciones;

    while(indice == -1){
        cout << mensaje;

        if(!getline(cin, ciudad)){
            return -1;
        }

        indice = grafo.buscarCiudad(
            normalizar(limpiar(ciudad)),
            comparaciones
        );

        if(indice == -1){
            cout << "La ciudad " << ciudad;
            cout << " no existe. Intenta nuevamente." << endl;
        }
    }

    return indice;
}

// Realiza los recorridos BFS y DFS
void mostrarRecorridos(Graph &grafo){
    if(grafo.cantidadCiudades() == 0){
        cout << "No hay ciudades en el grafo" << endl;
        return;
    }

    cout << endl;
    cout << "RECORRIDOS DEL GRAFO" << endl;

    int inicio = pedirCiudad(grafo, "Ciudad de inicio: ");

    if(inicio == -1){
        return;
    }

    vector<int> niveles;

    vector<int> recorridoBFS = grafo.BFS(inicio, niveles);

    vector<int> recorridoDFS = grafo.DFS(inicio);

    ofstream archivoBFS("output602-3.out");
    ofstream archivoDFS("output602-4.out");

    if(!archivoBFS.is_open() || !archivoDFS.is_open()){
        cout << "No se pudieron crear los archivos" << endl;
        return;
    }

    // Mostramos el recorrido BFS
    cout << endl;
    cout << "RECORRIDO BFS" << endl;
    cout << endl;

    for(int indice : recorridoBFS){
        string nombre = grafo.obtenerNombre(indice);

        cout << "Nivel " << niveles[indice];
        cout << ": " << nombre << endl;

        archivoBFS << nombre << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoBFS, cout);

    grafo.imprimirNoAlcanzables(recorridoBFS, archivoBFS);

    // Mostramos el recorrido DFS
    cout << endl;
    cout << "RECORRIDO DFS" << endl;
    cout << endl;

    for(int i = 0; i < recorridoDFS.size(); i++){
        string nombre = grafo.obtenerNombre(recorridoDFS[i]);

        cout << i + 1 << ". " << nombre << endl;

        archivoDFS << nombre << endl;
    }

    grafo.imprimirNoAlcanzables(recorridoDFS, cout);

    grafo.imprimirNoAlcanzables(recorridoDFS, archivoDFS);

    archivoBFS.close();
    archivoDFS.close();

    cout << endl;
    cout << "Archivo output602-3.out generado" << endl;
    cout << "Archivo output602-4.out generado" << endl;
}

// Compara la ruta mas corta y la mas rapida
void compararRutas(
    const ResultadoDijkstra &corta,
    const ResultadoDijkstra &rapida,
    string medio){

    if(!corta.encontrado || !rapida.encontrado){
        cout << "No hay rutas disponibles en ";
        cout << medio << " para comparar." << endl;
        return;
    }

    if(corta.camino == rapida.camino){
        cout << "En " << medio;
        cout << ", la ruta mas corta y la mas rapida";
        cout << " son iguales." << endl;
    }else{
        cout << "En " << medio;
        cout << ", la ruta mas corta y la mas rapida";
        cout << " son diferentes." << endl;

        cout << "Diferencia de distancia: ";
        cout << rapida.distancia - corta.distancia;
        cout << " km" << endl;

        cout << "Diferencia de tiempo: ";
        cout << corta.tiempo - rapida.tiempo;
        cout << " minutos" << endl;
    }
}

// Calcula las cuatro rutas entre dos ciudades
void mostrarRutas(Graph &grafo){
    if(grafo.cantidadCiudades() < 2){
        cout << "No hay suficientes ciudades" << endl;
        return;
    }

    cout << endl;
    cout << "RUTAS ENTRE DOS CIUDADES" << endl;

    int origen = pedirCiudad(
        grafo, "Ciudad de origen: "
    );

    if(origen == -1){
        return;
    }

    int destino = -1;

    while(destino == -1 || destino == origen){
        destino = pedirCiudad(
            grafo, "Ciudad de destino: "
        );

        if(destino == -1){
            return;
        }

        if(destino == origen){
            cout << "El origen y el destino son iguales.";
            cout << " Selecciona otra ciudad." << endl;
        }
    }

    string prediccionRuta;
    string prediccionMedio;

    cout << endl;
    cout << "PREDICCIONES" << endl;

    cout << "Crees que la ruta mas corta y la mas rapida ";
    cout << "seran iguales? ";

    if(!getline(cin, prediccionRuta)){
        return;
    }

    cout << "Que medio crees que sera mas rapido, ";
    cout << "tren o carro? ";

    if(!getline(cin, prediccionMedio)){
        return;
    }

    // Dijkstra por distancia en tren
    ResultadoDijkstra trenCorta =
        grafo.dijkstra(origen, destino, true, false);

    // Dijkstra por tiempo en tren
    ResultadoDijkstra trenRapida =
        grafo.dijkstra(origen, destino, true, true);

    // Dijkstra por distancia en carro
    ResultadoDijkstra carroCorta =
        grafo.dijkstra(origen, destino, false, false);

    // Dijkstra por tiempo en carro
    ResultadoDijkstra carroRapida =
        grafo.dijkstra(origen, destino, false, true);

    cout << endl;
    cout << "RESULTADOS DE DIJKSTRA" << endl;

    grafo.imprimirResultado(
        trenCorta, origen, destino, true, false, cout
    );

    grafo.imprimirResultado(
        trenRapida, origen, destino, true, true, cout
    );

    grafo.imprimirResultado(
        carroCorta, origen, destino, false, false, cout
    );

    grafo.imprimirResultado(
        carroRapida, origen, destino, false, true, cout
    );

    cout << endl;
    cout << "COMPARACION DE RESULTADOS" << endl;

    cout << "Prediccion de las rutas: ";
    cout << prediccionRuta << endl;

    compararRutas(trenCorta, trenRapida, "tren");

    compararRutas(carroCorta, carroRapida, "carro");

    cout << endl;
    cout << "Prediccion del medio mas rapido: ";
    cout << prediccionMedio << endl;

    if(trenRapida.encontrado && carroRapida.encontrado){
        if(trenRapida.tiempo < carroRapida.tiempo){
            cout << "El tren es mas rapido." << endl;

            cout << "Diferencia: ";
            cout << grafo.formatoTiempo(
                carroRapida.tiempo - trenRapida.tiempo
            ) << endl;

        }else if(carroRapida.tiempo < trenRapida.tiempo){
            cout << "El carro es mas rapido." << endl;

            cout << "Diferencia: ";
            cout << grafo.formatoTiempo(
                trenRapida.tiempo - carroRapida.tiempo
            ) << endl;

        }else{
            cout << "Ambos medios tardan lo mismo." << endl;
        }
    }else if(trenRapida.encontrado){
        cout << "Solo existe una ruta en tren." << endl;

    }else if(carroRapida.encontrado){
        cout << "Solo existe una ruta en carro." << endl;

    }else{
        cout << "No existe una ruta por ningun medio." << endl;
    }
}

// Muestra las opciones disponibles
void mostrarMenu(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "       SISTEMA DE RUTAS DE EUROPA" << endl;
    cout << "========================================" << endl;

    cout << "1. Ciudades en orden alfabetico" << endl;
    cout << "2. Lista de adyacencias" << endl;
    cout << "3. Recorridos BFS y DFS" << endl;
    cout << "4. Rutas entre dos ciudades" << endl;
    cout << "5. Salir" << endl;

    cout << "========================================" << endl;
    cout << "Selecciona una opcion: ";
}

// Permite ejecutar las opciones del programa
void ejecutarMenu(Graph &grafo){
    string opcion;

    while(true){
        mostrarMenu();

        if(!getline(cin, opcion)){
            return;
        }

        opcion = limpiar(opcion);

        if(opcion == "1"){
            mostrarCiudades(grafo);

        }else if(opcion == "2"){
            mostrarAdyacencias(grafo);

        }else if(opcion == "3"){
            mostrarRecorridos(grafo);

        }else if(opcion == "4"){
            mostrarRutas(grafo);

        }else if(opcion == "5"){
            cout << endl;
            cout << "Fin del programa" << endl;

            return;

        }else{
            cout << endl;
            cout << "Opcion invalida. Intenta nuevamente.";
            cout << endl;
        }
    }
}

// Evita tener dos funciones main al realizar las pruebas
#ifndef PRUEBAS

// Programa principal
int main(){
    Graph grafo;
    vector<Ruta> rutas;

    if(!cargarArchivo("EuropeCities2026.csv", rutas, grafo)){
        return 1;
    }

    ejecutarMenu(grafo);

    return 0;
}

#endif