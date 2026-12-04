//Isis Krystal Agramón Leal
//A00843802
#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <utility>
#include "Edge.h"
using namespace std;

// Grafo dirigido y ponderado
template <typename T>
class GraphM {
private:
    vector<T> vertices;
    vector<vector<int>> matrix;
    int findVertex(T vertex) const {
        auto it = find(vertices.begin(), vertices.end(), vertex);
        return it == vertices.end() ? -1 : int(it - vertices.begin());
    }
    int requireVertex(T vertex) const {
        int i = findVertex(vertex);
        if (i == -1) throw invalid_argument("El vertice no existe");
        return i;
    }
    // Obtenemos los vecinos y sus pesos
    vector<pair<int,int>> neighbors(int i) const {
        vector<pair<int,int>> result;
        for (int j = 0; j < (int)vertices.size(); j++) if (matrix[i][j] >= 0) result.push_back({j, matrix[i][j]});
        return result;
    }
    void dfsAux(int i, vector<bool> &status) const {
        status[i] = true;
        cout << vertices[i] << " ";
        for (auto e : neighbors(i)) if (!status[e.first]) dfsAux(e.first, status);
    }
public:
    GraphM() {}
    GraphM(vector<T> list, vector<Edge<T>> edges) {
        for (auto v : list) addVertex(v);
        for (auto e : edges) addEdge(e);
    }
    void addVertex(T vertex) {
        if (findVertex(vertex) != -1) throw invalid_argument("El vertice ya existe");
        vertices.push_back(vertex);
        for (auto &row : matrix) row.push_back(-1);
        matrix.push_back(vector<int>(vertices.size(), -1));
    }
    void addEdge(Edge<T> edge) {
        int s = requireVertex(edge.source);
        int t = requireVertex(edge.target);
        if (edge.weight < 0) throw invalid_argument("El peso no puede ser negativo");
        matrix[s][t] = edge.weight;
    }
    void removeVertex(T vertex) {
        int i = requireVertex(vertex);
        matrix.erase(matrix.begin() + i);
        for (auto &row : matrix) row.erase(row.begin() + i);
        vertices.erase(vertices.begin() + i);
    }
    void removeEdge(Edge<T> edge) {
        int s = requireVertex(edge.source);
        int t = requireVertex(edge.target);
        matrix[s][t] = -1;
    }
    void print() const {
        cout << "  ";
        for (const auto &v : vertices) cout << v << " ";
        cout << endl;
        for (int i = 0; i < (int)vertices.size(); i++) {
            cout << vertices[i] << " ";
            for (int w : matrix[i]) { if (w < 0) cout << "- "; else cout << w << " "; }
            cout << endl;
        }
    }
    void BFS(T vertex) const {
        vector<bool> status(vertices.size(), false);
        queue<int> q;
        int i = requireVertex(vertex);
        q.push(i);
        status[i] = true;
        while (!q.empty()) {
            i = q.front();
            q.pop();
            cout << vertices[i] << " ";
            for (auto e : neighbors(i)) {
                if (!status[e.first]) {
                    status[e.first] = true;
                    q.push(e.first);
                }
            }
        }
        cout << endl;
    }
    void DFS(T vertex) const {
        vector<bool> status(vertices.size(), false);
        dfsAux(requireVertex(vertex), status);
        cout << endl;
    }
    void dijkstra(T vertex) const {
        int start = requireVertex(vertex);
        int n = vertices.size();
        const long long inf = numeric_limits<long long>::max();
        vector<long long> dist(n, inf);
        vector<int> parent(n, -1);
        vector<bool> status(n, false);
        dist[start] = 0;
        for (int k = 0; k < n; k++) {
            int i = -1;
            for (int j = 0; j < n; j++) {
                if (!status[j] && (i == -1 || dist[j] < dist[i])) i = j;
            }
            if (i == -1 || dist[i] == inf) break;
            status[i] = true;
            for (auto e : neighbors(i)) {
                if (dist[i] + e.second < dist[e.first]) {
                    dist[e.first] = dist[i] + e.second;
                    parent[e.first] = i;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            cout << vertices[i] << ": ";
            if (dist[i] == inf) { cout << "Sin camino" << endl; continue; }
            vector<int> path;
            for (int j = i; j != -1; j = parent[j]) path.push_back(j);
            for (int j = int(path.size()) - 1; j >= 0; j--) {
                cout << vertices[path[j]];
                if (j > 0) cout << " -> ";
            }
            cout << " | Distancia: " << dist[i] << endl;
        }
    }
};
