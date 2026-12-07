//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_TABLACIUDADES_H
#define C_MTY_TC1031_607_2613_A01199495_TABLACIUDADES_H
#include <cstddef>
#include <iomanip>
#include <list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace evidencia4 {
    enum class FuncionHash {
        Polinomial,
        PrimerCaracter
    };

    struct BusquedaCiudad {
        bool encontrada = false;
        std::size_t indice = 0;
        std::size_t comparaciones = 0;
    };

    struct EstadisticasHash {
        std::size_t m = 0;
        std::size_t n = 0;
        std::size_t vacias = 0;
        std::size_t listaMax = 0;
        std::size_t rehashes = 0;

        double alfa = 0;
        double promedioExitoso = 0;
    };

    // Adaptacion de Assignments/Act3.2-HashTable/HashTables.h.
    // Conserva el encadenamiento, Horner y la reinsercion.
    // Ahora guarda nombre normalizado -> indice del vertice.
    class TablaCiudades {
    private:
        struct Entrada {
            std::string clave;
            std::size_t indice;
        };

        std::vector<std::list<Entrada>> tabla;
        FuncionHash funcion;

        std::size_t elementos = 0;
        std::size_t cambios = 0;

        static bool esPrimo(std::size_t n) {
            if (n < 2) return false;

            for (std::size_t d = 2; d <= n / d; ++d) {
                if (n % d == 0) return false;
            }

            return true;
        }

        std::size_t hash(
            const std::string& clave,
            std::size_t m
        ) const {
            if (funcion == FuncionHash::PrimerCaracter) {
                return static_cast<unsigned char>(clave[0]) % m;
            }

            std::size_t h = 0;

            for (char c : clave) {
                h = (31 * h + static_cast<unsigned char>(c)) % m;
            }

            return h;
        }

        void rehash() {
            std::size_t nuevoM = 2 * tabla.size();

            while (!esPrimo(nuevoM)) ++nuevoM;

            std::vector<std::list<Entrada>> nueva(nuevoM);

            for (const auto& lista : tabla) {
                for (const auto& entrada : lista) {
                    nueva[hash(entrada.clave, nuevoM)].push_back(entrada);
                }
            }

            tabla.swap(nueva);
            ++cambios;
        }

    public:
        explicit TablaCiudades(
            FuncionHash f = FuncionHash::Polinomial
        ) : tabla(11), funcion(f) {}

        // Recibe una clave previamente normalizada.
        BusquedaCiudad buscar(const std::string& clave) const {
            if (clave.empty()) return {};

            BusquedaCiudad resultado;

            for (const auto& entrada : tabla[hash(clave, tabla.size())]) {
                ++resultado.comparaciones;

                if (entrada.clave == clave) {
                    resultado.encontrada = true;
                    resultado.indice = entrada.indice;
                    return resultado;
                }
            }

            return resultado;
        }

        bool insertar(
            const std::string& clave,
            std::size_t indice
        ) {
            if (clave.empty()) {
                throw std::invalid_argument("La clave no puede estar vacia");
            }

            // Conserva el indice de la primera insercion.
            if (buscar(clave).encontrada) return false;

            tabla[hash(clave, tabla.size())].push_back({clave, indice});
            ++elementos;

            const double alfa =
                static_cast<double>(elementos) /
                static_cast<double>(tabla.size());

            if (alfa > 0.75) rehash();

            return true;
        }

        EstadisticasHash estadisticas() const {
            EstadisticasHash e;

            e.m = tabla.size();
            e.n = elementos;
            e.rehashes = cambios;

            e.alfa =
                static_cast<double>(elementos) /
                static_cast<double>(e.m);

            double total = 0;

            for (const auto& lista : tabla) {
                const auto longitud = lista.size();

                if (longitud == 0) ++e.vacias;
                if (longitud > e.listaMax) e.listaMax = longitud;

                // Una cadena de longitud L requiere 1 + 2 + ... + L
                // comparaciones para buscar todas sus claves.
                total +=
                    static_cast<double>(longitud) *
                    static_cast<double>(longitud + 1) / 2;
            }

            e.promedioExitoso = elementos
                ? total / static_cast<double>(elementos)
                : 0;

            return e;
        }
    };

    inline void imprimirEstadisticas(
        std::ostream& salida,
        const EstadisticasHash& e
    ) {
        const auto flags = salida.flags();
        const auto precision = salida.precision();

        salida << std::fixed << std::setprecision(4)
               << "Hash: m=" << e.m
               << " n=" << e.n
               << " alfa=" << e.alfa
               << " vacias=" << e.vacias
               << " lista_max=" << e.listaMax
               << " rehashes=" << e.rehashes
               << " promedio_exitoso=" << e.promedioExitoso
               << '\n';

        salida.flags(flags);
        salida.precision(precision);
    }
}
#endif //C_MTY_TC1031_607_2613_A01199495_TABLACIUDADES_H
