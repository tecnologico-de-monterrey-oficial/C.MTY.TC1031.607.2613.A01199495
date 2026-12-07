//
// Created by Diego Villanueva Fernandez on 06/12/26.
// Matricula: A01199495
//
#include "LectorCSV.h"
#include "../../Assignments/Act2.7-Heap/Heap.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace evidencia4;

void verificar(bool condicion, const std::string& mensaje) {
    if (!condicion) throw std::runtime_error(mensaje);
}

template <typename Funcion>
void debeLanzar(Funcion funcion, const std::string& mensaje) {
    bool lanzo = false;

    try {
        funcion();
    } catch (const std::exception&) {
        lanzo = true;
    }

    verificar(lanzo, mensaje);
}

void probarNormalizacion() {
    verificar(
        normalizarNombre("  MÁLAGA  ") == "malaga",
        "Mayusculas y acentos"
    );

    verificar(
        normalizarNombre("ÖSTERSUND") == "ostersund",
        "Dieresis"
    );

    verificar(
        normalizarNombre("Höfn") == "hofn",
        "Nombre islandes"
    );

    verificar(
        normalizarNombre("SANTIAGO DE COMPOSTELA") ==
            "santiago de compostela",
        "Espacios internos"
    );

    verificar(
        normalizarNombre("Ma\xCC\x81laga") == "malaga",
        "Acento combinante"
    );

    verificar(normalizarNombre(" ") == "", "Entrada vacia");

    debeLanzar(
        [] {
            normalizarNombre(
                std::string(1, static_cast<char>(0xC3))
            );
        },
        "UTF-8 incompleto"
    );

    debeLanzar(
        [] { normalizarNombre("A\tB"); },
        "Caracter de control"
    );

    std::cout
        << "[OK] Normalizacion: acentos, mayusculas, espacios y UTF-8\n";
}

void probarHash() {
    TablaCiudades tabla;

    verificar(
        tabla.estadisticas().m == 11,
        "Capacidad inicial 11"
    );

    // 'a' y 'l' colisionan: 97 % 11 = 108 % 11 = 9.
    tabla.insertar("a", 10);
    tabla.insertar("l", 20);

    verificar(
        tabla.buscar("l").comparaciones == 2,
        "Cadena y costo de busqueda"
    );

    verificar(
        tabla.buscar("l").indice == 20,
        "Valor ciudad -> indice"
    );

    verificar(
        tabla.buscar("w").comparaciones == 2 &&
        !tabla.buscar("w").encontrada,
        "Busqueda fallida en cadena con colision"
    );

    verificar(
        !tabla.insertar("a", 999),
        "No reemplazar duplicados"
    );

    verificar(
        tabla.buscar("a").indice == 10,
        "Conservar primer indice"
    );

    const auto e = tabla.estadisticas();

    verificar(
        e.n == 2 &&
        e.vacias == 10 &&
        e.listaMax == 2 &&
        e.promedioExitoso == 1.5,
        "Estadisticas de cadena conocida"
    );

    debeLanzar(
        [&] { tabla.insertar("", 0); },
        "Clave vacia"
    );

    TablaCiudades crecimiento;

    for (std::size_t i = 0; i < 8; ++i) {
        crecimiento.insertar("ciudad" + std::to_string(i), i);
    }

    verificar(
        crecimiento.estadisticas().m == 11,
        "8/11 no dispara rehash"
    );

    crecimiento.insertar("ciudad8", 8);

    verificar(
        crecimiento.estadisticas().m == 23 &&
        crecimiento.estadisticas().rehashes == 1,
        "9/11 dispara rehash al primo 23"
    );

    for (std::size_t i = 9; i < 18; ++i) {
        crecimiento.insertar("ciudad" + std::to_string(i), i);
    }

    verificar(
        crecimiento.estadisticas().m == 47 &&
        crecimiento.estadisticas().rehashes == 2,
        "18/23 dispara rehash al primo 47"
    );

    for (std::size_t i = 18; i < 36; ++i) {
        crecimiento.insertar("ciudad" + std::to_string(i), i);
    }

    verificar(
        crecimiento.estadisticas().m == 97 &&
        crecimiento.estadisticas().rehashes == 3,
        "36/47 dispara rehash al primo 97"
    );

    for (std::size_t i = 0; i < 36; ++i) {
        const auto resultado =
            crecimiento.buscar("ciudad" + std::to_string(i));

        verificar(
            resultado.encontrada && resultado.indice == i,
            "Rehash conserva claves e indices"
        );
    }

    TablaCiudades polinomial;
    TablaCiudades primerCaracter(FuncionHash::PrimerCaracter);

    for (const auto& clave : {"ab", "ac", "ad"}) {
        polinomial.insertar(clave, 0);
        primerCaracter.insertar(clave, 0);
    }

    verificar(
        polinomial.estadisticas().listaMax == 1,
        "Horner usa todos los caracteres"
    );

    verificar(
        primerCaracter.estadisticas().listaMax == 3,
        "Hash del primer caracter"
    );

    std::cout
        << "[OK] Hash: colisiones, comparaciones, duplicados "
        << "y rehash 11 -> 23 -> 47 -> 97\n";
}

