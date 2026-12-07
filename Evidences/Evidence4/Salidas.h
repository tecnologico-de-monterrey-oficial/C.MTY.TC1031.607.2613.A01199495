//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_SALIDAS_H
#define C_MTY_TC1031_607_2613_A01199495_SALIDAS_H

#include "OrdenCiudades.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace evidencia4 {

    inline std::string textoCiudades(
        const GrafoCiudades& grafo,
        const OrdenCiudades& orden
    ) {
        std::ostringstream salida;

        for (auto indice : orden.indices) {
            salida << grafo.ciudad(indice).original << '\n';
        }

        return salida.str();
    }

    inline std::string textoMedio(const DatosMedio& medio) {
        if (!medio.existe) return "-";

        return formatoTiempo(medio.minutos) +
               " " +
               std::to_string(medio.km) +
               " km";
    }

    inline std::string textoAdyacencias(const GrafoCiudades& grafo) {
        const auto orden = ordenarCiudades(grafo);
        std::ostringstream salida;

        for (auto origen : orden.indices) {
            salida << grafo.ciudad(origen).original << " -> ";

            const auto vecinos = ordenarVecinos(grafo, origen);

            if (vecinos.empty()) salida << '-';

            for (std::size_t i = 0; i < vecinos.size(); ++i) {
                if (i > 0) salida << ", ";

                const auto& arista = vecinos[i];

                salida << grafo.ciudad(arista.destino).original
                       << " (tren " << textoMedio(arista.tren)
                       << " | carro " << textoMedio(arista.carro)
                       << ')';
            }

            salida << '\n';
        }

        return salida.str();
    }

    inline void guardarSalida(
        const std::string& archivo,
        const std::string& contenido
    ) {
        std::ofstream salida(archivo);

        if (!salida) {
            throw std::runtime_error(
                "No se pudo crear: " + archivo
            );
        }

        salida << contenido;
        salida.close();

        if (!salida) {
            throw std::runtime_error(
                "No se pudo completar: " + archivo
            );
        }
    }

}
#endif //C_MTY_TC1031_607_2613_A01199495_SALIDAS_H
