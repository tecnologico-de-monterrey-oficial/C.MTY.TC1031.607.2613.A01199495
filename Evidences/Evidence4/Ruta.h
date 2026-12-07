//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//

#ifndef C_MTY_TC1031_607_2613_A01199495_RUTA_H
#define C_MTY_TC1031_607_2613_A01199495_RUTA_H
#include <cstddef>
#include <iomanip>
#include <sstream>
#include <string>

namespace evidencia4 {

    struct DatosMedio {
        bool existe = false;
        long long minutos = 0;
        long long km = 0;
    };

    struct Ruta {
        std::string origen;
        std::string destino;
        DatosMedio tren;
        DatosMedio carro;
    };

    struct Arista {
        std::size_t destino;
        DatosMedio tren;
        DatosMedio carro;
    };

    inline std::string formatoTiempo(long long minutos) {
        std::ostringstream texto;

        texto << minutos / 60
              << ':'
              << std::setfill('0')
              << std::setw(2)
              << minutos % 60;

        return texto.str();
    }

}
#endif //C_MTY_TC1031_607_2613_A01199495_RUTA_H
