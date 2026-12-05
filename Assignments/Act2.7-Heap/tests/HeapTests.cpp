#include "../Heap.h"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>

template <typename H>
void verificar(const std::vector<int>& datos, bool ascendente) {
    H heap;
    assert(heap.empty() && heap.size() == 0);
    for (int valor : datos) heap.push(valor);
    auto esperado = datos;
    std::sort(esperado.begin(), esperado.end());
    if (!ascendente) std::reverse(esperado.begin(), esperado.end());
    H construido(datos);
    for (std::size_t i = 0; i < esperado.size(); ++i) {
        assert(heap.size() == esperado.size() - i);
        assert(heap.top() == esperado[i]);
        assert(heap.top() == esperado[i]); // Consultar no elimina.
        assert(heap.pop() == esperado[i]);
        assert(construido.pop() == esperado[i]);
    }
    assert(heap.empty());
    bool errorTop = false, errorPop = false;
    try { heap.top(); } catch (const std::out_of_range&) { errorTop = true; }
    try { heap.pop(); } catch (const std::out_of_range&) { errorPop = true; }
    assert(errorTop && errorPop);
    heap.push(42);
    assert(heap.pop() == 42 && heap.empty());
    assert(heapSort(datos, ascendente) == esperado);
}

int main() {
    std::vector<std::vector<int>> casos = {
        {}, {1}, {2, 1}, {3, 1, 2}, {5, 5, 5}, {-4, 0, 7, -4, 2},
        {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1},
        {std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), 0}
    };
    std::mt19937 generador(27);
    std::uniform_int_distribution<int> distribucion(-1000, 1000);
    for (int n = 0; n < 100; ++n) {
        std::vector<int> datos(n);
        for (int& valor : datos) valor = distribucion(generador);
        casos.push_back(datos);
    }
    for (const auto& datos : casos) {
        verificar<Heap<int>>(datos, false);
        verificar<MinHeap<int>>(datos, true);
    }
    std::cout << "Pruebas de Heap, MinHeap y Heap Sort superadas.\n";
}
