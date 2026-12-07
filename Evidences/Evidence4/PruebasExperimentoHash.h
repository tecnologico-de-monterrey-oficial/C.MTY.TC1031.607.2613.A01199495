//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_PRUEBASEXPERIMENTOHASH_H
#define C_MTY_TC1031_607_2613_A01199495_PRUEBASEXPERIMENTOHASH_H
#include "ExperimentoHash.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace evidencia4 {

inline void probarExperimentoHash() {
    const auto comprobar = [](
        bool condicion,
        const std::string& mensaje
    ) {
        if (!condicion) throw std::runtime_error(mensaje);
    };

    GrafoCiudades vacio;
    const auto sinCiudades = compararFuncionesHash(vacio);

    comprobar(
        sinCiudades.polinomial.m == 11 &&
        sinCiudades.primerCaracter.m == 11 &&
        sinCiudades.polinomial.n == 0 &&
        sinCiudades.primerCaracter.n == 0 &&
        sinCiudades.polinomial.listaMax == 0 &&
        sinCiudades.primerCaracter.listaMax == 0 &&
        sinCiudades.polinomial.promedioExitoso == 0 &&
        sinCiudades.primerCaracter.promedioExitoso == 0,
        "Experimento con grafo vacio"
    );

    GrafoCiudades pequeno;

    pequeno.agregarRuta({"aa", "ab", {true, 1, 1}, {}});
    pequeno.agregarRuta({"ab", "ac", {true, 1, 1}, {}});
    pequeno.agregarRuta({"ac", "ad", {true, 1, 1}, {}});
    pequeno.agregarRuta({"ad", "ae", {true, 1, 1}, {}});

    const auto conocido = compararFuncionesHash(pequeno);

    comprobar(
        conocido.polinomial.n == 5 &&
        conocido.polinomial.m == 11 &&
        conocido.polinomial.vacias == 6 &&
        conocido.polinomial.listaMax == 1 &&
        conocido.polinomial.promedioExitoso == 1,
        "Horner: cinco claves en casillas distintas"
    );

    comprobar(
        conocido.primerCaracter.n == 5 &&
        conocido.primerCaracter.m == 11 &&
        conocido.primerCaracter.vacias == 10 &&
        conocido.primerCaracter.listaMax == 5 &&
        conocido.primerCaracter.promedioExitoso == 3,
        "Primer caracter: cadena de cinco y promedio tres"
    );

    comprobar(
        conocido.polinomial.alfa == conocido.primerCaracter.alfa &&
        conocido.polinomial.rehashes == conocido.primerCaracter.rehashes,
        "Misma carga y misma regla de crecimiento"
    );

    GrafoCiudades grande;

    for (std::size_t i = 0; i < 35; ++i) {
        grande.agregarRuta({
            "ciudad" + std::to_string(i),
            "ciudad" + std::to_string(i + 1),
            {true, 1, 1},
            {}
        });
    }

    const auto antes = grande.estadisticasHash();
    const auto resultado = compararFuncionesHash(grande);

    comprobar(
        resultado.polinomial.n == 36 &&
        resultado.primerCaracter.n == 36 &&
        resultado.polinomial.m == 97 &&
        resultado.primerCaracter.m == 97 &&
        resultado.polinomial.rehashes == 3 &&
        resultado.primerCaracter.rehashes == 3,
        "Rehash igual para ambas funciones"
    );

    comprobar(
        resultado.primerCaracter.listaMax == 36 &&
        resultado.primerCaracter.vacias == 96 &&
        resultado.primerCaracter.promedioExitoso == 18.5,
        "El rehash no separa claves con la misma inicial"
    );

    comprobar(
        grande.estadisticasHash().n == antes.n &&
        grande.estadisticasHash().m == antes.m &&
        grande.estadisticasHash().listaMax == antes.listaMax,
        "El experimento conserva el grafo y su tabla original"
    );

    const auto repetido = compararFuncionesHash(grande);

    comprobar(
        repetido.polinomial.promedioExitoso ==
            resultado.polinomial.promedioExitoso &&
        repetido.primerCaracter.promedioExitoso ==
            resultado.primerCaracter.promedioExitoso,
        "Medicion repetible"
    );

    comprobar(
        textoExperimentoHash(conocido).find(
            "Comparaciones promedio"
        ) != std::string::npos,
        "Reporte de comparaciones promedio"
    );

    std::cout
        << "[OK] Experimento hash: funciones comparadas con el mismo orden y rehash\n"
        << "[OK] Experimento hash: promedios medidos, colisiones y grafo sin cambios\n";
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_PRUEBASEXPERIMENTOHASH_H