void probarHeapExistente() {
    MinHeap<int> heap;

    for (int valor : {5, 2, 8, 2, 1, 7}) {
        heap.push(valor);
    }

    for (int esperado : {1, 2, 2, 5, 7, 8}) {
        verificar(
            heap.pop() == esperado,
            "Orden del MinHeap existente"
        );
    }

    verificar(heap.empty(), "Heap vacio despues de extraer");

    debeLanzar(
        [&] { heap.pop(); },
        "Pop vacio debe lanzar"
    );

    using Pendiente = std::pair<long long, std::size_t>;
    MinHeap<Pendiente> pendientes;

    pendientes.push({10, 2});
    pendientes.push({3, 4});
    pendientes.push({3, 1});

    verificar(
        pendientes.pop() == Pendiente{3, 1},
        "Desempate del heap por indice"
    );

    verificar(
        pendientes.pop() == Pendiente{3, 4},
        "Costo menor primero"
    );

    verificar(
        pendientes.pop() == Pendiente{10, 2},
        "Costo mayor al final"
    );

    std::cout
        << "[OK] MinHeap reutilizado sin cambios de Act2.7 "
        << "(enteros y costo/vertice)\n";
}

void probarGrafoManual() {
    GrafoCiudades grafo;

    verificar(
        grafo.agregarRuta({
            "Málaga", "Madrid",
            {true, 160, 504},
            {true, 315, 450}
        }),
        "Ruta 1"
    );

    verificar(
        grafo.agregarRuta({
            "Madrid", "Sevilla",
            {},
            {true, 175, 430}
        }),
        "Ruta 2"
    );

    verificar(
        grafo.agregarRuta({
            "Sevilla", "Madrid",
            {true, 155, 474},
            {true, 180, 435}
        }),
        "Ruta 3"
    );

    verificar(
        grafo.cantidadCiudades() == 3,
        "Tres vertices, sin repetir Madrid"
    );

    verificar(
        grafo.buscarCiudad("MALAGA").indice ==
        grafo.buscarCiudad("Málaga").indice,
        "Buscar por clave normalizada"
    );

    verificar(
        grafo.ciudad(
            grafo.buscarCiudad("malaga").indice
        ).original == "Málaga",
        "Conservar nombre original"
    );

    verificar(
        !grafo.existeConexion("Madrid", "Málaga"),
        "No insertar arista inversa implicitamente"
    );

    verificar(
        !grafo.agregarRuta({
            "MALAGA", "MADRID",
            {true, 1, 1},
            {}
        }),
        "Duplicado normalizado"
    );

    const auto madrid = grafo.buscarCiudad("madrid").indice;
    const auto sevilla = grafo.buscarCiudad("sevilla").indice;

    verificar(
        grafo.vecinos(madrid).size() == 1 &&
        grafo.vecinos(madrid)[0].destino == sevilla,
        "Lista de adyacencias conocida"
    );

    verificar(
        !grafo.vecinos(madrid)[0].tren.existe &&
        grafo.vecinos(madrid)[0].carro.km == 430,
        "Conexion solo en carro"
    );

    verificar(
        grafo.vecinos(sevilla)[0].carro.minutos == 180,
        "Peso distinto en sentido inverso"
    );

    debeLanzar(
        [&] {
            grafo.agregarRuta({
                "Fantasma", "Fantasma",
                {true, 1, 1},
                {}
            });
        },
        "Rechazar autoruta"
    );

    debeLanzar(
        [&] {
            grafo.agregarRuta({
                "Fantasma", "Madrid",
                {},
                {}
            });
        },
        "Rechazar ruta sin medios"
    );

    verificar(
        !grafo.buscarCiudad("Fantasma").encontrada,
        "No crear vertices invalidos"
    );

    std::cout
        << "[OK] Grafo manual: dirigido, dos medios, "
        << "pesos y ciudades validas\n";
}

