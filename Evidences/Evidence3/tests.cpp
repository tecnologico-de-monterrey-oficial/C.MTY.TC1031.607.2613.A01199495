#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../../Assignments/Act2.7-Heap/Heap.h"
#include "LectorJSON.h"
#include "Ordenamiento.h"
#include "Consultas.h"

int failures = 0;
int cases = 0;

template <typename Expected, typename Obtained>
void comprobar(const std::string& name, const Expected& expected, const Obtained& obtained) {
    std::ostringstream a, b;
    a << expected;
    b << obtained;
    bool ok = a.str() == b.str();
    ++cases;
    if (!ok) ++failures;
    std::cout << (ok ? "OK   " : "FAIL ") << name << " | Esperado: " << a.str()
              << " | Obtenido: " << b.str() << '\n';
}

template <typename Action>
bool lanzaExcepcion(Action action) {
    try { action(); }
    catch (const std::out_of_range&) { return true; }
    return false;
}

std::string listaTexto(const std::vector<int>& values) {
    std::ostringstream text;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) text << ' ';
        text << values[i];
    }
    return text.str();
}

Registro registroPrueba(const std::string& ip = "10.14.9.200",
                       const std::string& message = "Evento") {
    Registro result;
    result.month = "Nov";
    result.day = 13;
    result.year = 2024;
    result.time = "04:46:01";
    result.ip = ip;
    result.message = message;
    std::string error;
    if (!result.validar(error)) throw std::runtime_error(error);
    return result;
}

void probarHeap() {
    std::cout << "\n=== HEAP Y HEAP SORT ===\n";
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    comprobar("MaxHeap vacio", true, maxHeap.empty());
    comprobar("MinHeap vacio", true, minHeap.empty());
    comprobar("Tamano vacio", 0, maxHeap.size());
    comprobar("Altura vacio", 0, maxHeap.height());
    comprobar("top vacio lanza excepcion", true, lanzaExcepcion([&] { maxHeap.top(); }));
    comprobar("pop vacio lanza excepcion", true, lanzaExcepcion([&] { minHeap.pop(); }));
    maxHeap.push(10);
    comprobar("Un elemento: top", 10, maxHeap.top());
    comprobar("Un elemento: altura", 1, maxHeap.height());
    comprobar("Un elemento: pop", 10, maxHeap.pop());
    comprobar("Vacio despues de pop", true, maxHeap.empty());

    Heap<int> rightChild(std::vector<int>{90, 60, 80, 10, 20, 30});
    rightChild.pop();
    comprobar("shiftDown elige hijo derecho", 80, rightChild.top());
    Heap<int> leftChild(std::vector<int>{90, 80, 60, 10, 20, 30});
    leftChild.pop();
    comprobar("shiftDown elige hijo izquierdo", 80, leftChild.top());
    Heap<int> oneChild(std::vector<int>{3, 2, 1});
    oneChild.pop();
    comprobar("shiftDown con un hijo", 2, oneChild.top());

    const std::vector<int> values = {5, -2, 5, 0, -9, 100};
    comprobar("Heap Sort ascendente con repetidos y negativos", "-9 -2 0 5 5 100",
              listaTexto(heapSort(values, true)));
    comprobar("Heap Sort descendente", "100 5 5 0 -2 -9", listaTexto(heapSort(values, false)));
    comprobar("Heap Sort vacio", 0, heapSort(std::vector<int>{}, true).size());
    comprobar("Heap Sort un elemento", "8", listaTexto(heapSort(std::vector<int>{8}, false)));
    comprobar("Ya ordenados", "1 2 3", listaTexto(heapSort(std::vector<int>{1, 2, 3}, true)));
    comprobar("Todos iguales", "4 4 4", listaTexto(heapSort(std::vector<int>{4, 4, 4}, true)));

    maxHeap.push(10); maxHeap.push(20); maxHeap.push(30);
    comprobar("Comparaciones de tres inserciones", 2, maxHeap.getComparisons());
    maxHeap.pop();
    comprobar("Comparaciones incluyendo pop", 3, maxHeap.getComparisons());
    maxHeap.resetComparisons();
    comprobar("Reiniciar comparaciones", 0, maxHeap.getComparisons());
    comprobar("Altura de dos elementos", 2, maxHeap.height());
}

