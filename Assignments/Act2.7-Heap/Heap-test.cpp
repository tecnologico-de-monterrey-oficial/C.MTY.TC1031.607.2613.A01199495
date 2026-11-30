

#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include "Heap.h"

bool leerEntero(const std::string& mensaje, int& valor,
                int minimo = std::numeric_limits<int>::min(),
                int maximo = std::numeric_limits<int>::max()) {
    std::string linea;
    while (true) {
        std::cout << mensaje;
        if (!std::getline(std::cin, linea)) return false;
        std::istringstream entrada(linea);
        if (entrada >> valor) {
            entrada >> std::ws;
            if (entrada.eof() && valor >= minimo && valor <= maximo) return true;
        }
        std::cout << "Entrada invalida. Ingresa un entero dentro del rango.\n";
    }
}

template <typename H>
bool operarHeap(H& heap, int opcion) {
    try {
        if (opcion == 1) {
            int valor;
            if (!leerEntero("Valor: ", valor)) return false;
            heap.push(valor);
            std::cout << "Valor insertado.\n";
        } else if (opcion == 2) {
            int valor = heap.pop();
            std::cout << "Tope eliminado: " << valor << '\n';
        } else if (opcion == 3) {
            int valor = heap.top();
            std::cout << "Tope: " << valor << '\n';
        } else if (opcion == 4) {
            std::cout << (heap.empty() ? "Esta vacio.\n" : "Tiene elementos.\n");
        } else if (opcion == 5) {
            std::cout << "Tamano: " << heap.size() << '\n';
        }
    } catch (const std::out_of_range& error) {
        std::cout << error.what() << '\n';
    }
    return true;
}

void mostrarLista(const std::vector<int>& lista) {
    if (lista.empty()) std::cout << "(vacia)";
    for (int valor : lista) std::cout << valor << ' ';
    std::cout << '\n';
}

bool ordenarLista() {
    int cantidad;
    if (!leerEntero("Cantidad de valores (0 o mas): ", cantidad, 0)) return false;
    std::vector<int> lista;
    for (int i = 0; i < cantidad; ++i) {
        int valor;
        if (!leerEntero("Valor " + std::to_string(i + 1) + ": ", valor)) return false;
        lista.push_back(valor);
    }
    std::cout << "Ascendente: ";
    mostrarLista(heapSort(lista, true));
    std::cout << "Descendente: ";
    mostrarLista(heapSort(lista, false));
    return true;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    while (true) {
        std::cout << "\n===== ACT 2.7 - HEAPS =====\n"
                  << "1. Insertar valor\n"
                  << "2. Eliminar el tope\n"
                  << "3. Consultar el tope\n"
                  << "4. Verificar si esta vacio\n"
                  << "5. Obtener el tamano\n"
                  << "6. Heap Sort ascendente y descendente\n"
                  << "7. Salir\n";
        int opcion;
        if (!leerEntero("Opcion: ", opcion, 1, 7)) break;
        if (opcion == 7) break;
        if (opcion == 6) {
            if (!ordenarLista()) break;
        } else {
            int tipo;
            if (!leerEntero("1. MaxHeap\n2. MinHeap\nHeap: ", tipo, 1, 2)) break;
            bool continuar = tipo == 1 ? operarHeap(maxHeap, opcion)
                                      : operarHeap(minHeap, opcion);
            if (!continuar) break;
        }
    }
    std::cout << "Programa terminado.\n";
    return 0;
}
