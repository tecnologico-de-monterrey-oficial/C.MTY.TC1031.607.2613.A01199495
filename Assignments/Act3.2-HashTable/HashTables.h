#pragma once
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

inline bool matriculaValida(const std::string& k) {
    return k.size() == 9 && k[0] == 'A' &&
        std::all_of(k.begin() + 1, k.end(), [](char c) { return c >= '0' && c <= '9'; });
}
enum class FuncionHash { Modulo, Polinomial, Propia };
inline std::size_t hashMatricula(const std::string& k, std::size_t m, FuncionHash f) {
    if (!m || !matriculaValida(k)) throw std::invalid_argument("Matricula o capacidad invalida");
    std::uint64_t numero = std::stoull(k.substr(1));
    if (f == FuncionHash::Modulo) return numero % m;
    if (f == FuncionHash::Polinomial) {
        std::uint64_t h = 0;
        for (unsigned char c : k) h = (h * 31 + c) % m;
        return h;
    }
    // Mezcla propuesta: incorpora todos los digitos y dispersa los bits
    // altos/bajos antes del modulo. Overflow unsigned definido modulo 2^64.
    std::uint64_t x = numero * 2654435761ULL;
    x ^= x >> 16;
    x *= 2246822519ULL;
    x ^= x >> 13;
    return x % m;
}
struct Resultado {
    bool exito;
    std::size_t casilla;
    std::size_t costo;
};
struct Estadisticas {
    std::size_t n = 0, m = 0, vacias = 0, colisiones = 0;
    std::size_t listaMax = 0, bloqueMax = 0, borradas = 0;
    double promedio = 0;
};
inline void imprimirEstadisticas(std::ostream& out, const Estadisticas& e) {
    out << "n=" << e.n << " m=" << e.m << " alfa=" << std::fixed << std::setprecision(4)
        << static_cast<double>(e.n) / e.m << " vacias=" << e.vacias
        << " colisiones=" << e.colisiones << " lista_max=" << e.listaMax
        << " bloque_max=" << e.bloqueMax << " borradas=" << e.borradas
        << " promedio_exitoso=" << e.promedio << '\n';
}

class TablaEncadenamiento {
    std::vector<std::list<std::string>> tabla;
    FuncionHash funcion;
    std::size_t h(const std::string& k) const { return hashMatricula(k, tabla.size(), funcion); }
public:
    explicit TablaEncadenamiento(std::size_t m = 31, FuncionHash f = FuncionHash::Modulo)
        : tabla(m), funcion(f) {
        if (!m) throw std::invalid_argument("m debe ser positivo");
    }
    Resultado buscar(const std::string& k) const {
        auto pos = h(k);
        std::size_t costo = 0;
        for (const auto& value : tabla[pos]) {
            ++costo;
            if (value == k) return {true, pos, costo};
        }
        return {false, pos, costo};
    }
    Resultado insertar(const std::string& k) {
        auto r = buscar(k);
        if (r.exito) return {false, r.casilla, r.costo};
        tabla[r.casilla].push_back(k);
        return {true, r.casilla, r.costo};
    }
    Resultado eliminar(const std::string& k) {
        auto pos = h(k);
        std::size_t costo = 0;
        for (auto it = tabla[pos].begin(); it != tabla[pos].end(); ++it) {
            ++costo;
            if (*it == k) { tabla[pos].erase(it); return {true, pos, costo}; }
        }
        return {false, pos, costo};
    }
    void imprimir(std::ostream& out) const {
        for (std::size_t i = 0; i < tabla.size(); ++i) {
            out << '[' << i << "] ";
            if (tabla[i].empty()) out << '-';
            bool first = true;
            for (const auto& k : tabla[i]) {
                if (!first) out << " -> ";
                out << k; first = false;
            }
            out << '\n';
        }
    }
    Estadisticas estadisticas() const {
        Estadisticas e; e.m = tabla.size();
        double total = 0;
        for (const auto& row : tabla) {
            e.n += row.size();
            e.vacias += row.empty();
            e.listaMax = std::max(e.listaMax, row.size());
            if (!row.empty()) e.colisiones += row.size() - 1;
            for (const auto& k : row) total += buscar(k).costo;
        }
        e.promedio = e.n ? total / e.n : 0;
        return e;
    }
    void rehash(std::size_t nuevoM) {
        TablaEncadenamiento nueva(nuevoM, funcion);
        for (const auto& row : tabla) for (const auto& k : row) nueva.insertar(k);
        tabla.swap(nueva.tabla);
    }
};