void probarBST() {
    std::cout << "\n=== BST CON CONTADORES ===\n";
    BST<int> tree;
    comprobar("BST vacio: nodos", 0, tree.size());
    comprobar("BST vacio: altura", 0, tree.height());
    comprobar("Buscar en vacio: contador", 0, tree.search(7).count);
    comprobar("Buscar en vacio: comparaciones", 0, tree.search(7).comparisons);
    tree.insert(20); tree.insert(10); tree.insert(30); tree.insert(20);
    comprobar("Repetido no crea nodo", 3, tree.size());
    comprobar("Contador de la llave 20", 2, tree.search(20).count);
    comprobar("Buscar raiz: comparaciones", 2, tree.search(20).comparisons);
    comprobar("Llave inexistente", 0, tree.search(25).count);
    comprobar("Altura con tres nodos", 2, tree.height());
    std::ostringstream inorder;
    tree.inorder([&](int key, std::size_t count) { inorder << key << ':' << count << ' '; });
    comprobar("Inorden con contadores", "10:1 20:2 30:1 ", inorder.str());
    tree.clear();
    comprobar("clear elimina todos los nodos", true, tree.empty());
    tree.insert(9);
    comprobar("Reutilizar BST despues de clear", 1, tree.search(9).count);

    BST<std::uint32_t> ordered, balanced;
    std::uint32_t base = 0;
    convertirIP("10.0.0.0", base);
    for (int i = 1; i <= 15; ++i) ordered.insert(base + static_cast<std::uint32_t>(i));
    for (int i : {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7, 9, 11, 13, 15}) {
        balanced.insert(base + static_cast<std::uint32_t>(i));
    }
    comprobar("15 IPs insertadas ordenadas: altura", 15, ordered.height());
    comprobar("Mismas IPs en orden equilibrado: altura", 4, balanced.height());

    BST<int> original;
    for (int value : {20, 10, 30, 25, 25, 35}) original.insert(value);
    comprobar("Act 2.5: find conserva su funcion", true, original.find(25));
    comprobar("Act 2.5: nivel de un nodo", 3, original.whatLevelAmI(35));
    std::ostringstream traversal;
    std::streambuf* previous = std::cout.rdbuf(traversal.rdbuf());
    original.visit(4);
    std::cout.rdbuf(previous);
    comprobar("Act 2.5: recorrido con Queue de Act 2.3", "20 10 30 25 35 \n", traversal.str());
    original.remove(20);
    comprobar("Act 2.5: borrar nodo con dos hijos", 0, original.search(20).count);
    comprobar("Act 2.5: conservar contador del sucesor", 2, original.search(25).count);
    comprobar("Act 2.5: actualizar cantidad al borrar", 4, original.size());
    original.remove(25);
    comprobar("Act 2.5: borrar llave con contador", false, original.find(25));
    original.remove(99);
    comprobar("Act 2.5: borrar inexistente conserva nodos", 3, original.size());
}

