# Evidencia 3

Diego Villanueva Fernandez - A01199495

Primera etapa: estructuras, pruebas, lectura y validacion de `log607-3.json` y menu base. Las opciones 1 a 4 todavia estan pendientes.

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
- `LectorJSON.h`: lector propio, con un objeto por linea y corchetes del arreglo en lineas independientes. No necesita bibliotecas externas.
- `main.cpp`: lectura, reporte y menu base.
- `tests.cpp`: casos de borde, resultados esperados/obtenidos y experimento de altura del BST.
- `data/log607-3.json`: archivo proporcionado para el grupo.

Las IP se convierten a enteros de 32 bits. El BST se construye durante la lectura y las IP repetidas incrementan su contador. La altura se mide en niveles: vacio 0, raiz sola 1. Las comparaciones cuentan llamadas al comparador; encontrar una llave en el BST puede necesitar dos llamadas por nodo.

## Uso de IA

Se utilizo ChatGPT para revisar el codigo previo y apoyar la adaptacion de las estructuras, el lector JSON y las pruebas. El Heap parte del material del profesor David Alonso Cantu Delgado y de la Act 2.7; el BST parte de la Act 2.5. Los prompts y el caso de error de IA se documentaran en la reflexion junto con las pruebas realizadas.

Video y documento de reflexion: pendientes.
