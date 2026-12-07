//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_GRAFOCIUDADES_H
#define C_MTY_TC1031_607_2613_A01199495_GRAFOCIUDADES_H
#include "Normalizacion.h"
#include "Ruta.h"
#include "TablaCiudades.h"
#include <stdexcept>
#include <string>
#include <vector>

namespace evidencia4 {

struct Ciudad {
    std::string original;
    std::string clave;
};

// Adaptacion del almacenamiento de GraphBase.h de Act3.1.
class GrafoCiudades {
private:
    std::vector<Ciudad> ciudades;
    std::vector<std::vector<Arista>> adyacencias;
    TablaCiudades indices;

    std::size_t agregarCiudad(const std::string& nombre) {
        const std::string clave = normalizarNombre(nombre);
        const auto resultado = indices.buscar(clave);

        if (resultado.encontrada) return resultado.indice;

        const auto indice = ciudades.size();

        ciudades.push_back({recortar(nombre), clave});
        adyacencias.emplace_back();
        indices.insertar(clave, indice);

        return indice;
    }

    static bool medioValido(const DatosMedio& medio) {
        return !medio.existe ||
               (medio.minutos >= 0 && medio.km > 0);
    }

public:
    BusquedaCiudad buscarCiudad(const std::string& nombre) const {
        return indices.buscar(normalizarNombre(nombre));
    }

    bool existeConexion(
        const std::string& origen,
        const std::string& destino
    ) const {
        const auto u = buscarCiudad(origen);
        const auto v = buscarCiudad(destino);

        if (!u.encontrada || !v.encontrada) return false;

        for (const auto& arista : adyacencias[u.indice]) {
            if (arista.destino == v.indice) return true;
        }

        return false;
    }

    // Pregunta a Chat "Reutiliza mi grafo". Editada: dos medios por arista porque el original solo guarda un peso.
    bool agregarRuta(const Ruta& ruta) {
        const auto origen = normalizarNombre(ruta.origen);
        const auto destino = normalizarNombre(ruta.destino);

        if (
            origen.empty() ||
            destino.empty() ||
            origen == destino ||
            (!ruta.tren.existe && !ruta.carro.existe) ||
            !medioValido(ruta.tren) ||
            !medioValido(ruta.carro)
        ) {
            throw std::invalid_argument("Ruta invalida para el grafo");
        }

        if (existeConexion(ruta.origen, ruta.destino)) {
            return false;
        }

        // Las ciudades se crean despues de validar la ruta completa.
        const auto u = agregarCiudad(ruta.origen);
        const auto v = agregarCiudad(ruta.destino);

        adyacencias[u].push_back({v, ruta.tren, ruta.carro});

        return true;
    }

    std::size_t cantidadCiudades() const {
        return ciudades.size();
    }

    const Ciudad& ciudad(std::size_t indice) const {
        return ciudades.at(indice);
    }

    const std::vector<Arista>& vecinos(std::size_t indice) const {
        return adyacencias.at(indice);
    }

    EstadisticasHash estadisticasHash() const {
        return indices.estadisticas();
    }
};

}
#endif //C_MTY_TC1031_607_2613_A01199495_GRAFOCIUDADES_H
