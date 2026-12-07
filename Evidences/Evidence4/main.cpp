//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//
#include "LectorCSV.h"
#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    using namespace evidencia4;

    if (argc > 2) {
        std::cerr << "Uso: " << argv[0] << " [archivo.csv]\n";
        return 1;
    }

    try {
        const auto carga = cargarArchivoCSV(
            argc == 2 ? argv[1] : "data/EuropeCities2026.csv"
        );

        imprimirCarga(std::cout, carga);

        std::cout
            << "\nPaso 1: consulta de ciudades. "
            << "Escribe salir para terminar.\n";

        std::string nombre;

        while (true) {
            std::cout << "Ciudad: ";

            if (!std::getline(std::cin, nombre)) break;

            try {
                const auto clave = normalizarNombre(nombre);

                if (clave == "salir") break;

                if (clave.empty()) {
                    std::cout << "Escribe un nombre de ciudad.\n";
                    continue;
                }

                const auto resultado =
                    carga.grafo.buscarCiudad(nombre);

                if (!resultado.encontrada) {
                    std::cout
                        << "Ciudad inexistente: "
                        << recortar(nombre)
                        << '\n';
                } else {
                    std::cout
                        << "Encontrada: "
                        << carga.grafo.ciudad(resultado.indice).original
                        << " | indice=" << resultado.indice
                        << " | comparaciones="
                        << resultado.comparaciones
                        << '\n';
                }
            } catch (const std::invalid_argument& error) {
                std::cout
                    << "Entrada invalida: "
                    << error.what()
                    << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}