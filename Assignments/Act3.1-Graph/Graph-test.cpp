//Isis Krystal Agramón Leal
//A00843802
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "Graph.h"
#include "GraphM.h"
using namespace std;

int leerEntero() {
    int n;
    while (!(cin >> n)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingresa un entero: ";
    }
    return n;
}

template <typename G>
void menuGraph(G &graph) {
    int opcion;
    string source, target;
    do {
        cout << "\n1. Agregar vertice\n2. Agregar arco\n3. Eliminar vertice\n4. Eliminar arco\n5. Imprimir\n6. BFS\n7. DFS\n8. Dijkstra\n9. Regresar\nOpcion: ";
        opcion = leerEntero();
        try {
            if (opcion >= 1 && opcion <= 8 && opcion != 5) {
                cout << "Vertice: ";
                if (!(cin >> source)) return;
            }
            switch (opcion) {
                case 1: graph.addVertex(source); break;
                case 2:
                    cout << "Destino: "; if (!(cin >> target)) return;
                    cout << "Peso: ";
                    graph.addEdge(Edge<string>(source, target, leerEntero())); break;
                case 3: graph.removeVertex(source); break;
                case 4:
                    cout << "Destino: "; if (!(cin >> target)) return;
                    graph.removeEdge(Edge<string>(source, target, 0)); break;
                case 5: graph.print(); break;
                case 6: graph.BFS(source); break;
                case 7: graph.DFS(source); break;
                case 8: graph.dijkstra(source); break;
                case 9: break;
                default: cout << "Opcion invalida" << endl;
            }
        } catch (const exception &e) { cout << e.what() << endl; }
    } while (opcion != 9);
}

int main() {
    vector<string> vertices{"A", "B", "C", "D"};
    vector<Edge<string>> edges{{"A", "B", 4}, {"A", "C", 1}, {"C", "B", 2}, {"B", "D", 1}};
    Graph<string> graph(vertices, edges);
    GraphM<string> graphM(vertices, edges);
    int opcion;
    do {
        cout << "\n1. Lista de adyacencias\n2. Matriz de adyacencias\n3. Salir\nOpcion: ";
        opcion = leerEntero();
        switch (opcion) {
            case 1: menuGraph(graph); break;
            case 2: menuGraph(graphM); break;
            case 3: break;
            default: cout << "Opcion invalida" << endl;
        }
    } while (opcion != 3);
    return 0;
}