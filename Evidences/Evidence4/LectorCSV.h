//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_LECTORCSB_H
#define C_MTY_TC1031_607_2613_A01199495_LECTORCSB_H
#include "GrafoCiudades.h"
#include <fstream>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace evidencia4 {

struct ErrorCarga {
    std::size_t linea;
    std::string motivo;
};

struct ResultadoCarga {
    GrafoCiudades grafo;
    std::vector<Ruta> rutas;
    std::vector<ErrorCarga> errores;
    std::size_t leidos = 0;
};

inline std::vector<std::string> separarCampos(
    const std::string& linea
) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;

    while (true) {
        const auto coma = linea.find(',', inicio);

        campos.push_back(
            recortar(
                linea.substr(
                    inicio,
                    coma == std::string::npos ? coma : coma - inicio
                )
            )
        );

        if (coma == std::string::npos) break;

        inicio = coma + 1;
    }

    return campos;
}

inline bool enteroNoNegativo(
    const std::string& texto,
    long long& valor
) {
    if (texto.empty()) return false;

    long long numero = 0;

    for (char c : texto) {
        if (c < '0' || c > '9') return false;

        const auto digito = c - '0';

        if (
            numero >
            (std::numeric_limits<long long>::max() - digito) / 10
        ) {
            return false;
        }

        numero = 10 * numero + digito;
    }

    valor = numero;
    return true;
}

inline bool convertirTiempo(
    const std::string& texto,
    long long& minutos
) {
    const auto dosPuntos = texto.find(':');

    if (
        dosPuntos == std::string::npos ||
        dosPuntos == 0 ||
        texto.size() - dosPuntos != 3
    ) {
        return false;
    }

    long long horas = 0;
    long long resto = 0;

    if (
        !enteroNoNegativo(texto.substr(0, dosPuntos), horas) ||
        !enteroNoNegativo(texto.substr(dosPuntos + 1), resto) ||
        resto > 59
    ) {
        return false;
    }

    if (
        horas >
        (std::numeric_limits<long long>::max() - resto) / 60
    ) {
        return false;
    }

    minutos = 60 * horas + resto;
    return true;
}

inline bool validarMedio(
    const std::string& tiempo,
    const std::string& distancia,
    const std::string& nombre,
    DatosMedio& medio,
    std::string& motivo
) {
    medio = {};

    if (tiempo.empty() && distancia.empty()) {
        return true;
    }

    if (tiempo.empty() || distancia.empty()) {
        motivo = nombre +
            ": datos incompletos (se requieren tiempo y distancia)";
        return false;
    }

    if (!convertirTiempo(tiempo, medio.minutos)) {
        motivo = nombre +
            ": tiempo invalido (usa h:mm con minutos de 00 a 59)";
        return false;
    }

    if (
        !enteroNoNegativo(distancia, medio.km) ||
        medio.km == 0
    ) {
        motivo = nombre +
            ": distancia invalida (debe ser entero positivo)";
        return false;
    }

    medio.existe = true;
    return true;
}

inline bool validarRuta(
    const std::vector<std::string>& campos,
    Ruta& ruta,
    std::string& motivo
) {
    if (campos.size() != 6) {
        motivo =
            "se esperaban 6 campos; se encontraron " +
            std::to_string(campos.size());

        return false;
    }

    ruta = {};
    ruta.origen = campos[0];
    ruta.destino = campos[1];

    std::string origen;
    std::string destino;

    try {
        origen = normalizarNombre(ruta.origen);
        destino = normalizarNombre(ruta.destino);
    } catch (const std::invalid_argument& error) {
        motivo = error.what();
        return false;
    }

    if (origen.empty() || destino.empty()) {
        motivo = "ciudad de origen o destino vacia";
        return false;
    }

    if (origen == destino) {
        motivo = "origen y destino son la misma ciudad";
        return false;
    }

    if (
        !validarMedio(
            campos[2], campos[3], "tren", ruta.tren, motivo
        ) ||
        !validarMedio(
            campos[4], campos[5], "carro", ruta.carro, motivo
        )
    ) {
        return false;
    }

    if (!ruta.tren.existe && !ruta.carro.existe) {
        motivo = "no hay datos de tren ni de carro";
        return false;
    }

    return true;
}

inline ResultadoCarga cargarCSV(std::istream& entrada) {
    ResultadoCarga resultado;
    std::string linea;

    if (!std::getline(entrada, linea)) {
        throw std::runtime_error(
            "El CSV esta vacio o no se puede leer"
        );
    }

    // El encabezado es la linea 1.
    std::size_t numeroLinea = 1;

    while (std::getline(entrada, linea)) {
        ++numeroLinea;
        ++resultado.leidos;

        Ruta ruta;
        std::string motivo;

        if (!validarRuta(separarCampos(linea), ruta, motivo)) {
            resultado.errores.push_back({
                numeroLinea,
                motivo
            });
        } else if (!resultado.grafo.agregarRuta(ruta)) {
            resultado.errores.push_back({
                numeroLinea,
                "conexion dirigida duplicada (se conserva la primera)"
            });
        } else {
            resultado.rutas.push_back(ruta);
        }
    }

    if (entrada.bad()) {
        throw std::runtime_error("Error de lectura del CSV");
    }

    return resultado;
}

inline ResultadoCarga cargarArchivoCSV(
    const std::string& archivo
) {
    std::ifstream entrada(archivo);

    if (!entrada) {
        throw std::runtime_error(
            "No se pudo abrir el archivo: " + archivo
        );
    }

    return cargarCSV(entrada);
}

inline void imprimirCarga(
    std::ostream& salida,
    const ResultadoCarga& resultado
) {
    for (const auto& error : resultado.errores) {
        salida << "Linea " << error.linea
               << " descartada: " << error.motivo
               << '\n';
    }

    salida << "\nResumen de carga (sin encabezado)\n"
           << "Renglones leidos: " << resultado.leidos << '\n'
           << "Validos: " << resultado.rutas.size() << '\n'
           << "Descartados: " << resultado.errores.size() << '\n'
           << "Ciudades: "
           << resultado.grafo.cantidadCiudades()
           << '\n';

    imprimirEstadisticas(
        salida,
        resultado.grafo.estadisticasHash()
    );
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_LECTORCSB_H
