//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_EXPERIMENTOHASH_H
#define C_MTY_TC1031_607_2613_A01199495_EXPERIMENTOHASH_H

#include "Salidas.h"
#include <cstddef>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace evidencia4 {

struct ResultadoExperimentoHash {
    EstadisticasHash polinomial;
    EstadisticasHash primerCaracter;
};

inline double medirBusquedasExitosas(
    const TablaCiudades& tabla,
    const GrafoCiudades& grafo
) {
    double comparaciones = 0;

    for (std::size_t i = 0; i < grafo.cantidadCiudades(); ++i) {
        const auto busqueda = tabla.buscar(grafo.ciudad(i).clave);

        if (!busqueda.encontrada || busqueda.indice != i) {
            throw std::logic_error(
                "El experimento perdio una ciudad o su indice"
            );
        }

        comparaciones +=
            static_cast<double>(busqueda.comparaciones);
    }

    if (grafo.cantidadCiudades() == 0) return 0;

    return comparaciones /
           static_cast<double>(grafo.cantidadCiudades());
}

// IA (resumen): "Reutiliza mi tabla hash". Aceptada: mismo orden y rehash; solo cambia la funcion para comparar justamente.
inline ResultadoExperimentoHash compararFuncionesHash(
    const GrafoCiudades& grafo
) {
    TablaCiudades polinomial(FuncionHash::Polinomial);
    TablaCiudades primerCaracter(FuncionHash::PrimerCaracter);

    for (std::size_t i = 0; i < grafo.cantidadCiudades(); ++i) {
        const auto& clave = grafo.ciudad(i).clave;

        polinomial.insertar(clave, i);
        primerCaracter.insertar(clave, i);
    }

    ResultadoExperimentoHash resultado;

    resultado.polinomial = polinomial.estadisticas();
    resultado.primerCaracter = primerCaracter.estadisticas();

    resultado.polinomial.promedioExitoso =
        medirBusquedasExitosas(polinomial, grafo);

    resultado.primerCaracter.promedioExitoso =
        medirBusquedasExitosas(primerCaracter, grafo);

    return resultado;
}

inline std::string textoExperimentoHash(
    const ResultadoExperimentoHash& resultado
) {
    const auto& p = resultado.polinomial;
    const auto& c = resultado.primerCaracter;

    std::ostringstream salida;

    salida
        << std::left
        << std::setw(28) << "Dato"
        << std::setw(18) << "Polinomial"
        << "Primer caracter\n"

        << std::setw(28) << "Ciudades (n)"
        << std::setw(18) << p.n
        << c.n << '\n'

        << std::setw(28) << "Capacidad final (m)"
        << std::setw(18) << p.m
        << c.m << '\n'

        << std::fixed << std::setprecision(4)

        << std::setw(28) << "Factor de carga (alfa)"
        << std::setw(18) << p.alfa
        << c.alfa << '\n'

        << std::setw(28) << "Casillas vacias"
        << std::setw(18) << p.vacias
        << c.vacias << '\n'

        << std::setw(28) << "Lista mas larga"
        << std::setw(18) << p.listaMax
        << c.listaMax << '\n'

        << std::setw(28) << "Rehashes"
        << std::setw(18) << p.rehashes
        << c.rehashes << '\n'

        << std::setw(28) << "Comparaciones promedio"
        << std::setw(18) << p.promedioExitoso
        << c.promedioExitoso << '\n';

    return salida.str();
}

inline bool pedirPrediccionLista(
    std::istream& entrada,
    std::ostream& salida,
    const std::string& funcion,
    std::size_t ciudades,
    std::size_t& prediccion
) {
    std::string linea;

    while (true) {
        salida
            << "Antes del experimento, cuantos elementos crees "
            << "que tendra la lista mas larga\n"
            << "con " << funcion
            << "? (1 a " << ciudades << "): ";

        if (!std::getline(entrada, linea)) return false;

        std::istringstream numero(linea);
        long long valor = 0;

        if (numero >> valor) {
            numero >> std::ws;

            if (
                numero.eof() &&
                valor >= 1 &&
                static_cast<std::size_t>(valor) <= ciudades
            ) {
                prediccion = static_cast<std::size_t>(valor);
                return true;
            }
        }

        salida << "Escribe un entero dentro del rango.\n";
    }
}

inline bool ejecutarExperimentoHash(
    const GrafoCiudades& grafo,
    std::istream& entrada,
    std::ostream& salida
) {
    if (grafo.cantidadCiudades() == 0) {
        salida << "No hay ciudades validas para el experimento.\n";
        return true;
    }

    std::size_t prediccionPolinomial = 0;
    std::size_t prediccionPrimerCaracter = 0;

    if (
        !pedirPrediccionLista(
            entrada,
            salida,
            "Horner base 31",
            grafo.cantidadCiudades(),
            prediccionPolinomial
        ) ||
        !pedirPrediccionLista(
            entrada,
            salida,
            "el primer caracter",
            grafo.cantidadCiudades(),
            prediccionPrimerCaracter
        )
    ) {
        return false;
    }

    const auto resultado = compararFuncionesHash(grafo);

    std::ostringstream reporte;

    reporte
        << "Experimento B.3 - Funciones hash\n"
        << "Mismas ciudades, mismo orden de insercion y mismo rehash.\n"
        << "Inicio m=11; rehash al primer primo >= 2m cuando alfa > 0.75.\n\n"
        << textoExperimentoHash(resultado)
        << '\n'

        << "Polinomial: prediccion=" << prediccionPolinomial
        << " | lista real=" << resultado.polinomial.listaMax
        << " | coincide="
        << (prediccionPolinomial == resultado.polinomial.listaMax
            ? "si" : "no")
        << '\n'

        << "Primer caracter: prediccion="
        << prediccionPrimerCaracter
        << " | lista real=" << resultado.primerCaracter.listaMax
        << " | coincide="
        << (prediccionPrimerCaracter == resultado.primerCaracter.listaMax
            ? "si" : "no")
        << '\n'

        << "\nEl promedio se midio buscando cada ciudad una vez en cada tabla.\n"
        << "Solo se cuentan comparaciones de claves dentro de las cadenas.\n"
        << "Con el primer caracter, las ciudades con la misma inicial siempre colisionan.\n"
        << "El rehash cambia la capacidad, pero esas ciudades siguen juntas.\n"
        << "Horner utiliza todos los caracteres de la clave normalizada.\n";

    guardarSalida("experimento-hash.txt", reporte.str());

    salida
        << '\n'
        << reporte.str()
        << "Reporte generado: experimento-hash.txt\n";

    return true;
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_EXPERIMENTOHASH_H
