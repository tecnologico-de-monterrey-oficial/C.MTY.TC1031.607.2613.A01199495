//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_PRUEBASDIJKSTRA_H
#define C_MTY_TC1031_607_2613_A01199495_PRUEBASDIJKSTRA_H
#include "Dijkstra.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace evidencia4 {

inline void probarDijkstra() {
    const auto comprobar = [](
        bool condicion,
        const std::string& mensaje
    ) {
        if (!condicion) throw std::runtime_error(mensaje);
    };

    GrafoCiudades grafo;

    grafo.agregarRuta({
        "A", "B",
        {true, 1, 10},
        {true, 100, 1}
    });

    grafo.agregarRuta({
        "A", "C",
        {true, 10, 2},
        {true, 1, 5}
    });

    grafo.agregarRuta({
        "C", "B",
        {true, 10, 2},
        {true, 1, 5}
    });

    grafo.agregarRuta({
        "B", "D",
        {true, 1, 1},
        {true, 1, 1}
    });

    grafo.agregarRuta({
        "C", "D",
        {true, 1, 20},
        {true, 20, 20}
    });

    grafo.agregarRuta({
        "D", "E",
        {},
        {true, 3, 3}
    });

    grafo.agregarRuta({
        "F", "G",
        {true, 1, 1},
        {}
    });

    const RutasGrafo rutas(grafo);

    const auto a = grafo.buscarCiudad("A").indice;
    const auto d = grafo.buscarCiudad("D").indice;
    const auto e = grafo.buscarCiudad("E").indice;
    const auto f = grafo.buscarCiudad("F").indice;

    const auto trenKm = rutas.dijkstra(
        a, d, Medio::Tren, Metrica::Km
    );

    const auto trenTiempo = rutas.dijkstra(
        a, d, Medio::Tren, Metrica::Minutos
    );

    comprobar(
        trenKm.existe &&
        textoCamino(grafo, trenKm) == "A -> C -> B -> D" &&
        trenKm.km == 5 &&
        trenKm.minutos == 21,
        "Tren por km y totales"
    );

    comprobar(
        trenTiempo.existe &&
        textoCamino(grafo, trenTiempo) == "A -> B -> D" &&
        trenTiempo.km == 11 &&
        trenTiempo.minutos == 2,
        "Tren por minutos y totales"
    );

    comprobar(
        trenKm.camino != trenTiempo.camino,
        "Corta y rapida diferentes"
    );

    comprobar(
        trenKm.contadores.push == 6 &&
        trenKm.contadores.pop == 6 &&
        trenKm.contadores.descartados == 2 &&
        trenKm.contadores.relajaciones == 5,
        "Contadores conocidos y eliminacion perezosa"
    );

    const auto carroKm = rutas.dijkstra(
        a, e, Medio::Carro, Metrica::Km
    );

    const auto carroTiempo = rutas.dijkstra(
        a, e, Medio::Carro, Metrica::Minutos
    );

    comprobar(
        carroKm.existe &&
        textoCamino(grafo, carroKm) == "A -> B -> D -> E" &&
        carroKm.km == 5 &&
        carroKm.minutos == 104,
        "Carro por km"
    );

    comprobar(
        carroTiempo.existe &&
        textoCamino(grafo, carroTiempo) == "A -> C -> B -> D -> E" &&
        carroTiempo.km == 14 &&
        carroTiempo.minutos == 6,
        "Carro por minutos"
    );

    comprobar(
        !rutas.dijkstra(
            a, e, Medio::Tren, Metrica::Km
        ).existe,
        "Destino sin tren"
    );

    comprobar(
        !rutas.dijkstra(
            a, f, Medio::Carro, Metrica::Minutos
        ).existe,
        "Componente no conectado"
    );

    comprobar(
        !rutas.dijkstra(
            d, a, Medio::Tren, Metrica::Km
        ).existe,
        "Respetar direccion"
    );

    const auto misma = rutas.dijkstra(
        a, a, Medio::Tren, Metrica::Km
    );

    comprobar(
        misma.existe &&
        misma.camino.size() == 1 &&
        misma.km == 0 &&
        misma.minutos == 0,
        "Misma ciudad sin tramos"
    );

    comprobar(
        rutas.dijkstra(
            a, d, Medio::Tren, Metrica::Km
        ).camino == trenKm.camino,
        "Busquedas independientes y repetibles"
    );

    const auto sinTren = rutas.dijkstra(
        a, e, Medio::Tren, Metrica::Km
    );

    comprobar(
        textoResultadoRuta(
            grafo, sinTren, a, e, Medio::Tren, Metrica::Km
        ).find("No hay ruta en tren de A a E") != std::string::npos,
        "Mensaje sin ruta"
    );

    GrafoCiudades empate;

    empate.agregarRuta({"P", "Z", {true, 1, 1}, {}});
    empate.agregarRuta({"P", "Q", {true, 1, 1}, {}});
    empate.agregarRuta({"Z", "T", {true, 1, 1}, {}});
    empate.agregarRuta({"Q", "T", {true, 1, 1}, {}});

    const RutasGrafo rutasEmpate(empate);

    const auto elegida = rutasEmpate.dijkstra(
        empate.buscarCiudad("P").indice,
        empate.buscarCiudad("T").indice,
        Medio::Tren,
        Metrica::Km
    );

    comprobar(
        textoCamino(empate, elegida) == "P -> Q -> T",
        "Desempate alfabetico determinista"
    );

    GrafoCiudades cero;

    cero.agregarRuta({"Z", "Y", {true, 0, 1}, {}});
    cero.agregarRuta({"Y", "Z", {true, 0, 1}, {}});

    const RutasGrafo rutasCero(cero);

    const auto gratis = rutasCero.dijkstra(
        cero.buscarCiudad("Z").indice,
        cero.buscarCiudad("Y").indice,
        Medio::Tren,
        Metrica::Minutos
    );

    comprobar(
        gratis.existe &&
        gratis.minutos == 0 &&
        gratis.km == 1 &&
        gratis.camino.size() == 2,
        "Ciclo con tiempo cero"
    );

    GrafoCiudades enorme;

    enorme.agregarRuta({
        "L", "M",
        {true, 1, std::numeric_limits<long long>::max()},
        {}
    });

    enorme.agregarRuta({
        "M", "N",
        {true, 1, 1},
        {}
    });

    const RutasGrafo rutasEnormes(enorme);

    bool rechazo = false;

    try {
        rutasEnormes.dijkstra(
            0, 2, Medio::Tren, Metrica::Km
        );
    } catch (const std::overflow_error&) {
        rechazo = true;
    }

    comprobar(rechazo, "No desbordar costos de ruta");

    comprobar(
        rutasEnormes.dijkstra(
            0, 1, Medio::Tren, Metrica::Km
        ).existe,
        "Costo maximo representable valido"
    );

    rechazo = false;

    try {
        rutas.dijkstra(
            grafo.cantidadCiudades(),
            a,
            Medio::Carro,
            Metrica::Km
        );
    } catch (const std::invalid_argument&) {
        rechazo = true;
    }

    comprobar(rechazo, "Rechazar indice invalido");

    std::cout
        << "[OK] Dijkstra: cuatro variantes, rutas, totales y contadores\n"
        << "[OK] Dijkstra: sin ruta, direccion, empates, tiempo cero y desbordamiento\n";
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_PRUEBASDIJKSTRA_H
