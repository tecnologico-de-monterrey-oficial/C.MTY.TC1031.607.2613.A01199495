# Act 2.7 - Árbol Heap: Fila Priorizada

## Implementación y uso

`Heap.h` contiene la clase `Heap<T>` (MaxHeap) y la clase `MinHeap<T>`.
Ambas almacenan los datos en una lista dinámica `std::vector<T>`; el menú
utiliza enteros. MinHeap hereda la implementación y cambia el comparador.
No se usa `std::priority_queue` ni las funciones de heap de la biblioteca.

Desde la raíz del repositorio:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act2.7-Heap/Heap-test.cpp -o /tmp/act27
/tmp/act27
```

En CLion también se puede ejecutar el target `Act27Heap`.
El menú permite insertar, eliminar el tope, consultar el tope, verificar si
está vacío y obtener el tamaño, seleccionando MaxHeap o MinHeap. La opción 6
solicita una lista y muestra ambos órdenes; la opción 7 termina el programa.
Los dos heaps conservan sus datos entre operaciones. La lista de ordenamiento
es independiente. Se rechazan entradas inválidas y se maneja el fin de entrada.

## Operaciones y complejidad

| Operación | Resultado | Tiempo |
| --- | --- | --- |
| `push(n)` | Inserta y sube el elemento hasta restaurar la prioridad | O(log n) amortizado |
| `pop()` | Elimina y devuelve el mayor en MaxHeap o el menor en MinHeap | O(log n) |
| `top()` | Consulta la raíz sin eliminarla | O(1) |
| `empty()` | Devuelve si no hay elementos | O(1) |
| `size()` | Devuelve el número de elementos | O(1) |
| Construcción desde vector | Reacomoda desde los últimos padres | O(n) |
| `heapSort(lista, ascendente)` | Devuelve una nueva lista ordenada | O(n log n) |

El almacenamiento del heap y el espacio auxiliar del ordenamiento son O(n).
Una inserción aislada puede costar O(n) si el vector necesita reasignarse.
`top` y `pop` requieren elementos; si el heap está vacío, lanzan
`std::out_of_range`, que el menú captura y muestra sin terminar el programa.
Se permiten negativos y duplicados.

Para el índice i, el padre es (i-1)/2 y sus hijos son 2i+1 y 2i+2.
Al insertar se compara con el padre; al eliminar se mueve el último elemento
a la raíz y se baja intercambiándolo con el hijo de mayor prioridad.
Heap Sort extrae mínimos para producir orden ascendente y máximos para el
descendente, sin modificar la lista original.

## Validación

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act2.7-Heap/tests/HeapTests.cpp -o /tmp/act27-tests
/tmp/act27-tests
```

Las pruebas verifican ambos heaps, construcción desde vector, tamaño,
consultas sin eliminación, excepciones en vacío y reutilización. Comparan
Heap Sort con `std::sort` únicamente como referencia de prueba, con listas
vacías, un elemento, negativos, duplicados, extremos enteros, listas ya
ordenadas y 100 listas generadas con semilla fija. Compilar sin `-DNDEBUG`
para mantener activas las verificaciones `assert`.

Ejemplo para la opción 6: lista `4, -2, 4, 0`.
Resultado ascendente: `-2 0 4 4`; descendente: `4 4 0 -2`.

## Desarrollo y reflexión sobre IA

En esta revisión con Codex se inspeccionó la implementación existente y se
agregaron documentación y pruebas. El código ya contenía un comentario sobre
una sugerencia de IA para reutilizar el comparador; ese comentario no permite
verificar qué herramienta se utilizó ni reconstruir la conversación original.

La reutilización del comparador evita duplicar los algoritmos, pero exige
revisar su dirección: `compare(b, a)` con `less` da prioridad al mayor y con
`greater` al menor. Las pruebas contrastan estas decisiones con resultados
independientes y revisan los casos vacíos, negativos y repetidos. Una respuesta
de IA debe comprobarse y comprenderse antes de aceptarla.

### Reflexión personal pendiente del autor

La consigna pide usar GitHub Copilot de forma crítica. Esta revisión con Codex
no acredita ese requisito. Completar con la experiencia real, sin inventar
prompts ni resultados:

- ¿Qué consulta hiciste a GitHub Copilot y qué propuso?
- ¿Qué aceptaste, modificaste o rechazaste y por qué?
- ¿Cómo comprobaste la sugerencia y qué aprendiste sobre heaps?

Si todavía no lo has usado, realiza una consulta en Copilot sobre la
implementación, evalúa su respuesta con las pruebas y registra esa experiencia.
