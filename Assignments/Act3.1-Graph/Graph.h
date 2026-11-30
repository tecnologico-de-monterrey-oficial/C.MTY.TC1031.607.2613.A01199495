//
// Created by Diego Villanueva Fernandez on 13/11/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_GRAPH_H
#define C_MTY_TC1031_607_2613_A01199495_GRAPH_H
#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <stdexcept>
#include <vector>
#include "Edge.h"
using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
    int findVertex(string vertex);
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
    void BFS(string vertex);
};

inline void Graph::BFS(string vertex) {
    int startIndex = findVertex(vertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    queue<int> pending;
    visited[startIndex] = true;
    pending.push(startIndex);

    // La cola permite recorrer los vertices por niveles.
    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        cout << vertices[current];

        for (const Edge &edge : adjList[current]) {
            int targetIndex = findVertex(edge.target);
            if (!visited[targetIndex]) {
                // Se marca al encolar para no agregarlo varias veces.
                visited[targetIndex] = true;
                pending.push(targetIndex);
            }
        }
        if (!pending.empty()) {
            cout << " ";
        }
    }
    cout << endl;
}

int Graph::findVertex(string vertex) {
    // Busca el vértice y devuelve su posición dentro del vector.
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

void Graph::addVertex(string vertex) {
    // Evita agregar el mismo vertice dos veces.
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    adjList.push_back(vector<Edge>());
}

void Graph::addEdge(Edge edge) {
    // Valida que la fuente y el destino existan.
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    adjList[sourceIndex].push_back(edge);
}

void Graph::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

#endif //C_MTY_TC1031_607_2613_A01199495_GRAPH_H
