# Act 3.1 - Grafos

Implementación de grafos dirigidos y ponderados mediante `Graph<T>` (listas
 de adyacencia) y `GraphM<T>` (matriz dinámica de adyacencia). Ambas clases
comparten algoritmos en `GraphBase.h`, pero utilizan almacenamiento distinto.
`Edge<T>` representa origen, destino y peso entero. El tipo T debe permitir
comparación de igualdad, copia e impresión con `<<`; no necesita hash ni orden.

## Ejecutar

Desde la raíz del repositorio:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act3.1-Graph/main.cpp -o /tmp/act31
/tmp/act31
```

En CLion seleccionar el target `Act31Graph`. El menú tiene opciones para
agregar y eliminar vértices y arcos, imprimir, BFS, DFS, Dijkstra y salir.
Cada operación permite elegir lista o matriz; son dos grafos independientes.
Los nombres se leen por línea y admiten espacios. Las entradas numéricas
inválidas se rechazan y el fin de entrada termina el programa.

## Interfaz

```cpp
Graph<std::string> g(
    {"A", "B", "C", "D"},
    {{"A", "B", 5}, {"A", "C", 1}, {"C", "B", 1}}
);
g.addVertex("E");
g.addEdge({"B", "E", 0});
g.print();
g.BFS("A");
g.DFS("A");
g.Dijkstra("A"); // B: distancia 2, ruta A -> C -> B; D: sin camino
g.removeEdge("A", "B");
g.removeVertex("C");
```

La misma interfaz está disponible en `GraphM<T>`. Se admite constructor vacío
 o con listas de vértices y arcos. `removeEdge` también acepta un `Edge<T>`;
para eliminarlo únicamente se consideran sus extremos.

- No se permiten vértices duplicados ni arcos con extremos inexistentes.
- Agregar un arco existente actualiza su peso. Se permiten ciclos y autoarcos.
- Eliminar un arco inexistente entre vértices válidos no cambia el grafo.
- Eliminar un vértice elimina todos sus arcos entrantes y salientes y reajusta
  los índices internos.
- Los pesos son no negativos para poder aplicar Dijkstra. El cero es válido;
  en la matriz, `.` significa ausencia de arco, distinta del peso cero.
- Para representar una conexión no dirigida, agregar ambos sentidos.
- BFS recorre por amplitud y DFS por profundidad. Ambos imprimen únicamente
  los vértices alcanzables desde el inicial, respetando el orden de inserción
  de vértices al elegir vecinos. No modifican el grafo.
- Dijkstra imprime distancia y ruta a cada vértice, o `sin camino`. También
  devuelve las distancias en orden de inserción; `LLONG_MAX` indica inalcanzable.
- Las operaciones con vértices inexistentes lanzan `std::invalid_argument`,
  que el menú captura para continuar.

La consigna contiene texto de BST en el constructor y texto de inserción en
DFS. Se interpretaron como construcción del grafo y recorrido en profundidad,
respectivamente, de acuerdo con los nombres de las operaciones.

## Complejidades

V es la cantidad de vértices y E la de arcos. La búsqueda de un vértice por su
valor cuesta O(V). La lista guarda índices de destino para los recorridos.

| Operación | Lista | Matriz |
| --- | --- | --- |
| Espacio del grafo | O(V + E) | O(V²) |
| Agregar vértice | O(V) amortizado | O(V) amortizado |
| Agregar arco | O(V + d log d), d = grado de salida | O(V) |
| Eliminar arco | O(V + d) | O(V) |
| Eliminar vértice | O(V + E) | O(V²) |
| Imprimir | O(V + E) | O(V²) |
| BFS / DFS | O(V + E) | O(V²) |
| Dijkstra con cola de prioridad | O(V + (V + E) log(V + 1)) | O(V² + (V + E) log(V + 1)) |

La lista ordena los vecinos al insertar para mantener recorridos consistentes
con la matriz. Dijkstra usa distancias `long long` y verifica la suma antes
de relajar un arco. La reconstrucción e impresión de todas las rutas añade
hasta O(V²) a su tiempo; no se incluye en la tabla.

## Pruebas

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act3.1-Graph/tests/GraphTests.cpp -o /tmp/act31-tests
/tmp/act31-tests
```

También existe el target `Act31GraphTests`, registrado en CTest. Compilar sin
`-DNDEBUG` para mantener activos los `assert`. Se comprueban ambas
representaciones con enteros y cadenas, BFS, DFS, rutas y distancias,
desconectados, ciclos, pesos cero, rechazo de pesos negativos, actualización y
eliminación de arcos, eliminación de vértices con arcos incidentes, vaciado y
más de ocho vértices. `GraphM_test.cpp` conserva el ejemplo original de lugares
como programa independiente.
