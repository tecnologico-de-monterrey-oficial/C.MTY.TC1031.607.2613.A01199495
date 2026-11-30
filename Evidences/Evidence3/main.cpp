#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "LectorJSON.h"
#include "Ordenamiento.h"
#include "Consultas.h"

std::string rutaPredeterminada() {
    std::filesystem::path besideSource = std::filesystem::path(__FILE__).parent_path() / "data/log607-3.json";
    if (std::filesystem::exists(besideSource)) return besideSource.string();
    for (const char* candidate : {"Evidences/Evidence3/data/log607-3.json",
                                  "data/log607-3.json", "log607-3.json"}) {
        if (std::filesystem::exists(candidate)) return candidate;
    }
    return "Evidences/Evidence3/data/log607-3.json";
}

bool leerOpcion(int& option) {
    std::string line;
    while (true) {
        std::cout << "Opcion: ";
        if (!std::getline(std::cin, line)) return false;
        std::istringstream input(line);
        if (input >> option) {
            input >> std::ws;
            if (input.eof() && option >= 1 && option <= 5) return true;
        }
        std::cout << "Opcion invalida. Escribe un entero del 1 al 5.\n";
    }
}

int main() {
    std::cout << "===== EVIDENCIA 3 - ANALIZADOR DE INCIDENTES =====\n";
    std::vector<Registro> records;
    BST<std::uint32_t> ips;
    ReporteLectura report;
    std::string path = rutaPredeterminada(), error;
    while (!cargarArchivo(path, records, ips, report, error)) {
        std::cout << error << "\nEscribe otra ruta (Enter para salir): ";
        if (!std::getline(std::cin, path) || path.empty()) return 0;
    }
    std::cout << "Archivo: " << path << '\n'
              << "Registros leidos: " << report.read << '\n'
              << "Registros validos: " << records.size() << '\n'
              << "Registros invalidos: " << report.invalid.size() << '\n';
    for (const RegistroInvalido& invalid : report.invalid) {
        std::cout << "Posicion " << invalid.position << " (linea " << invalid.line
                  << "): " << invalid.reason << '\n';
    }
    const int treeHeight = ips.height();
    std::cout << "IPs distintas: " << ips.size() << '\n'
              << "Altura del BST (niveles): " << treeHeight << '\n';
    while (true) {
        std::cout << "\n1. Ordenar de mayor a menor (MaxHeap)\n"
                  << "2. Ordenar de menor a mayor (MinHeap)\n"
                  << "3. Top 10 de IPs\n"
                  << "4. Buscar IP\n"
                  << "5. Salir\n";
        int option;
        if (!leerOpcion(option) || option == 5) break;
        if (option == 1 || option == 2) {
            std::filesystem::path directory = std::filesystem::absolute(std::filesystem::path(__FILE__)).parent_path();
            if (!ordenarLogs(records, option == 2, directory)) break;
        } else if (option == 3) mostrarTop10(ips);
        else if (option == 4 && !buscarIP(ips, treeHeight)) break;
    }
    return 0;
}