// IA (resumen): "Dame tambien los tests". Aceptada: CSV pequeno con errores para comprobar cada descarte.
void probarValidacion() {
    long long minutos = 0;

    verificar(
        convertirTiempo("27:05", minutos) && minutos == 1625,
        "Duraciones mayores a 24 h"
    );

    verificar(
        formatoTiempo(minutos) == "27:05",
        "Impresion de duracion"
    );

    verificar(
        convertirTiempo("0:00", minutos) && minutos == 0,
        "Cero minutos valido"
    );

    for (const auto& tiempo : {
        "1:60",
        "1:5",
        "1:000",
        "-1:20",
        "a:20",
        "1:2x",
        "1::2",
        "999999999999999999999999:00"
    }) {
        verificar(
            !convertirTiempo(tiempo, minutos),
            "Tiempo invalido: " + std::string(tiempo)
        );
    }

    for (const auto& distancia : {
        "-1",
        "1.5",
        "abc",
        "+3",
        "999999999999999999999999"
    }) {
        long long km = 0;

        verificar(
            !enteroNoNegativo(distancia, km),
            "Distancia invalida: " + std::string(distancia)
        );
    }

    Ruta ruta;
    std::string motivo;

    verificar(
        !validarRuta(
            separarCampos("A,B,1:00,0,,"),
            ruta,
            motivo
        ),
        "Distancia cero invalida"
    );

    verificar(
        !validarRuta(
            separarCampos("A,B,1:00,,,"),
            ruta,
            motivo
        ),
        "Medio incompleto"
    );

    verificar(
        validarRuta(
            separarCampos("A,B,,,27:05,10"),
            ruta,
            motivo
        ) && !ruta.tren.existe,
        "Medio ausente valido"
    );

    verificar(
        separarCampos("a,b,,,,").size() == 6,
        "Seis campos con vacios al final"
    );

    std::istringstream csv(
        "City A,City B,Time by train,Distance by train,Time by car,Distance by car\r\n"
        "Málaga,Madrid,2:40,504,5:15,450\r\n"
        "MALAGA,MADRID,1:00,1,1:00,1\n"
        "Graz,Vienna,2:35,210\n"
        "Fantasma,Madrid,1:75,10,1:00,10\n"
        "Madrid,Madrid,1:00,10,1:00,10\n"
        ",Madrid,1:00,10,1:00,10\n"
        "SinMedios,Madrid,,,,\n"
        "DistanciaMala,Madrid,1:00,-1,1:00,10\n"
        "Incompleta,Madrid,,,1:00,\n"
        "Madrid,Málaga,,,27:05,451\n"
        "\n"
        "Extra,Madrid,1:00,1,1:00,1,sobra\n"
        "SoloDestino,DestinoInvalido,1:00,1,1:60,1\n"
    );

    const auto carga = cargarCSV(csv);

    verificar(
        carga.leidos == 13 &&
        carga.rutas.size() == 2 &&
        carga.errores.size() == 11,
        "Conteos de CSV sintetico"
    );

    verificar(
        carga.grafo.cantidadCiudades() == 2,
        "Solo ciudades validas"
    );

    const std::vector<std::size_t> lineas{
        3, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14
    };

    for (std::size_t i = 0; i < lineas.size(); ++i) {
        verificar(
            carga.errores[i].linea == lineas[i],
            "Numero de linea con encabezado"
        );
    }

    verificar(
        carga.rutas[0].tren.km == 504,
        "Conservar primera conexion"
    );

    verificar(
        carga.rutas[1].carro.minutos == 1625,
        "Duracion larga conservada"
    );

    for (const auto& nombre : {
        "Graz",
        "Fantasma",
        "SinMedios",
        "DistanciaMala",
        "Incompleta",
        "Extra",
        "SoloDestino",
        "DestinoInvalido"
    }) {
        verificar(
            !carga.grafo.buscarCiudad(nombre).encontrada,
            "Ciudad exclusiva de renglon invalido"
        );
    }

    std::istringstream vacio;

    debeLanzar(
        [&] { cargarCSV(vacio); },
        "CSV vacio"
    );

    std::istringstream soloEncabezado("a,b,c,d,e,f\n");

    verificar(
        cargarCSV(soloEncabezado).leidos == 0,
        "CSV con solo encabezado"
    );

    std::cout
        << "[OK] CSV sintetico: reglas de descarte, "
        << "CRLF, lineas y desbordamiento\n";
}

