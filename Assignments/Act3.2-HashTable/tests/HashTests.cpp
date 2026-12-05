#include "../HashTables.h"
#include <cassert>
#include <iostream>
#include <sstream>

template <typename F> void rechaza(F f) {
    bool error=false;
    try { f(); } catch (const std::invalid_argument&) { error=true; }
    assert(error);
}
int main() {
    assert(hashMatricula("A01287044",31,FuncionHash::Modulo)==17);
    rechaza([]{TablaEncadenamiento t(0);});
    rechaza([]{TablaSondeoLineal t(0);});
    rechaza([]{hashMatricula("A123",31,FuncionHash::Modulo);});
    for (const std::string k : {"A01287044","A00844457","A01724225"})
        assert(hashMatricula(k,31,FuncionHash::Polinomial)==static_cast<unsigned char>(k.back())%31);
    TablaEncadenamiento e(5);
    assert(e.buscar("A00000004").costo==0);
    assert(e.insertar("A00000004").costo==0);
    assert(e.insertar("A00000009").costo==1);
    assert(e.insertar("A00000014").costo==2);
    assert(!e.insertar("A00000009").exito);
    assert(e.buscar("A00000014").costo==3);
    assert(e.eliminar("A00000009").exito);
    assert(e.buscar("A00000014").costo==2);
    auto a=e.estadisticas();
    assert(a.n==2 && a.vacias==4 && a.colisiones==1 && a.listaMax==2 && a.promedio==1.5);
    e.rehash(1);
    std::ostringstream out; e.imprimir(out);
    assert(out.str()=="[0] A00000004 -> A00000014\n");
    TablaSondeoLineal s(5), mal(5,FuncionHash::Modulo,false);
    for (const std::string k : {"A00000004","A00000009","A00000014"}) {
        s.insertar(k); mal.insertar(k);
    }
    auto b=s.estadisticas();
    assert(b.n==3 && b.bloqueMax==3 && b.vacias==2 && b.colisiones==2 && b.promedio==2);
    s.eliminar("A00000004"); mal.eliminar("A00000004");
    assert(s.buscar("A00000014").exito && s.buscar("A00000014").costo==3);
    assert(!mal.buscar("A00000014").exito);
    assert(!s.insertar("A00000014").exito);
    auto r=s.insertar("A00000019");
    assert(r.exito && r.casilla==4 && r.costo==4);
    s.insertar("A00000024"); s.insertar("A00000029");
    assert(s.estadisticas().bloqueMax==5);
    assert(!s.insertar("A00000034").exito && s.buscar("A00000034").costo==5);
    s.eliminar("A00000009");
    r=s.insertar("A00000034");
    assert(r.exito && r.casilla==0 && r.costo==5);
    rechaza([&]{s.rehash(4);});
    assert(s.estadisticas().n==5);
    s.eliminar("A00000014"); s.rehash(11);
    assert(s.estadisticas().borradas==0 && s.estadisticas().n==4);
    for (const std::string k : {"A00000019","A00000024","A00000029","A00000034"}) assert(s.buscar(k).exito);
    // Rehash recorre las casillas viejas, no el orden original de altas.
    TablaSondeoLineal orden(5);
    orden.insertar("A00000004"); orden.insertar("A00000009"); orden.insertar("A00000014");
    orden.rehash(1+4);
    assert(orden.buscar("A00000009").casilla==4);
    assert(orden.buscar("A00000014").casilla==0);
    assert(orden.buscar("A00000004").casilla==1);
    // Tabla de solo lapidas: las busquedas terminan tras m sondeos.
    TablaSondeoLineal lapidas(2);
    lapidas.insertar("A00000000"); lapidas.insertar("A00000002");
    lapidas.eliminar("A00000000"); lapidas.eliminar("A00000002");
    assert(lapidas.buscar("A00000004").costo==2);
    assert(lapidas.estadisticas().borradas==2);
    assert(lapidas.insertar("A00000004").exito);
    std::cout << "Pruebas de hash tables superadas.\n";
}
