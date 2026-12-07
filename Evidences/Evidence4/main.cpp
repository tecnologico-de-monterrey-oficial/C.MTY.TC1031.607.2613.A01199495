//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//
#include "LectorCSV.h"
#include "Salidas.h"
#include "Recorridos.h"
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace evidencia4;

bool pedirPosicion(
    const GrafoCiudades& grafo,
    const std::string& ciudad,
    std::size_t& posicion
) {
    posicion = 0;

    if (!grafo.buscarCiudad(ciudad).encontrada) {
        std::cout << ciudad << " no aparece en este archivo.\n";
        return true;
    }

    std::string linea;

    while (true) {
        std::cout
            << "Antes de ordenar, en que posicion crees que quedara "
            << ciudad
            << "? (1 a " << grafo.cantidadCiudades() << "): ";

        if (!std::getline(std::cin, linea)) return false;

        std::istringstream entrada(linea);
        std::size_t valor = 0;

        if (entrada >> valor) {
            entrada >> std::ws;

            if (
                entrada.eof() &&
                valor >= 1 &&
                valor <= grafo.cantidadCiudades()
            ) {
                posicion = valor;
                return true;
            }
        }

        std::cout
            << "Escribe una posicion entera dentro del rango.\n";
    }
}

void compararPrediccion(
    const GrafoCiudades& grafo,
    const OrdenCiudades& orden,
    const OrdenCiudades& bytes,
    const std::string& ciudad,
    std::size_t prediccion
) {
    if (prediccion == 0) return;

    const auto posicion = posicionCiudad(grafo, orden, ciudad);

    std::cout
        << ciudad
        << ": prediccion=" << prediccion
        << " | posicion real=" << posicion
        << " | coincide="
        << (prediccion == posicion ? "si" : "no")
        << " | comparando string sin normalizar="
        << posicionCiudad(grafo, bytes, ciudad)
        << '\n';
}

bool opcionCiudades(const GrafoCiudades& grafo) {
    std::size_t malaga = 0;
    std::size_t ostersund = 0;

    if (
        !pedirPosicion(grafo, "Málaga", malaga) ||
        !pedirPosicion(grafo, "Östersund", ostersund)
    ) {
        return false;
    }

    std::string prediccionBytes;

    while (prediccionBytes.empty()) {
        std::cout
            << "Que pasaria si compararas los string directamente, "
            << "sin normalizar? ";

        if (!std::getline(std::cin, prediccionBytes)) {
            return false;
        }

        prediccionBytes = recortar(prediccionBytes);

        if (prediccionBytes.empty()) {
            std::cout << "Escribe tu prediccion.\n";
        }
    }

    const auto orden = ordenarCiudades(grafo);
    const auto bytes = ordenarCiudades(grafo, false);
    const auto contenido = textoCiudades(grafo, orden);

    guardarSalida("output602-1.out", contenido);

    std::cout
        << "\nAlgoritmo: Heap Sort (heap propio de Act2.7)\n"
        << "Ciudades: " << orden.indices.size()
        << "\nComparaciones del ordenamiento normalizado: "
        << orden.comparaciones
        << '\n'
        << "Prediccion sobre string sin normalizar: "
        << prediccionBytes
        << '\n';

    compararPrediccion(
        grafo, orden, bytes, "Málaga", malaga
    );

    compararPrediccion(
        grafo, orden, bytes, "Östersund", ostersund
    );

    std::cout
        << '\n'
        << contenido
        << "Archivo generado: output602-1.out\n";

    return true;
}

void opcionAdyacencias(const GrafoCiudades& grafo) {
    const auto contenido = textoAdyacencias(grafo);

    guardarSalida("output602-2.out", contenido);

    std::cout << '\n' << contenido;

    imprimirEstadisticas(
        std::cout,
        grafo.estadisticasHash()
    );

    std::cout << "Archivo generado: output602-2.out\n";
}

bool pedirCiudad(
    const GrafoCiudades& grafo,
    const std::string& mensaje,
    std::size_t& indice
) {
    std::string nombre;

    while (true) {
        std::cout << mensaje;

        if (!std::getline(std::cin, nombre)) return false;

        nombre = recortar(nombre);

        if (nombre.empty()) {
            std::cout << "Escribe un nombre de ciudad.\n";
            continue;
        }

        try {
            const auto ciudad = grafo.buscarCiudad(nombre);

            if (ciudad.encontrada) {
                indice = ciudad.indice;
                return true;
            }

            std::cout << "Ciudad inexistente: " << nombre << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << "Entrada invalida: " << error.what() << '\n';
        }
    }
}

bool opcionRecorridos(const GrafoCiudades& grafo) {
    std::size_t inicio = 0;

    if (!pedirCiudad(grafo, "Ciudad de inicio: ", inicio)) {
        return false;
    }

    const RecorridosGrafo recorridos(grafo);

    const auto bfs = recorridos.bfs(inicio);
    const auto dfs = recorridos.dfs(inicio);

    guardarSalida(
        "output602-3.out",
        textoRecorrido(grafo, bfs)
    );

    guardarSalida(
        "output602-4.out",
        textoRecorrido(grafo, dfs)
    );

    std::cout
        << "\nBFS desde " << grafo.ciudad(inicio).original
        << '\n'
        << std::left << std::setw(28) << "Ciudad"
        << "Nivel\n";

    for (auto indice : bfs.orden) {
        std::cout
            << std::setw(28) << grafo.ciudad(indice).original
            << bfs.niveles[indice]
            << '\n';
    }

    std::cout
        << textoNoAlcanzables(grafo, bfs)
        << "\n\nDFS desde "
        << grafo.ciudad(inicio).original
        << '\n';

    for (std::size_t i = 0; i < dfs.orden.size(); ++i) {
        std::cout
            << std::setw(5) << i + 1
            << grafo.ciudad(dfs.orden[i]).original
            << '\n';
    }

    std::cout
        << textoNoAlcanzables(grafo, dfs)
        << '\n'
        << "Ciudades visitadas: " << bfs.orden.size()
        << " de " << grafo.cantidadCiudades()
        << '\n'
        << "Archivos generados: output602-3.out y output602-4.out\n";

    return true;
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Uso: " << argv[0] << " [archivo.csv]\n";
        return 1;
    }

    try {
        const auto carga = cargarArchivoCSV(
            argc == 2 ? argv[1] : "data/EuropeCities2026.csv"
        );

        imprimirCarga(std::cout, carga);

        std::string opcion;

        while (true) {
            std::cout
                << "\n=== Agencia de viajes ===\n"
                << "1. Ciudades en orden alfabetico\n"
                << "2. Lista de adyacencias\n"
                << "3. Recorridos BFS y DFS\n"
                << "5. Salir\n"
                << "Opcion: ";

            if (!std::getline(std::cin, opcion)) break;

            opcion = recortar(opcion);

            if (opcion == "5") break;

            if (
                opcion != "1" &&
                opcion != "2" &&
                opcion != "3"
            ) {
                std::cout
                    << "Opcion invalida. Elige 1, 2, 3 o 5.\n";
                continue;
            }

            if (carga.grafo.cantidadCiudades() == 0) {
                std::cout
                    << "No hay ciudades validas para mostrar.\n";
                continue;
            }

            try {
                if (opcion == "1") {
                    if (!opcionCiudades(carga.grafo)) break;
                } else if (opcion == "2") {
                    opcionAdyacencias(carga.grafo);
                } else {
                    if (!opcionRecorridos(carga.grafo)) break;
                }
            } catch (const std::exception& error) {
                std::cout << "Error: " << error.what() << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}