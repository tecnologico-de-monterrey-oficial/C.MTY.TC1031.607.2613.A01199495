//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_NORMALIZACION_H
#define C_MTY_TC1031_607_2613_A01199495_NORMALIZACION_H
#include <cstdint>
#include <stdexcept>
#include <string>

namespace evidencia4 {

inline std::string recortar(const std::string& texto) {
    const auto primero = texto.find_first_not_of(" \t\r\n");

    if (primero == std::string::npos) return "";

    return texto.substr(
        primero,
        texto.find_last_not_of(" \t\r\n") - primero + 1
    );
}

// Lee un punto de codigo UTF-8 completo.
inline std::uint32_t leerUtf8(
    const std::string& texto,
    std::size_t& i
) {
    const auto primero = static_cast<unsigned char>(texto.at(i++));

    if (primero < 0x80) return primero;

    int restantes = 0;
    std::uint32_t codigo = 0;
    std::uint32_t minimo = 0;

    if (primero >= 0xC2 && primero <= 0xDF) {
        restantes = 1;
        codigo = primero & 0x1F;
        minimo = 0x80;
    } else if (primero >= 0xE0 && primero <= 0xEF) {
        restantes = 2;
        codigo = primero & 0x0F;
        minimo = 0x800;
    } else if (primero >= 0xF0 && primero <= 0xF4) {
        restantes = 3;
        codigo = primero & 0x07;
        minimo = 0x10000;
    } else {
        throw std::invalid_argument("nombre con UTF-8 invalido");
    }

    for (int j = 0; j < restantes; ++j) {
        if (i == texto.size()) {
            throw std::invalid_argument("nombre con UTF-8 incompleto");
        }

        const auto siguiente = static_cast<unsigned char>(texto[i++]);

        if ((siguiente & 0xC0) != 0x80) {
            throw std::invalid_argument("nombre con UTF-8 invalido");
        }

        codigo = (codigo << 6) | (siguiente & 0x3F);
    }

    if (
        codigo < minimo ||
        codigo > 0x10FFFF ||
        (codigo >= 0xD800 && codigo <= 0xDFFF)
    ) {
        throw std::invalid_argument("nombre con UTF-8 invalido");
    }

    return codigo;
}

inline std::string normalizarNombre(const std::string& nombre) {
    const std::string texto = recortar(nombre);
    std::string clave;

    for (std::size_t i = 0; i < texto.size();) {
        const auto inicio = i;
        const auto c = leerUtf8(texto, i);

        // Acepta tambien vocal seguida de acento combinante.
        if (c >= 0x0300 && c <= 0x036F) continue;

        if (c < 0x20 || c == 0x7F) {
            throw std::invalid_argument("nombre con caracter de control");
        }

        if (c >= 'A' && c <= 'Z') {
            clave += static_cast<char>(c - 'A' + 'a');
        } else if (c < 0x80) {
            clave += static_cast<char>(c);
        } else if (
            (c >= 0xC0 && c <= 0xC5) ||
            (c >= 0xE0 && c <= 0xE5)
        ) {
            clave += 'a';
        } else if (c == 0xC7 || c == 0xE7) {
            clave += 'c';
        } else if (
            (c >= 0xC8 && c <= 0xCB) ||
            (c >= 0xE8 && c <= 0xEB)
        ) {
            clave += 'e';
        } else if (
            (c >= 0xCC && c <= 0xCF) ||
            (c >= 0xEC && c <= 0xEF)
        ) {
            clave += 'i';
        } else if (c == 0xD1 || c == 0xF1) {
            clave += 'n';
        } else if (
            (c >= 0xD2 && c <= 0xD6) ||
            (c >= 0xF2 && c <= 0xF6) ||
            c == 0xD8 ||
            c == 0xF8
        ) {
            clave += 'o';
        } else if (
            (c >= 0xD9 && c <= 0xDC) ||
            (c >= 0xF9 && c <= 0xFC)
        ) {
            clave += 'u';
        } else if (
            c == 0xDD ||
            c == 0xFD ||
            c == 0xFF ||
            c == 0x178
        ) {
            clave += 'y';
        } else {
            clave.append(texto, inicio, i - inicio);
        }
    }

    return clave;
}

}
#endif //C_MTY_TC1031_607_2613_A01199495_NORMALIZACION_H
