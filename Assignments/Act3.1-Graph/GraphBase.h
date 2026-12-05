#pragma once
#include "Edge.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <type_traits>
#include <functional>
#include <vector>

// Matrix selecciona almacenamiento real en matriz o en listas de adyacencia.
template <typename T, bool Matrix>
class GraphBase {
    std::vector<T> vertices;
    using Neighbor = std::pair<std::size_t, int>;
    using Row = std::conditional_t<Matrix, std::vector<std::optional<int>>,
                                  std::vector<Neighbor>>;
    std::vector<Row> adjacency;

    std::size_t index(const T& value) const {
        auto it = std::find(vertices.begin(), vertices.end(), value);
        if (it == vertices.end()) throw std::invalid_argument("El vertice no existe");
        return static_cast<std::size_t>(it - vertices.begin());
    }
    std::vector<Neighbor> neighbors(std::size_t u) const {
        if constexpr (Matrix) {
            std::vector<Neighbor> result;
            for (std::size_t v = 0; v < vertices.size(); ++v)
                if (adjacency[u][v]) result.emplace_back(v, *adjacency[u][v]);
            return result;
        } else {
            return adjacency[u];
        }
    }
public:
    GraphBase() = default;
    GraphBase(const std::vector<T>& values, const std::vector<Edge<T>>& edges) {
        for (const auto& v : values) addVertex(v);
        for (const auto& e : edges) addEdge(e);
    }
    void addVertex(const T& value) {
        if (std::find(vertices.begin(), vertices.end(), value) != vertices.end())
            throw std::invalid_argument("El vertice ya existe");
        vertices.push_back(value);
        if constexpr (Matrix) {
            for (auto& row : adjacency) row.push_back(std::nullopt);
            adjacency.emplace_back(vertices.size(), std::nullopt);
        } else adjacency.emplace_back();
    }
    void addEdge(const Edge<T>& edge) {
        addEdge(edge.source, edge.target, edge.weight);
    }
    void addEdge(const T& source, const T& target, int weight) {
        auto u = index(source), v = index(target);
        if (weight < 0) throw std::invalid_argument("Dijkstra requiere pesos no negativos");
        if constexpr (Matrix) adjacency[u][v] = weight;
        else {
            for (auto& e : adjacency[u]) {
                if (e.first == v) { e.second = weight; return; }
            }
            adjacency[u].emplace_back(v, weight);
            std::sort(adjacency[u].begin(), adjacency[u].end());
        }
    }
    void removeEdge(const Edge<T>& edge) { removeEdge(edge.source, edge.target); }
    void removeEdge(const T& source, const T& target) {
        auto u = index(source), v = index(target);
        if constexpr (Matrix) adjacency[u][v].reset();
        else {
            auto& row = adjacency[u];
            row.erase(std::remove_if(row.begin(), row.end(),
                      [v](const Neighbor& e) { return e.first == v; }), row.end());
        }
    }
    void removeVertex(const T& value) {
        auto removed = index(value);
        vertices.erase(vertices.begin() + removed);
        adjacency.erase(adjacency.begin() + removed);
        for (auto& row : adjacency) {
            if constexpr (Matrix) row.erase(row.begin() + removed);
            else {
                row.erase(std::remove_if(row.begin(), row.end(),
                          [removed](const Neighbor& e) { return e.first == removed; }), row.end());
                for (auto& e : row) if (e.first > removed) --e.first;
            }
        }
    }
    void print(std::ostream& out = std::cout) const {
        if (vertices.empty()) { out << "Grafo vacio\n"; return; }
        if constexpr (Matrix) {
            out << "\t";
            for (const auto& v : vertices) out << v << "\t";
            out << '\n';
        }
        for (std::size_t u = 0; u < vertices.size(); ++u) {
            out << vertices[u] << ":\t";
            if constexpr (Matrix) {
                for (const auto& weight : adjacency[u]) {
                    if (weight) out << *weight; else out << '.';
                    out << '\t';
                }
            } else for (const auto& [v, w] : adjacency[u]) out << vertices[v] << '(' << w << ") ";
            out << '\n';
        }
    }
    void BFS(const T& start, std::ostream& out = std::cout) const {
        auto s = index(start);
        std::vector<bool> visited(vertices.size(), false);
        std::queue<std::size_t> pending;
        visited[s] = true;
        pending.push(s);
        while (!pending.empty()) {
            auto u = pending.front(); pending.pop();
            out << vertices[u] << ' ';
            for (auto [v, w] : neighbors(u)) {
                (void)w;
                if (!visited[v]) { visited[v] = true; pending.push(v); }
            }
        }
        out << '\n';
    }
    void DFS(const T& start, std::ostream& out = std::cout) const {
        std::vector<std::size_t> pending{index(start)};
        std::vector<bool> visited(vertices.size(), false);
        while (!pending.empty()) {
            auto u = pending.back(); pending.pop_back();
            if (visited[u]) continue;
            visited[u] = true;
            out << vertices[u] << ' ';
            auto next = neighbors(u);
            for (auto it = next.rbegin(); it != next.rend(); ++it)
                if (!visited[it->first]) pending.push_back(it->first);
        }
        out << '\n';
    }
    // Devuelve distancias en orden de insercion e imprime distancia y ruta.
    std::vector<long long> Dijkstra(const T& start, std::ostream& out = std::cout) const {
        const auto infinity = std::numeric_limits<long long>::max();
        const auto n = vertices.size(), s = index(start);
        std::vector<long long> distance(n, infinity);
        std::vector<std::size_t> previous(n, n);
        using Item = std::pair<long long, std::size_t>;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pending;
        distance[s] = 0; pending.emplace(0, s);
        while (!pending.empty()) {
            auto [d, u] = pending.top(); pending.pop();
            if (d != distance[u]) continue;
            for (auto [v, w] : neighbors(u)) {
                if (d <= infinity - w && d + w < distance[v]) {
                    distance[v] = d + w; previous[v] = u;
                    pending.emplace(distance[v], v);
                }
            }
        }
        for (std::size_t v = 0; v < n; ++v) {
            out << vertices[v] << ": ";
            if (distance[v] == infinity) { out << "sin camino\n"; continue; }
            out << distance[v] << " | ";
            std::vector<std::size_t> path;
            for (auto u = v; u != n; u = previous[u]) path.push_back(u);
            for (auto it = path.rbegin(); it != path.rend(); ++it) {
                if (it != path.rbegin()) out << " -> ";
                out << vertices[*it];
            }
            out << '\n';
        }
        return distance;
    }
};
