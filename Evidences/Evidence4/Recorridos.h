//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_RECORRIDOS_H
#define C_MTY_TC1031_607_2613_A01199495_RECORRIDOS_H
#include "OrdenCiudades.h"
#include <cstddef>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace evidencia4 {

struct ResultadoRecorrido {
    std::vector<std::size_t> orden;
    std::vector<bool> visitados;
    std::vector<std::size_t> niveles;
};

// Adapta BFS/DFS de Act3.1 y prepara los vecinos alfabeticos una sola vez.
class RecorridosGrafo {
private:
    std::vector<std::vector<Arista>> adyacencias;

    void validarInicio(std::size_t inicio) const {
        if (inicio >= adyacencias.size()) {
            throw std::invalid_argument(
                "La ciudad de inicio no existe"
            );
        }
    }

public:
    explicit RecorridosGrafo(const GrafoCiudades& grafo) {
        for (std::size_t i = 0; i < grafo.cantidadCiudades(); ++i) {
            adyacencias.push_back(ordenarVecinos(grafo, i));
        }
    }

    ResultadoRecorrido bfs(std::size_t inicio) const {
        validarInicio(inicio);

        ResultadoRecorrido resultado;
        resultado.visitados.assign(adyacencias.size(), false);
        resultado.niveles.assign(adyacencias.size(), 0);

        std::queue<std::size_t> pendientes;

        resultado.visitados[inicio] = true;
        pendientes.push(inicio);

        while (!pendientes.empty()) {
            const auto u = pendientes.front();
            pendientes.pop();

            resultado.orden.push_back(u);

            for (const auto& arista : adyacencias[u]) {
                if (!arista.tren.existe && !arista.carro.existe) {
                    continue;
                }

                const auto v = arista.destino;

                if (!resultado.visitados[v]) {
                    resultado.visitados[v] = true;
                    resultado.niveles[v] = resultado.niveles[u] + 1;
                    pendientes.push(v);
                }
            }
        }

        return resultado;
    }

    // pregunta a chat: "Reutiliza mis estructuras". Editada: pila con vecinos inversos y marcado al extraer para conservar el preorden.
    ResultadoRecorrido dfs(std::size_t inicio) const {
        validarInicio(inicio);

        ResultadoRecorrido resultado;
        resultado.visitados.assign(adyacencias.size(), false);

        std::vector<std::size_t> pendientes{inicio};

        while (!pendientes.empty()) {
            const auto u = pendientes.back();
            pendientes.pop_back();

            if (resultado.visitados[u]) continue;

            resultado.visitados[u] = true;
            resultado.orden.push_back(u);

            const auto& vecinos = adyacencias[u];

            for (auto it = vecinos.rbegin(); it != vecinos.rend(); ++it) {
                if (!it->tren.existe && !it->carro.existe) {
                    continue;
                }

                if (!resultado.visitados[it->destino]) {
                    pendientes.push_back(it->destino);
                }
            }
        }

        return resultado;
    }
};

inline std::string textoNoAlcanzables(
    const GrafoCiudades& grafo,
    const ResultadoRecorrido& recorrido
) {
    const auto orden = ordenarCiudades(grafo);
    std::ostringstream salida;

    salida << "No alcanzables: ";

    bool primero = true;

    for (auto indice : orden.indices) {
        if (recorrido.visitados.at(indice)) continue;

        if (!primero) salida << ", ";

        salida << grafo.ciudad(indice).original;
        primero = false;
    }

    if (primero) salida << '-';

    return salida.str();
}

inline std::string textoRecorrido(
    const GrafoCiudades& grafo,
    const ResultadoRecorrido& recorrido
) {
    std::ostringstream salida;

    for (auto indice : recorrido.orden) {
        salida << grafo.ciudad(indice).original << '\n';
    }

    salida << textoNoAlcanzables(grafo, recorrido) << '\n';

    return salida.str();
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_RECORRIDOS_H
