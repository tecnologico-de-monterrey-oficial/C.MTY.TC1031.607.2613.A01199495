#ifndef EVIDENCE3_ORDENAMIENTO_H
#define EVIDENCE3_ORDENAMIENTO_H

#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Heap.h"
#include "Registro.h"

struct ComparadorRegistro {
    bool ascendente;
    bool operator()(const Registro& a, const Registro& b) const {
        return ascendente ? b < a : a < b;
    }
};

struct ResultadoOrdenamiento {
    std::vector<Registro> records;
    std::size_t comparisons = 0;
    int height = 0;
    double milliseconds = 0;
};

inline ResultadoOrdenamiento heapSortMedido(const std::vector<Registro>& records,
                                           bool ascending, int repetitions = 1) {
    ResultadoOrdenamiento result;
    result.records.reserve(records.size() * static_cast<std::size_t>(repetitions));
    Heap<Registro, ComparadorRegistro> heap(ComparadorRegistro{ascending});
    auto start = std::chrono::steady_clock::now();
    for (int repetition = 0; repetition < repetitions; ++repetition) {
        for (const Registro& record : records) heap.push(record);
    }
    result.height = heap.height();
    while (!heap.empty()) result.records.push_back(heap.pop());
    auto finish = std::chrono::steady_clock::now();
    result.milliseconds = std::chrono::duration<double, std::milli>(finish - start).count();
    result.comparisons = heap.getComparisons();
    return result;
}

inline const char* textoPrediccion(int option) {
    const char* labels[] = {"aproximadamente igual", "aproximadamente el doble",
                            "un poco mas del doble", "aproximadamente cuatro veces"};
    return labels[option - 1];
}

inline bool pedirPrediccion(int& prediction) {
    std::cout << "\nSi hubiera el doble de registros, las comparaciones serian:\n"
              << "1. Aproximadamente iguales\n"
              << "2. Aproximadamente el doble\n"
              << "3. Un poco mas del doble\n"
              << "4. Aproximadamente cuatro veces\n";
    std::string line;
    while (true) {
        std::cout << "Tu prediccion: ";
        if (!std::getline(std::cin, line)) return false;
        std::istringstream input(line);
        if (input >> prediction) {
            input >> std::ws;
            if (input.eof() && prediction >= 1 && prediction <= 4) return true;
        }
        std::cout << "Prediccion invalida. Elige del 1 al 4.\n";
    }
}

// IA (resumen): "Comparar prediccion y mediciones". Modificada: el desempate debe reconocer cuatro veces cuando n=2.
inline int clasificarCrecimiento(std::size_t n, double factor) {
    double reference = 2.0 * std::log2(2.0 * static_cast<double>(n)) /
                       std::log2(static_cast<double>(n));
    const double references[] = {1.0, 2.0, reference, 4.0};
    int best = 0;
    for (int i = 1; i < 4; ++i) {
        if (std::abs(factor - references[i]) <= std::abs(factor - references[best])) best = i;
    }
    return best + 1;
}

inline bool ordenarLogs(const std::vector<Registro>& records, bool ascending,
                        const std::filesystem::path& directory) {
    int prediction;
    if (!pedirPrediccion(prediction)) return false;
    ResultadoOrdenamiento result = heapSortMedido(records, ascending);
    std::string filename = ascending ? "output608-2.out" : "output608-1.out";
    std::filesystem::path path = directory / filename;
    std::ofstream output(path);
    if (!output) {
        std::cout << "No se pudo crear el archivo: " << path.string() << '\n';
        return true;
    }
    for (const Registro& record : result.records) output << record.toString() << '\n';
    output.close();
    if (!output) {
        std::cout << "No se pudo completar la escritura de " << filename << '\n';
        return true;
    }
    std::cout << "\n===== RESULTADO DEL ORDENAMIENTO =====\n"
              << "Orden: " << (ascending ? "menor a mayor (MinHeap)" : "mayor a menor (MaxHeap)") << '\n'
              << "Registros: " << result.records.size() << '\n'
              << std::fixed << std::setprecision(3)
              << "Tiempo: " << result.milliseconds << " ms\n"
              << "Comparaciones: " << result.comparisons << '\n'
              << "Altura del heap (niveles): " << result.height << '\n'
              << "Prediccion: " << textoPrediccion(prediction) << '\n';
    if (records.size() > 1 && result.comparisons > 0) {
        ResultadoOrdenamiento doubled = heapSortMedido(records, ascending, 2);
        double factor = static_cast<double>(doubled.comparisons) /
                        static_cast<double>(result.comparisons);
        int observed = clasificarCrecimiento(records.size(), factor);
        std::cout << "Comparaciones con 2n (bitacora repetida): " << doubled.comparisons << '\n'
                  << "Factor observado C(2n)/C(n): " << factor << '\n'
                  << "Crecimiento observado: " << textoPrediccion(observed) << '\n'
                  << "Coincidio con la prediccion: " << (prediction == observed ? "Si" : "No") << '\n';
    } else std::cout << "Prediccion no evaluable: se requieren al menos 2 registros.\n";
    std::cout << "Archivo generado: " << path.string() << "\nPrimeros 5 renglones:\n";
    for (std::size_t i = 0; i < result.records.size() && i < 5; ++i) {
        std::cout << result.records[i].toString() << '\n';
    }
    return true;
}

#endif