enum class Estado { VACIA, OCUPADA, BORRADA };
struct Casilla { std::string matricula; Estado estado = Estado::VACIA; };
class TablaSondeoLineal {
    std::vector<Casilla> tabla;
    FuncionHash funcion;
    bool lapidas;
    std::size_t h(const std::string& k) const { return hashMatricula(k, tabla.size(), funcion); }
public:
    explicit TablaSondeoLineal(std::size_t m = 31, FuncionHash f = FuncionHash::Modulo,
                               bool usarLapidas = true)
        : tabla(m), funcion(f), lapidas(usarLapidas) {
        if (!m) throw std::invalid_argument("m debe ser positivo");
    }
    Resultado buscar(const std::string& k) const {
        const auto inicio = h(k), m = tabla.size();
        for (std::size_t paso = 0; paso < m; ++paso) {
            auto i = (inicio + paso) % m;
            if (tabla[i].estado == Estado::VACIA) return {false, m, paso + 1};
            if (tabla[i].estado == Estado::OCUPADA && tabla[i].matricula == k)
                return {true, i, paso + 1};
        }
        return {false, m, m};
    }
    Resultado insertar(const std::string& k) {
        const auto inicio = h(k), m = tabla.size();
        auto primeraBorrada = m;
        for (std::size_t paso = 0; paso < m; ++paso) {
            auto i = (inicio + paso) % m;
            if (tabla[i].estado == Estado::OCUPADA && tabla[i].matricula == k)
                return {false, i, paso + 1};
            if (tabla[i].estado == Estado::BORRADA && primeraBorrada == m) primeraBorrada = i;
            if (tabla[i].estado == Estado::VACIA) {
                auto destino = primeraBorrada == m ? i : primeraBorrada;
                tabla[destino] = {k, Estado::OCUPADA};
                return {true, destino, paso + 1};
            }
        }
        // Si no hay VACIA, una vuelta completa tambien descarta duplicados.
        if (primeraBorrada != m) {
            tabla[primeraBorrada] = {k, Estado::OCUPADA};
            return {true, primeraBorrada, m};
        }
        return {false, m, m}; // Tabla llena, sin modificarla.
    }
    Resultado eliminar(const std::string& k) {
        auto r = buscar(k);
        if (r.exito) tabla[r.casilla] = {"", lapidas ? Estado::BORRADA : Estado::VACIA};
        return r;
    }
    void imprimir(std::ostream& out) const {
        for (std::size_t i = 0; i < tabla.size(); ++i) {
            out << '[' << i << "] ";
            if (tabla[i].estado == Estado::VACIA) out << "VACIA";
            else if (tabla[i].estado == Estado::BORRADA) out << "BORRADA";
            else out << tabla[i].matricula << " (h=" << h(tabla[i].matricula) << ')';
            out << '\n';
        }
    }
    Estadisticas estadisticas() const {
        Estadisticas e; e.m = tabla.size();
        std::vector<std::size_t> origenes(e.m, 0);
        double total = 0;
        for (const auto& c : tabla) {
            if (c.estado == Estado::VACIA) ++e.vacias;
            else if (c.estado == Estado::BORRADA) ++e.borradas;
            else { ++e.n; ++origenes[h(c.matricula)]; total += buscar(c.matricula).costo; }
        }
        for (auto n : origenes) if (n) e.colisiones += n - 1;
        // Dos vueltas detectan bloques que cruzan m-1 -> 0; maximo m.
        std::size_t longitud = 0;
        for (std::size_t i = 0; i < 2 * e.m; ++i) {
            longitud = tabla[i % e.m].estado == Estado::VACIA ? 0 : longitud + 1;
            e.bloqueMax = std::max(e.bloqueMax, std::min(longitud, e.m));
        }
        e.promedio = e.n ? total / e.n : 0;
        return e;
    }
    void rehash(std::size_t nuevoM) {
        if (nuevoM < estadisticas().n) throw std::invalid_argument("Capacidad menor que n");
        TablaSondeoLineal nueva(nuevoM, funcion, lapidas);
        for (const auto& c : tabla) if (c.estado == Estado::OCUPADA) nueva.insertar(c.matricula);
        tabla.swap(nueva.tabla);
    }
};
