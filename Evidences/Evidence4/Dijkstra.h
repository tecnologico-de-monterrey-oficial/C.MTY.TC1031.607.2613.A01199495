//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_DIJKSTRA_H
#define C_MTY_TC1031_607_2613_A01199495_DIJKSTRA_H

#include "OrdenCiudades.h"
#include <cstddef>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace evidencia4 {

enum class Medio {
    Tren,
    Carro
};

enum class Metrica {
    Km,
    Minutos
};

struct ContadoresDijkstra {
    std::size_t push = 0;
    std::size_t pop = 0;
    std::size_t descartados = 0;
    std::size_t relajaciones = 0;
};

struct ResultadoRuta {
    bool existe = false;
    std::vector<std::size_t> camino;
    long long km = 0;
    long long minutos = 0;
    ContadoresDijkstra contadores;
};

inline const DatosMedio& datosMedio(
    const Arista& arista,
    Medio medio
) {
    return medio == Medio::Tren ? arista.tren : arista.carro;
}

inline const char* nombreMedio(Medio medio) {
    return medio == Medio::Tren ? "tren" : "carro";
}

inline long long sumarTotal(long long a, long long b) {
    if (b > std::numeric_limits<long long>::max() - a) {
        throw std::overflow_error(
            "La ruta existe, pero su total excede el rango de long long"
        );
    }

    return a + b;
}

class RutasGrafo {
private:
    std::vector<std::vector<Arista>> adyacencias;
    std::vector<std::size_t> orden;
    std::vector<std::size_t> rango;

    bool alcanzable(
        std::size_t origen,
        std::size_t destino,
        Medio medio
    ) const {
        std::vector<bool> visitados(adyacencias.size(), false);
        std::vector<std::size_t> pendientes{origen};

        visitados[origen] = true;

        while (!pendientes.empty()) {
            const auto u = pendientes.back();
            pendientes.pop_back();

            if (u == destino) return true;

            for (const auto& arista : adyacencias[u]) {
                if (
                    datosMedio(arista, medio).existe &&
                    !visitados[arista.destino]
                ) {
                    visitados[arista.destino] = true;
                    pendientes.push_back(arista.destino);
                }
            }
        }

        return false;
    }

public:
    explicit RutasGrafo(const GrafoCiudades& grafo) {
        orden = ordenarCiudades(grafo).indices;
        rango.resize(orden.size());

        for (std::size_t i = 0; i < orden.size(); ++i) {
            rango[orden[i]] = i;
        }

        for (std::size_t i = 0; i < orden.size(); ++i) {
            adyacencias.push_back(ordenarVecinos(grafo, i));
        }
    }

    // IA (resumen): "Reutiliza mi heap". Editada: MinHeap con eliminacion perezosa para descartar costos que ya mejoraron.
    ResultadoRuta dijkstra(
        std::size_t origen,
        std::size_t destino,
        Medio medio,
        Metrica metrica
    ) const {
        const auto n = adyacencias.size();

        if (origen >= n || destino >= n) {
            throw std::invalid_argument(
                "Ciudad inexistente en Dijkstra"
            );
        }

        ResultadoRuta resultado;

        std::vector<long long> costos(n, 0);

        // Tener un costo conocido no impide encontrar uno menor.
        std::vector<bool> alcanzados(n, false);

        std::vector<std::size_t> anterior(n, n);
        std::vector<DatosMedio> tramoAnterior(n);

        MinHeap<std::pair<long long, std::size_t>> pendientes;

        alcanzados[origen] = true;
        pendientes.push({0, rango[origen]});
        ++resultado.contadores.push;

        bool excedioRango = false;

        while (!pendientes.empty()) {
            const auto actual = pendientes.pop();
            ++resultado.contadores.pop;

            const auto costo = actual.first;
            const auto u = orden[actual.second];

            if (costo != costos[u]) {
                ++resultado.contadores.descartados;
                continue;
            }

            for (const auto& arista : adyacencias[u]) {
                const auto& datos = datosMedio(arista, medio);

                if (!datos.existe) continue;

                const auto peso = metrica == Metrica::Km
                    ? datos.km
                    : datos.minutos;

                if (
                    peso >
                    std::numeric_limits<long long>::max() - costo
                ) {
                    excedioRango = true;
                    continue;
                }

                const auto candidato = costo + peso;
                const auto v = arista.destino;

                if (!alcanzados[v] || candidato < costos[v]) {
                    alcanzados[v] = true;
                    costos[v] = candidato;
                    anterior[v] = u;
                    tramoAnterior[v] = datos;

                    pendientes.push({candidato, rango[v]});

                    ++resultado.contadores.push;
                    ++resultado.contadores.relajaciones;
                }
            }
        }

        if (!alcanzados[destino]) {
            if (
                excedioRango &&
                alcanzable(origen, destino, medio)
            ) {
                throw std::overflow_error(
                    "La ruta existe, pero su costo excede el rango de long long"
                );
            }

            return resultado;
        }

        resultado.existe = true;
        std::vector<std::size_t> inverso;

        for (auto u = destino; u != origen; u = anterior[u]) {
            inverso.push_back(u);

            resultado.km = sumarTotal(
                resultado.km,
                tramoAnterior[u].km
            );

            resultado.minutos = sumarTotal(
                resultado.minutos,
                tramoAnterior[u].minutos
            );
        }

        inverso.push_back(origen);

        resultado.camino.assign(
            inverso.rbegin(),
            inverso.rend()
        );

        return resultado;
    }
};

inline std::string textoCamino(
    const GrafoCiudades& grafo,
    const ResultadoRuta& ruta
) {
    std::ostringstream salida;

    for (std::size_t i = 0; i < ruta.camino.size(); ++i) {
        if (i > 0) salida << " -> ";

        salida << grafo.ciudad(ruta.camino[i]).original;
    }

    return salida.str();
}

inline std::string textoResultadoRuta(
    const GrafoCiudades& grafo,
    const ResultadoRuta& ruta,
    std::size_t origen,
    std::size_t destino,
    Medio medio,
    Metrica metrica
) {
    std::ostringstream salida;

    salida
        << '\n'
        << (medio == Medio::Tren ? "Tren" : "Carro")
        << " - "
        << (metrica == Metrica::Km
            ? "mas corta (km)"
            : "mas rapida (tiempo)")
        << '\n';

    if (!ruta.existe) {
        salida
            << "No hay ruta en " << nombreMedio(medio)
            << " de " << grafo.ciudad(origen).original
            << " a " << grafo.ciudad(destino).original
            << '\n';
    } else {
        salida
            << "Ruta: " << textoCamino(grafo, ruta)
            << '\n'
            << "Distancia: " << ruta.km << " km"
            << " | Tiempo: " << formatoTiempo(ruta.minutos)
            << " | Tramos: " << ruta.camino.size() - 1
            << '\n';
    }

    salida
        << "Push: " << ruta.contadores.push
        << " | Pop: " << ruta.contadores.pop
        << " | Pop descartados: " << ruta.contadores.descartados
        << " | Relajaciones exitosas: " << ruta.contadores.relajaciones
        << '\n';

    return salida.str();
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_DIJKSTRA_H