void probarArchivoReal(const std::string& archivo) {
    const auto carga = cargarArchivoCSV(archivo);

    verificar(
        carga.leidos == carga.rutas.size() + carga.errores.size(),
        "Balance de renglones"
    );

    verificar(
        carga.leidos == 237 &&
        carga.rutas.size() == 230 &&
        carga.errores.size() == 7,
        "Conteos conocidos de EuropeCities2026.csv"
    );

    verificar(
        carga.grafo.cantidadCiudades() == 85,
        "85 ciudades del archivo proporcionado"
    );

    const std::vector<std::size_t> lineas{
        44, 55, 68, 103, 118, 191, 236
    };

    for (std::size_t i = 0; i < lineas.size(); ++i) {
        verificar(
            carga.errores[i].linea == lineas[i],
            "Lineas invalidas del CSV real"
        );
    }

    const auto estadisticas = carga.grafo.estadisticasHash();

    verificar(
        estadisticas.m == 197 &&
        estadisticas.n == 85 &&
        estadisticas.vacias == 127 &&
        estadisticas.listaMax == 3 &&
        estadisticas.rehashes == 4,
        "Estadisticas contrastadas con calculo independiente"
    );

    verificar(
        !carga.grafo.buscarCiudad("Graz").encontrada,
        "Graz solo aparece en linea invalida"
    );

    verificar(
        carga.grafo.buscarCiudad("HOFN").encontrada,
        "Hofn aparece despues en rutas validas"
    );

    verificar(
        carga.grafo.buscarCiudad("MALAGA").encontrada &&
        carga.grafo.buscarCiudad("ostersund").encontrada,
        "Nombres con acentos del archivo real"
    );

    verificar(
        carga.grafo.existeConexion("Split", "Dubrovnik"),
        "Conexion a Dubrovnik"
    );

    const auto split = carga.grafo.buscarCiudad("Split").indice;
    const auto dubrovnik =
        carga.grafo.buscarCiudad("Dubrovnik").indice;

    bool encontrada = false;

    for (const auto& arista : carga.grafo.vecinos(split)) {
        if (arista.destino == dubrovnik) {
            encontrada = true;

            verificar(
                !arista.tren.existe && arista.carro.existe,
                "Dubrovnik solo en carro desde Split"
            );
        }
    }

    verificar(encontrada, "Arista Split -> Dubrovnik");

    std::cout
        << "[OK] CSV real: "
        << carga.leidos << " leidos, "
        << carga.rutas.size() << " validos, "
        << carga.errores.size() << " descartados, "
        << carga.grafo.cantidadCiudades() << " ciudades\n";

    imprimirEstadisticas(
        std::cout,
        carga.grafo.estadisticasHash()
    );
}

int main(int argc, char* argv[]) {
    try {
        probarNormalizacion();
        probarHash();
        probarHeapExistente();
        probarGrafoManual();
        probarValidacion();

        probarArchivoReal(
            argc > 1 ? argv[1] : "data/EuropeCities2026.csv"
        );

        std::cout << "TODAS LAS PRUEBAS DEL PASO 1 PASARON\n";
    } catch (const std::exception& error) {
        std::cerr << "[FALLO] " << error.what() << '\n';
        return 1;
    }

    return 0;
}