void probarRegistros() {
    std::cout << "\n=== VALIDACION Y ORDEN DE REGISTROS ===\n";
    std::uint32_t ip = 0;
    comprobar("IPv4 minima", true, convertirIP("0.0.0.0", ip));
    comprobar("IPv4 maxima", true, convertirIP("255.255.255.255", ip));
    comprobar("Valor numerico IPv4 maxima", "4294967295", std::to_string(ip));
    comprobar("Octeto fuera de rango", false, convertirIP("10.14.256.7", ip));
    comprobar("Falta un octeto", false, convertirIP("10.14.12", ip));
    comprobar("Octeto vacio", false, convertirIP("10..14.1", ip));
    comprobar("Punto sobrante", false, convertirIP("10.14.12.1.", ip));
    comprobar("Letras en IP", false, convertirIP("10.14.a.1", ip));
    comprobar("29 febrero bisiesto", true, fechaValida(2024, 2, 29));
    comprobar("29 febrero no bisiesto", false, fechaValida(2025, 2, 29));
    comprobar("Siglo 1900 no bisiesto", false, fechaValida(1900, 2, 29));
    comprobar("Siglo 2000 bisiesto", true, fechaValida(2000, 2, 29));
    comprobar("Abril 31", false, fechaValida(2026, 4, 31));
    int seconds = 0;
    comprobar("Hora limite valida", true, convertirHora("23:59:59", seconds));
    comprobar("Hora fuera de rango", false, convertirHora("25:10:03", seconds));
    comprobar("Hora sin dos digitos", false, convertirHora("1:02:03", seconds));

    Registro a = registroPrueba(), b = registroPrueba("10.14.100.3");
    comprobar("IP numerica: 10.14.9.200 antes que 10.14.100.3", true, a < b);
    b = a; ++b.year;
    comprobar("Desempate por fecha", true, a < b);
    b = a; ++b.seconds;
    comprobar("Desempate por hora", true, a < b);
    a.message = "A"; b = a; b.message = "B";
    comprobar("Desempate por mensaje", true, a < b);
    comprobar("Registros identicos no son menores", false, a < a);
    std::vector<Registro> records = {b, a, registroPrueba("10.14.100.3")};
    std::vector<Registro> sorted = heapSort(records, true);
    comprobar("Heap Sort generico con Registro", "A", sorted.front().message);
    comprobar("Ultima IP ordenada", "10.14.100.3", sorted.back().ip);

    std::string error;
    Registro result;
    const std::string valid = R"({"month":"Nov","day":13,"year":2024,"time":"04:46:01","ip":"10.14.9.200","message":"SQL Injection Attempt"})";
    comprobar("Objeto JSON valido", true, leerRegistro(valid, result, error));
    comprobar("Texto de salida", "Nov 13 2024 04:46:01 10.14.9.200 SQL Injection Attempt", result.toString());
    comprobar("Faltan campos", false, leerRegistro(R"({"month":"Nov"})", result, error));
    comprobar("JSON sin cerrar", false, leerRegistro("{", result, error));
    std::string wrongType = valid;
    wrongType.replace(wrongType.find("13"), 2, "\"13\"");
    comprobar("Dia como texto se rechaza", false, leerRegistro(wrongType, result, error));
    comprobar("Motivo del tipo incorrecto", "Tipo incorrecto en day", error);
    Registro blank = registroPrueba(); blank.message = "   ";
    comprobar("Mensaje con espacios se rechaza", false, blank.validar(error));
}

void probarOrdenamientos() {
    std::cout << "\n=== ORDENAMIENTOS CON METRICAS ===\n";
    Registro a = registroPrueba("10.14.9.200", "A");
    Registro b = registroPrueba("10.14.9.200", "B");
    Registro otherIP = registroPrueba("10.14.100.3", "Otra IP");
    Registro later = registroPrueba("10.14.9.200", "Mas tarde");
    later.time = "04:46:02";
    std::string error;
    later.validar(error);
    const std::vector<Registro> values = {otherIP, later, b, a, a};
    ResultadoOrdenamiento ascending = heapSortMedido(values, true);
    ResultadoOrdenamiento descending = heapSortMedido(values, false);
    comprobar("Cantidad de registros ordenados", 5, ascending.records.size());
    comprobar("Altura con 5 registros", 3, ascending.height);
    comprobar("Primero ascendente: IP y mensaje", "A", ascending.records.front().message);
    comprobar("Desempate por mensaje", "B", ascending.records[2].message);
    comprobar("Desempate por hora", "Mas tarde", ascending.records[3].message);
    comprobar("Ultimo ascendente: IP numerica", "10.14.100.3", ascending.records.back().ip);
    comprobar("Primero descendente", "10.14.100.3", descending.records.front().ip);
    comprobar("Ultimo descendente", "A", descending.records.back().message);
    comprobar("Se conservan duplicados exactos", "A", ascending.records[1].message);
    comprobar("Archivo original conserva orden", "Otra IP", values.front().message);
    comprobar("Comparaciones registradas", true, ascending.comparisons > 0);
    comprobar("Experimento con el doble de registros", 10, heapSortMedido(values, true, 2).records.size());
    comprobar("Ordenamiento medido vacio", 0, heapSortMedido(std::vector<Registro>{}, true).records.size());
    comprobar("Ordenamiento medido de un registro", 0, heapSortMedido(std::vector<Registro>{a}, false).comparisons);
    comprobar("Clasificacion aproximada a n log n", 3, clasificarCrecimiento(7301, 2.15));
    comprobar("Factor cuatro con dos registros", 4, clasificarCrecimiento(2, 4.0));
}

