//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_PRUEBASRECORRIDOS_H
#define C_MTY_TC1031_607_2613_A01199495_PRUEBASRECORRIDOS_H
#include "Recorridos.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace evidencia4 {

inline void probarRecorridos() {
    const auto comprobar = [](
        bool condicion,
        const std::string& mensaje
    ) {
        if (!condicion) throw std::runtime_error(mensaje);
    };

    GrafoCiudades grafo;

    grafo.agregarRuta({"A", "C", {}, {true, 1, 1}});
    grafo.agregarRuta({"A", "B", {true, 1, 1}, {}});
    grafo.agregarRuta({"B", "D", {true, 1, 1}, {}});
    grafo.agregarRuta({"B", "C", {}, {true, 1, 1}});
    grafo.agregarRuta({"C", "E", {true, 1, 1}, {}});
    grafo.agregarRuta({"E", "A", {}, {true, 1, 1}});
    grafo.agregarRuta({"G", "F", {true, 1, 1}, {}});

    const RecorridosGrafo recorridos(grafo);
    const auto inicio = grafo.buscarCiudad("a").indice;

    const auto bfs = recorridos.bfs(inicio);
    const auto dfs = recorridos.dfs(inicio);

    comprobar(
        textoRecorrido(grafo, bfs) ==
            "A\nB\nC\nD\nE\nNo alcanzables: F, G\n",
        "BFS alfabetico y no alcanzables"
    );

    comprobar(
        textoRecorrido(grafo, dfs) ==
            "A\nB\nC\nE\nD\nNo alcanzables: F, G\n",
        "DFS debe coincidir con preorden recursivo"
    );

    const std::vector<std::string> nombres{
        "A", "B", "C", "D", "E"
    };

    const std::vector<std::size_t> niveles{
        0, 1, 1, 2, 2
    };

    for (std::size_t i = 0; i < nombres.size(); ++i) {
        comprobar(
            bfs.niveles[
                grafo.buscarCiudad(nombres[i]).indice
            ] == niveles[i],
            "Nivel BFS"
        );
    }

    comprobar(
        bfs.orden.size() == 5 && dfs.orden.size() == 5,
        "Ciclos y aristas cruzadas sin repetir"
    );

    comprobar(
        recorridos.bfs(inicio).orden == bfs.orden &&
        recorridos.dfs(inicio).orden == dfs.orden,
        "Recorridos repetibles sin estado compartido"
    );

    const auto desdeF = recorridos.bfs(
        grafo.buscarCiudad("F").indice
    );

    comprobar(
        textoRecorrido(grafo, desdeF) ==
            "F\nNo alcanzables: A, B, C, D, E, G\n",
        "No inventar conexion inversa"
    );

    GrafoCiudades conectado;

    conectado.agregarRuta({
        "Málaga", "Östersund",
        {},
        {true, 1, 1}
    });

    const RecorridosGrafo recorridosConectados(conectado);

    const auto todos = recorridosConectados.dfs(
        conectado.buscarCiudad("MALAGA").indice
    );

    comprobar(
        textoRecorrido(conectado, todos) ==
            "Málaga\nÖstersund\nNo alcanzables: -\n",
        "Conexion solo en carro y todos alcanzables"
    );

    const auto desdeOstersund = recorridosConectados.bfs(
        conectado.buscarCiudad("ostersund").indice
    );

    comprobar(
        textoNoAlcanzables(conectado, desdeOstersund) ==
            "No alcanzables: Málaga",
        "Nombres originales en no alcanzables"
    );

    bool rechazoBfs = false;
    bool rechazoDfs = false;

    try {
        recorridos.bfs(grafo.cantidadCiudades());
    } catch (const std::invalid_argument&) {
        rechazoBfs = true;
    }

    try {
        recorridos.dfs(grafo.cantidadCiudades());
    } catch (const std::invalid_argument&) {
        rechazoDfs = true;
    }

    comprobar(
        rechazoBfs && rechazoDfs,
        "Rechazar indice inexistente"
    );

    GrafoCiudades vacio;
    const RecorridosGrafo recorridosVacios(vacio);

    rechazoBfs = false;
    rechazoDfs = false;

    try {
        recorridosVacios.bfs(0);
    } catch (const std::invalid_argument&) {
        rechazoBfs = true;
    }

    try {
        recorridosVacios.dfs(0);
    } catch (const std::invalid_argument&) {
        rechazoDfs = true;
    }

    comprobar(
        rechazoBfs && rechazoDfs,
        "Rechazar inicio en grafo vacio"
    );

    std::cout
        << "[OK] BFS: cola, niveles, orden alfabetico y no alcanzables\n"
        << "[OK] DFS: preorden, ciclos, aristas cruzadas y grafo dirigido\n";
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_PRUEBASRECORRIDOS_H
