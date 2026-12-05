//Isis Krystal Agramon Leal
//A00843802

#ifndef Ruta_h
#define Ruta_h

#include <string>

using namespace std;

// Informacion de una conexion entre ciudades
struct Ruta{
    string origen;
    string destino;

    int tiempoTren;
    int distanciaTren;

    int tiempoCarro;
    int distanciaCarro;
};

// Informacion de una arista del grafo
struct Arista{
    int destino;

    int tiempoTren;
    int distanciaTren;

    int tiempoCarro;
    int distanciaCarro;
};

#endif