void probarTop10() {
    std::cout << "\n=== TOP 10 CON ESTRUCTURAS DE ASSIGNMENTS ===\n";
    BST<std::uint32_t> tree;
    comprobar("Top de arbol vacio", 0, obtenerTop10(tree).top.size());
    std::uint32_t base = 0;
    convertirIP("10.0.0.0", base);
    for (int value : {2, 1, 2, 1, 3}) tree.insert(base + static_cast<std::uint32_t>(value));
    ResultadoTop small = obtenerTop10(tree);
    comprobar("Top con menos de 10 IPs", 3, small.top.size());
    comprobar("Empate: IP menor primero", "10.0.0.1", textoIP(small.top[0].ip));
    comprobar("Empate: segunda IP", "10.0.0.2", textoIP(small.top[1].ip));
    comprobar("Conteo de la primera IP", 2, small.top[0].count);
    comprobar("Sin IPs empatadas fuera del top", 0, small.ties);
    tree.clear();
    for (std::uint32_t i = 1; i <= 12; ++i) { tree.insert(base + i); tree.insert(base + i); }
    ResultadoTop tied = obtenerTop10(tree);
    comprobar("Top limita a 10 IPs", 10, tied.top.size());
    comprobar("Empate en lugar 10: IP correcta", "10.0.0.10", textoIP(tied.top[9].ip));
    comprobar("Empate en lugar 10: IPs excluidas", 2, tied.ties);
    comprobar("Top no modifica el BST", 12, tree.size());
}

void probarArchivo() {
    std::cout << "\n=== LECTURA DE log607-3.json ===\n";
    std::filesystem::path path = std::filesystem::path(__FILE__).parent_path() / "data/log607-3.json";
    if (!std::filesystem::exists(path)) path = "Evidences/Evidence3/data/log607-3.json";
    std::vector<Registro> records;
    BST<std::uint32_t> ips;
    ReporteLectura report;
    std::string error;
    bool loaded = cargarArchivo(path.string(), records, ips, report, error);
    comprobar("Archivo cargado", true, loaded);
    if (!loaded) { std::cout << error << '\n'; return; }
    comprobar("Registros leidos", 7309, report.read);
    comprobar("Registros validos", 7301, records.size());
    comprobar("Registros invalidos", 8, report.invalid.size());
    comprobar("IPs distintas", 1881, ips.size());
    std::ostringstream positions;
    for (const RegistroInvalido& item : report.invalid) positions << item.position << ' ';
    comprobar("Posiciones de invalidos", "1406 2837 3584 4443 5283 6235 6870 7032 ", positions.str());
    std::uint32_t ip = 0;
    convertirIP("192.168.4.17", ip);
    comprobar("BST cuenta 192.168.4.17", 57, ips.search(ip).count);
    ResultadoTop ranking = obtenerTop10(ips);
    comprobar("Top real: primera IP", "192.168.4.17", textoIP(ranking.top[0].ip));
    comprobar("Top real: primer conteo", 57, ranking.top[0].count);
    comprobar("Top real: lugar 10", "10.14.9.200", textoIP(ranking.top[9].ip));
    comprobar("Top real: empate adicional", 1, ranking.ties);
    convertirIP("8.8.8.8", ip);
    comprobar("Busqueda real de IP inexistente", 0, ips.search(ip).count);
}

int main() {
    probarHeap();
    probarBST();
    probarRegistros();
    probarOrdenamientos();
    probarTop10();
    probarArchivo();
    std::cout << "\nPruebas: " << cases << " | Fallos: " << failures << '\n';
    std::cout << "Alturas medidas en niveles. Comparaciones: llamadas al comparador.\n";
    return failures == 0 ? 0 : 1;
}
