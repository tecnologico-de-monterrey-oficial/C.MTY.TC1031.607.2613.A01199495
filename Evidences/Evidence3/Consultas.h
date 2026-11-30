#ifndef EVIDENCE3_CONSULTAS_H
#define EVIDENCE3_CONSULTAS_H

#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "../../Assignments/Act2.7-Heap/Heap.h"
#include "LectorJSON.h"

struct ConteoIP {
    std::uint32_t ip;
    std::size_t count;
};

struct PrioridadConteo {
    bool operator()(const ConteoIP& a, const ConteoIP& b) const {
        if (a.count != b.count) return a.count < b.count;
        return a.ip > b.ip;
    }
};

struct ResultadoTop {
    std::vector<ConteoIP> top;
    std::size_t ties = 0;
};

inline ResultadoTop obtenerTop10(const BST<std::uint32_t>& ips) {
    Heap<ConteoIP, PrioridadConteo> heap;
    ips.inorder([&](std::uint32_t ip, std::size_t count) { heap.push({ip, count}); });
    ResultadoTop result;
    while (!heap.empty() && result.top.size() < 10) result.top.push_back(heap.pop());
    if (result.top.size() == 10) {
        std::size_t cutoff = result.top.back().count;
        while (!heap.empty() && heap.top().count == cutoff) {
            ++result.ties;
            heap.pop();
        }
    }
    return result;
}

inline void mostrarTop10(const BST<std::uint32_t>& ips) {
    ResultadoTop result = obtenerTop10(ips);
    std::cout << "\n===== TOP 10 DE IPS =====\n";
    if (result.top.empty()) { std::cout << "No hay registros disponibles.\n"; return; }
    std::cout << std::left << std::setw(7) << "Lugar" << std::setw(19) << "IP" << "Registros\n";
    for (std::size_t i = 0; i < result.top.size(); ++i) {
        std::cout << std::setw(7) << i + 1 << std::setw(19) << textoIP(result.top[i].ip)
                  << result.top[i].count << '\n';
    }
    if (result.ties > 0) {
        std::cout << "Hay " << result.ties << (result.ties == 1 ? " IP adicional" : " IPs adicionales")
                  << " con " << result.top.back().count << " registros fuera del top 10.\n";
    }
    std::cout << std::right;
}

inline bool buscarIP(const BST<std::uint32_t>& ips, int height) {
    std::string text;
    std::uint32_t ip = 0;
    while (true) {
        std::cout << "IP a buscar: ";
        if (!std::getline(std::cin, text)) return false;
        text = recortar(text);
        if (convertirIP(text, ip)) break;
        std::cout << "IP invalida. Usa cuatro octetos entre 0 y 255.\n";
    }
    auto result = ips.search(ip);
    if (result.count == 0) std::cout << "No hay registros para la IP " << textoIP(ip) << ".\n";
    else std::cout << "La IP " << textoIP(ip) << " aparece " << result.count << " veces.\n";
    int reference = ips.empty() ? 0 : static_cast<int>(std::ceil(std::log2(static_cast<double>(ips.size()))));
    std::cout << "Comparaciones de busqueda: " << result.comparisons << '\n'
              << "IPs distintas: " << ips.size() << '\n'
              << "Altura del BST (niveles): " << height << '\n'
              << "Referencia ceil(log2 n): " << reference << '\n'
              << "Diferencia altura - referencia: " << height - reference << '\n';
    return true;
}

#endif
