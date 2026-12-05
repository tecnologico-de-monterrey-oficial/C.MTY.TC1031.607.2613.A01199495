#include "HashTables.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

std::vector<std::string> leerCSV(const std::filesystem::path& archivo) {
    std::ifstream in(archivo);
    if (!in) throw std::runtime_error("No se pudo abrir " + archivo.string() + ". Se requieren las 28 matriculas originales.");
    std::vector<std::string> alumnos;
    std::string linea;
    while (std::getline(in, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!matriculaValida(linea)) throw std::runtime_error("Formato invalido en linea " + std::to_string(alumnos.size()+1));
        if (std::find(alumnos.begin(), alumnos.end(), linea) != alumnos.end())
            throw std::runtime_error("Matricula repetida en CSV: " + linea);
        alumnos.push_back(linea);
    }
    if (alumnos.size() != 28) throw std::runtime_error("Students.csv debe contener exactamente 28 matriculas unicas.");
    return alumnos;
}
void resultado(std::ostream& out, const std::string& k, Resultado r, const char* unidad) {
    out << k << ": " << (r.exito ? "SI" : "NO") << " casilla=";
    if (r.casilla == 31) out << '-'; else out << r.casilla;
    out << ' ' << unidad << '=' << r.costo << '\n';
}
template <typename T> void mostrar(std::ostream& out, const T& tabla) {
    tabla.imprimir(out); imprimirEstadisticas(out, tabla.estadisticas());
}
void guardar(const std::filesystem::path& path, const std::string& texto) {
    std::ofstream out(path);
    if (!out || !(out << texto)) throw std::runtime_error("No se pudo escribir " + path.string());
}
int main(int argc, char** argv) {
    try {
        // El directorio de salida por defecto es el del CSV.
        const std::filesystem::path csv = argc > 1 ? argv[1] : "Students.csv";
        const auto carpeta = argc > 2 ? std::filesystem::path(argv[2]) :
            (csv.has_parent_path() ? csv.parent_path() : std::filesystem::path("."));
        const auto alumnos = leerCSV(csv);
        TablaEncadenamiento enc;
        TablaSondeoLineal son, sinLapidas(31, FuncionHash::Modulo, false);
        std::ostringstream a, b, resumen;
        for (const auto& k : alumnos) { enc.insertar(k); son.insertar(k); sinLapidas.insertar(k); }
        const auto inicialE = enc.estadisticas(), inicialS = son.estadisticas();
        a << "PASO 1: Carga inicial\n"; b << "PASO 1: Carga inicial\n";
        mostrar(a, enc); mostrar(b, son);
        a << "\nPASO 2: Bajas\n"; b << "\nPASO 2: Bajas\n";
        for (const std::string k : {"A01287161", "A01287044", "A00844802"}) {
            resultado(a,k,enc.eliminar(k),"comparaciones");
            resultado(b,k,son.eliminar(k),"sondeos");
            b << "Sin lapidas, baja: "; resultado(b,k,sinLapidas.eliminar(k),"sondeos");
        }
        mostrar(a, enc); mostrar(b, son);
        b << "Tabla experimental SIN lapidas:\n"; sinLapidas.imprimir(b);
        a << "\nPASO 3: Busquedas\n"; b << "\nPASO 3: Busquedas\n";
        std::size_t falsosNegativos = 0, noEncontradas = 0;
        for (const std::string k : {"A01724225", "A00846007", "A00844457", "A00845422", "A00843645", "A01287161"}) {
            resultado(a,k,enc.buscar(k),"comparaciones");
            resultado(b,k,son.buscar(k),"sondeos");
            auto normal = son.buscar(k), experimental = sinLapidas.buscar(k);
            b << "Sin lapidas: "; resultado(b,k,experimental,"sondeos");
            noEncontradas += !experimental.exito;
            falsosNegativos += normal.exito && !experimental.exito;
        }
        b << "No encontradas sin lapidas: " << noEncontradas
          << "; falsos negativos (presentes en tabla correcta): " << falsosNegativos << '\n';
        a << "\nPASO 4: Altas (SI=insertada; NO=rechazada)\n";
        b << "\nPASO 4: Altas (SI=insertada; NO=rechazada)\n";
        for (const std::string k : {"A00846007", "A01700026", "A01287161", "A01700009"}) {
            resultado(a,k,enc.insertar(k),"comparaciones");
            resultado(b,k,son.insertar(k),"sondeos");
        }
        a << "\nPASO 5: Estadisticas\n"; b << "\nPASO 5: Estadisticas\n";
        auto finalE = enc.estadisticas(), finalS = son.estadisticas();
        mostrar(a,enc); mostrar(b,son);
        a << "Promedio inicial=" << inicialE.promedio << "; actual=" << finalE.promedio << '\n';
        b << "Promedio inicial=" << inicialS.promedio << "; actual=" << finalS.promedio << '\n';
        a << "\nPASO 6: Rehash a 67\n"; b << "\nPASO 6: Rehash a 67\n";
        enc.rehash(67); son.rehash(67); mostrar(a,enc); mostrar(b,son);
        resumen << "Falsos negativos sin lápidas en paso 3: **" << falsosNegativos << "**.\n\n"
                << "Promedio encadenamiento, paso 1 → 5: " << inicialE.promedio << " → " << finalE.promedio
                << ". Sondeo: " << inicialS.promedio << " → " << finalS.promedio << ".\n\n"
                << "n, paso 1 → 5: " << inicialE.n << " → " << finalE.n << ".\n\n"
                << "Tabla calculada con las 28 matrículas originales, sin bajas. Se separan las columnas de vacías porque difieren entre representaciones.\n\n"
                << "| Función | m | Vacías enc. | Vacías sondeo | Lista más larga | Bloque más largo | Promedio enc. | Promedio sondeo |\n"
                << "| --- | --- | --- | --- | --- | --- | --- | --- |\n";
        for (auto f : {FuncionHash::Modulo, FuncionHash::Polinomial, FuncionHash::Propia}) {
            for (std::size_t m : {31,67}) {
                TablaEncadenamiento e(m,f); TablaSondeoLineal s(m,f);
                for (const auto& k : alumnos) { e.insertar(k); s.insertar(k); }
                auto x=e.estadisticas(), y=s.estadisticas();
                resumen << "| " << (f == FuncionHash::Modulo ? "Número mod m" : f == FuncionHash::Polinomial ? "Polinomial base 31 (con A)" : "Mezcla propia")
                        << " | " << m << " | " << x.vacias << " | " << y.vacias << " | " << x.listaMax << " | " << y.bloqueMax
                        << " | " << x.promedio << " | " << y.promedio << " |\n";
            }
        }
        std::filesystem::create_directories(carpeta);
        guardar(carpeta / "encadenamiento.out",a.str());
        guardar(carpeta / "sondeo.out",b.str());
        guardar(carpeta / "comparacion.md",resumen.str());
        // Actualiza solo el bloque de resultados, preservando predicciones y respuestas.
        const auto readme = carpeta / "README.md";
        std::ifstream in(readme);
        std::string texto((std::istreambuf_iterator<char>(in)), {});
        const std::string inicio="<!-- RESULTADOS_INICIO -->", fin="<!-- RESULTADOS_FIN -->";
        auto desde=texto.find(inicio), hasta=texto.find(fin);
        if (desde != std::string::npos && hasta != std::string::npos && hasta > desde) {
            texto.replace(desde + inicio.size(), hasta - desde - inicio.size(), "\n\n" + resumen.str() + "\n");
            guardar(readme,texto);
        }
        std::cout << "ENCADENAMIENTO\n" << a.str() << "\nSONDEO LINEAL\n" << b.str() << "\n" << resumen.str();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n'; return 1;
    }
}
