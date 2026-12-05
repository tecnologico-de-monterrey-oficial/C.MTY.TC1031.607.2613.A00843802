
//Isis Krystal Agramon Leal
//A00843802

#ifndef Utils_h
#define Utils_h

#include <string>
#include <cctype>
#include <climits>

using namespace std;

// Elimina espacios al inicio y al final
inline string limpiar(string texto){
    size_t inicio = texto.find_first_not_of(" \t\r\n");

    if(inicio == string::npos){
        return "";
    }

    size_t fin = texto.find_last_not_of(" \t\r\n");

    return texto.substr(inicio, fin - inicio + 1);
}

// Convierte el nombre a minusculas y elimina acentos
inline string normalizar(string texto){
    texto = limpiar(texto);

    string resultado = "";

    string acentos[] = {
        "á", "é", "í", "ó", "ú",
        "Á", "É", "Í", "Ó", "Ú",
        "ä", "ë", "ï", "ö", "ü",
        "Ä", "Ë", "Ï", "Ö", "Ü",
        "à", "è", "ì", "ò", "ù",
        "À", "È", "Ì", "Ò", "Ù",
        "â", "ê", "î", "ô", "û",
        "Â", "Ê", "Î", "Ô", "Û",
        "ñ", "Ñ", "ç", "Ç",
        "ã", "õ", "Ã", "Õ",
        "å", "Å"
    };

    string letras[] = {
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "a", "e", "i", "o", "u",
        "n", "n", "c", "c",
        "a", "o", "a", "o",
        "a", "a"
    };

    for(size_t i = 0; i < texto.size();){
        bool encontrado = false;

        for(int j = 0; j < 50; j++){
            if(texto.compare(i, acentos[j].size(), acentos[j]) == 0){
                resultado += letras[j];
                i += acentos[j].size();
                encontrado = true;
                break;
            }
        }

        if(!encontrado){
            resultado += static_cast<char>(
                tolower(static_cast<unsigned char>(texto[i]))
            );

            i++;
        }
    }

    return resultado;
}

// Valida y convierte un numero entero
inline bool convertirEntero(string texto, int &numero){
    if(texto.empty()){
        return false;
    }

    numero = 0;

    for(char c : texto){
        if(c < '0' || c > '9'){
            return false;
        }

        int digito = c - '0';

        if(numero > (INT_MAX - digito) / 10){
            return false;
        }

        numero = numero * 10 + digito;
    }

    return true;
}

// Convierte un tiempo h:mm a minutos
inline bool convertirTiempo(string texto, int &total){
    size_t posicion = texto.find(':');

    if(posicion == string::npos){
        return false;
    }

    string horasTexto = texto.substr(0, posicion);
    string minutosTexto = texto.substr(posicion + 1);

    if(minutosTexto.size() != 2){
        return false;
    }

    int horas;
    int minutos;

    if(!convertirEntero(horasTexto, horas)){
        return false;
    }

    if(!convertirEntero(minutosTexto, minutos)){
        return false;
    }

    if(minutos > 59){
        return false;
    }

    if(horas > (INT_MAX - minutos) / 60){
        return false;
    }

    total = horas * 60 + minutos;

    return true;
}

// Valida los datos de un medio de transporte
inline bool validarMedio(string tiempo, string distancia,
                         int &minutos, int &kilometros){

    // El medio de transporte no existe
    if(tiempo.empty() && distancia.empty()){
        minutos = -1;
        kilometros = -1;

        return true;
    }

    if(!convertirTiempo(tiempo, minutos)){
        return false;
    }

    if(!convertirEntero(distancia, kilometros)){
        return false;
    }

    if(kilometros <= 0){
        return false;
    }

    return true;
}

#endif
