#include "../Graph.h"
#include "../GraphM.h"
#include <cassert>
#include <sstream>

template <typename F> void rechaza(F action) {
    bool caught = false;
    try { action(); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
}
template <typename G> void probar() {
    G g({0,1,2,3,4}, {{0,1,5},{0,2,1},{2,1,1},{1,3,0},{3,0,2}});
    std::ostringstream out;
    g.BFS(0,out); assert(out.str() == "0 1 2 3 \n");
    out.str(""); g.DFS(0,out); assert(out.str() == "0 1 3 2 \n");
    out.str("");
    auto d = g.Dijkstra(0,out);
    assert((d == std::vector<long long>{0,2,1,2,std::numeric_limits<long long>::max()}));
    assert(out.str().find("0 -> 2 -> 1 -> 3") != std::string::npos);
    assert(out.str().find("4: sin camino") != std::string::npos);
    rechaza([&]{g.addVertex(0);});
    rechaza([&]{g.addEdge(0,9,1);});
    rechaza([&]{g.addEdge(0,1,-1);});
    rechaza([&]{g.BFS(9);});
    rechaza([&]{g.DFS(9);});
    rechaza([&]{g.Dijkstra(9);});
    g.removeVertex(1);
    d = g.Dijkstra(0,out);
    assert(d[1] == 1 && d[2] == std::numeric_limits<long long>::max());
    g.addEdge(0,2,7); assert(g.Dijkstra(0,out)[1] == 7);
    g.removeEdge(0,2); g.removeEdge(0,2);
    assert(g.Dijkstra(0,out)[1] == std::numeric_limits<long long>::max());
    g.addEdge(0,0,0);
    for (int v : {0,2,3,4}) g.removeVertex(v);
    out.str(""); g.print(out); assert(out.str() == "Grafo vacio\n");
    for (int i=0;i<20;++i) g.addVertex(i);
    g.addEdge(0,19,3); assert(g.Dijkstra(0,out)[19] == 3);
}
int main() {
    probar<Graph<int>>(); probar<GraphM<int>>();
    Graph<std::string> g({"San Pedro","Tec"}, {{"San Pedro","Tec",4}});
    std::ostringstream out;
    assert(g.Dijkstra("San Pedro",out)[1] == 4);
    GraphM<std::string> m({"A","B"}, {{"A","B",0}});
    assert(m.Dijkstra("A",out)[1] == 0);
    std::cout << "Pruebas de grafos superadas.\n";
}
