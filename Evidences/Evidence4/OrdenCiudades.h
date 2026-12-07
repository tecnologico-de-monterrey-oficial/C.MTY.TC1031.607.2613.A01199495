//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_ORDENCIUDADES_H
#define C_MTY_TC1031_607_2613_A01199495_ORDENCIUDADES_H

#include "GrafoCiudades.h"
#include "../../Assignments/Act2.7-Heap/Heap.h"
#include <cstddef>
#include <string>
#include <vector>

namespace evidencia4 {

// Pregunta a Chat: "Usa mi heap". Editada: comparar claves normalizadas y desempatar con el nombre original.
inline bool ciudadMenor(const Ciudad& a, const Ciudad& b) {
    if (a.clave != b.clave) return a.clave < b.clave;

    return a.original < b.original;
}

struct ComparadorCiudad {
    const GrafoCiudades* grafo;
    bool normalizado = true;

    bool operator()(std::size_t a, std::size_t b) const {
        if (normalizado) {
            return ciudadMenor(
                grafo->ciudad(b),
                grafo->ciudad(a)
            );
        }

        return grafo->ciudad(b).original <
               grafo->ciudad(a).original;
    }
};

struct OrdenCiudades {
    std::vector<std::size_t> indices;
    std::size_t comparaciones = 0;
};

inline OrdenCiudades ordenarCiudades(
    const GrafoCiudades& grafo,
    bool normalizado = true
) {
    std::vector<std::size_t> indices;

    for (std::size_t i = 0; i < grafo.cantidadCiudades(); ++i) {
        indices.push_back(i);
    }

    OrdenCiudades resultado;
    int altura = 0;

    resultado.indices = heapSort(
        indices,
        ComparadorCiudad{&grafo, normalizado},
        resultado.comparaciones,
        altura
    );

    return resultado;
}

struct ComparadorVecino {
    const GrafoCiudades* grafo;

    bool operator()(const Arista& a, const Arista& b) const {
        return ciudadMenor(
            grafo->ciudad(b.destino),
            grafo->ciudad(a.destino)
        );
    }
};

inline std::vector<Arista> ordenarVecinos(
    const GrafoCiudades& grafo,
    std::size_t origen
) {
    std::size_t comparaciones = 0;
    int altura = 0;

    return heapSort(
        grafo.vecinos(origen),
        ComparadorVecino{&grafo},
        comparaciones,
        altura
    );
}

inline std::size_t posicionCiudad(
    const GrafoCiudades& grafo,
    const OrdenCiudades& orden,
    const std::string& nombre
) {
    const auto ciudad = grafo.buscarCiudad(nombre);

    if (!ciudad.encontrada) return 0;

    for (std::size_t i = 0; i < orden.indices.size(); ++i) {
        if (orden.indices[i] == ciudad.indice) return i + 1;
    }

    return 0;
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_ORDENCIUDADES_H
