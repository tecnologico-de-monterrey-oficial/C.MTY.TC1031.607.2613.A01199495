# Evidencia 3

Diego Villanueva Fernandez - A01199495

Incluye estructuras, pruebas, lectura y validacion de `log607-3.json`, y ordenamientos con MaxHeap/MinHeap. Las opciones 3 y 4 todavia estan pendientes.

## Compilar y ejecutar

Desde la raiz del repositorio:

```bash
cmake -S Evidences/Evidence3 -B build-evidence3
cmake --build build-evidence3
./build-evidence3/Evidence3Tests
./build-evidence3/Evidence3
```

Para integrarlo al CMake principal, agregar `add_subdirectory(Evidences/Evidence3)` al final. En CLion, recargar CMake y elegir `Evidence3Tests` o `Evidence3`.

## Archivos

- `Heap.h`: Heap generico con comparador, MaxHeap/MinHeap y Heap Sort.
- `BST.h`: arbol con contador por llave, busqueda e inorden.
- `Registro.h`: validacion y orden por IP numerica, fecha, hora y mensaje.
- `Ordenamiento.h`: opciones 1 y 2, archivos de salida, prediccion y mediciones.
- `LectorJSON.h`: lector propio, con un objeto por linea y corchetes del arreglo en lineas independientes. No necesita bibliotecas externas.
- `main.cpp`: lectura, reporte y menu.
- `tests.cpp`: casos de borde, resultados esperados/obtenidos y experimento de altura del BST.
- `data/log607-3.json`: archivo proporcionado para el grupo.

Las IP se convierten a enteros de 32 bits. El BST se construye durante la lectura y las IP repetidas incrementan su contador. La altura se mide en niveles: vacio 0, raiz sola 1. Las comparaciones cuentan llamadas al comparador; encontrar una llave en el BST puede necesitar dos llamadas por nodo.

## Ordenamientos

La opcion 1 inserta todos los registros en un MaxHeap y los extrae para generar `output608-1.out`; la opcion 2 usa un MinHeap para generar `output608-2.out`. Ambos archivos se guardan en `Evidences/Evidence3`. Los registros se comparan por IP numerica, fecha, hora y mensaje.

Antes de ordenar se pide una prediccion. Se mide el tiempo de insertar y extraer, sin incluir la escritura del archivo. Para comprobar el crecimiento de comparaciones, se repite el experimento insertando dos veces la bitacora. Se clasifica el factor observado por su cercania a 1, 2, `2 log2(2n)/log2(n)` o 4, correspondientes a las cuatro predicciones; si dos referencias empatan, se elige la ultima. Con menos de dos registros se indica que la prediccion no es evaluable.

## Uso de IA

Se utilizo ChatGPT para revisar el codigo previo y apoyar la adaptacion de las estructuras, el lector JSON y las pruebas. El Heap parte del material del profesor David Alonso Cantu Delgado y de la Act 2.7; el BST parte de la Act 2.5. Los prompts y el caso de error de IA se documentaran en la reflexion junto con las pruebas realizadas.

Se corrigio una sugerencia de IA en la clasificacion de la prediccion: con dos registros, el factor cuatro coincidia con dos referencias y se devolvia la opcion 3. Una prueba esperaba 4 y obtuvo 3; se ajusto el desempate y la prueba paso.

Video y documento de reflexion: pendientes.
