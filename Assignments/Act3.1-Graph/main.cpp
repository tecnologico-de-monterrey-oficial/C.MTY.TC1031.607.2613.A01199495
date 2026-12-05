#include "Graph.h"
#include "GraphM.h"
#include <sstream>

bool leer(const std::string& mensaje, std::string& valor) {
    std::cout << mensaje;
    return static_cast<bool>(std::getline(std::cin, valor));
}
bool entero(const std::string& mensaje, int& valor) {
    std::string linea;
    while (leer(mensaje, linea)) {
        std::istringstream input(linea);
        if (input >> valor) {
            input >> std::ws;
            if (input.eof()) return true;
        }
        std::cout << "Ingresa un entero valido.\n";
    }
    return false;
}
template <typename G>
bool operar(G& graph, int opcion) {
    std::string a, b;
    int peso;
    if (opcion == 5) { graph.print(); return true; }
    if (!leer("Vertice (origen o inicial): ", a)) return false;
    if (opcion == 2 || opcion == 4) {
        if (!leer("Destino: ", b)) return false;
    }
    switch (opcion) {
        case 1: graph.addVertex(a); break;
        case 2:
            if (!entero("Peso no negativo: ", peso)) return false;
            graph.addEdge(a, b, peso); break;
        case 3: graph.removeVertex(a); break;
        case 4: graph.removeEdge(a, b); break;
        case 6: graph.BFS(a); break;
        case 7: graph.DFS(a); break;
        case 8: graph.Dijkstra(a); break;
    }
    return true;
}
int main() {
    Graph<std::string> lista;
    GraphM<std::string> matriz;
    while (true) {
        std::cout << "\n1. Agregar vertice\n2. Agregar/actualizar arco\n"
                     "3. Eliminar vertice\n4. Eliminar arco\n5. Imprimir\n"
                     "6. BFS\n7. DFS\n8. Dijkstra\n9. Salir\n";
        int opcion, tipo;
        if (!entero("Opcion: ", opcion) || opcion == 9) break;
        if (opcion < 1 || opcion > 8) { std::cout << "Opcion invalida.\n"; continue; }
        if (!entero("1. Lista (Graph), 2. Matriz (GraphM): ", tipo)) break;
        if (tipo != 1 && tipo != 2) { std::cout << "Representacion invalida.\n"; continue; }
        try {
            if (!(tipo == 1 ? operar(lista, opcion) : operar(matriz, opcion))) break;
        } catch (const std::invalid_argument& e) { std::cout << e.what() << '\n'; }
    }
    std::cout << "Programa terminado.\n";
}
