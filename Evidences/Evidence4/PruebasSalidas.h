//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_PRUEBASSALIDAS_H
#define C_MTY_TC1031_607_2613_A01199495_PRUEBASSALIDAS_H

#include "Salidas.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace evidencia4 {

inline void probarOrdenYAdyacencias() {
    const auto comprobar = [](
        bool condicion,
        const std::string& mensaje
    ) {
        if (!condicion) throw std::runtime_error(mensaje);
    };

    GrafoCiudades vacio;
    const auto ordenVacio = ordenarCiudades(vacio);

    comprobar(
        ordenVacio.indices.empty() &&
        ordenVacio.comparaciones == 0,
        "Orden vacio"
    );

    comprobar(
        textoAdyacencias(vacio).empty(),
        "Adyacencias vacias"
    );

    GrafoCiudades grafo;

    grafo.agregarRuta({
        "Zaragoza", "Málaga",
        {true, 65, 10},
        {}
    });

    grafo.agregarRuta({
        "Zaragoza", "Amsterdam",
        {},
        {true, 288, 388}
    });

    grafo.agregarRuta({
        "Málaga", "Östersund",
        {true, 90, 20},
        {true, 120, 30}
    });

    grafo.agregarRuta({
        "Amsterdam", "Madrid",
        {true, 1500, 9},
        {}
    });

    const auto orden = ordenarCiudades(grafo);

    const std::string ciudades =
        "Amsterdam\n"
        "Madrid\n"
        "Málaga\n"
        "Östersund\n"
        "Zaragoza\n";

    comprobar(
        textoCiudades(grafo, orden) == ciudades,
        "Orden por nombre normalizado"
    );

    comprobar(
        orden.comparaciones > 0,
        "Contador de comparaciones"
    );

    comprobar(
        posicionCiudad(grafo, orden, "MALAGA") == 3,
        "Posicion con nombre normalizado"
    );

    comprobar(
        posicionCiudad(grafo, orden, "No existe") == 0,
        "Ciudad ausente sin posicion"
    );

    comprobar(
        ciudadMenor(
            {"MALAGA", "malaga"},
            {"Málaga", "malaga"}
        ),
        "Desempate por original"
    );

    const auto bytes = ordenarCiudades(grafo, false);

    comprobar(
        posicionCiudad(grafo, bytes, "ostersund") == 5,
        "Diferencia al comparar bytes"
    );

    const std::string adyacencias =
        "Amsterdam -> Madrid (tren 25:00 9 km | carro -)\n"
        "Madrid -> -\n"
        "Málaga -> Östersund (tren 1:30 20 km | carro 2:00 30 km)\n"
        "Östersund -> -\n"
        "Zaragoza -> Amsterdam (tren - | carro 4:48 388 km), Málaga (tren 1:05 10 km | carro -)\n";

    comprobar(
        textoAdyacencias(grafo) == adyacencias,
        "Formato y orden de adyacencias"
    );

    comprobar(
        textoAdyacencias(grafo) == adyacencias,
        "Salida determinista"
    );

    comprobar(
        grafo.vecinos(
            grafo.buscarCiudad("Zaragoza").indice
        )[0].destino == grafo.buscarCiudad("Málaga").indice,
        "Ordenar no modifica el grafo"
    );

    std::cout
        << "[OK] Heap Sort: acentos, desempate, posiciones y comparaciones\n"
        << "[OK] Adyacencias: vecinos ordenados, medios ausentes y formato\n";
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_PRUEBASSALIDAS_H
