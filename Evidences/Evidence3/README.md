# Evidencia 3

Diego Villanueva Fernandez - A01199495

Analiza `log607-3.json` usando directamente las estructuras de Assignments. Incluye lectura, validacion, ordenamientos, top 10 y busqueda por IP.

## Compilar y ejecutar

Desde la raiz del repositorio:

```bash
cmake -S Evidences/Evidence3 -B build-evidence3
cmake --build build-evidence3
./build-evidence3/Evidence3Tests
./build-evidence3/Evidence3
```

El CMake principal ya integra esta carpeta. En CLion, elegir `Evidence3Tests` o `Evidence3`. Conservar la estructura del repositorio, porque las estructuras compartidas se incluyen desde Assignments.

## Archivos

- `../../Assignments/Act2.7-Heap/Heap.h`: Heap, MinHeap y Heap Sort compartidos con la Act 2.7.
- `../../Assignments/Act2.5-BST/BST.h` y `TreeNode.h`: BST original ampliado con contadores, busqueda con comparaciones e inorden.
- `../../Assignments/Act2.3-Queue/Queue.h`: fila propia usada en el recorrido por niveles del BST.
- `Registro.h`: validacion y orden por IP numerica, fecha, hora y mensaje.
- `Ordenamiento.h`: opciones 1 y 2, archivos de salida, prediccion y mediciones.
- `Consultas.h`: top 10 con BST y MaxHeap, empates y busqueda por IP.
- `LectorJSON.h`: lector propio, con un objeto por linea y corchetes del arreglo en lineas independientes. No necesita bibliotecas externas.
- `main.cpp`: lectura, reporte y menu.
- `tests.cpp`: casos de borde, resultados esperados/obtenidos y experimento de altura del BST.
- `data/log607-3.json`: archivo proporcionado para el grupo.
- `output608-1.out` y `output608-2.out`: resultados generados por las opciones 1 y 2.
- `ReflexEvidencia3.pdf`: capturas, mediciones, comparacion de algoritmos, uso de IA y reflexion individual.

Las IP se convierten a enteros de 32 bits. El BST se construye durante la lectura y las IP repetidas incrementan su contador. La altura se mide en niveles: vacio 0, raiz sola 1; se calcula una sola vez al terminar la carga. Las comparaciones cuentan operaciones de comparacion de claves; encontrar una llave en el BST puede necesitar dos por nodo. La bateria actual contiene 113 pruebas.

## Ordenamientos

La opcion 1 inserta todos los registros en un MaxHeap y los extrae para generar `output608-1.out`; la opcion 2 usa un MinHeap para generar `output608-2.out`. Ambos archivos se guardan en `Evidences/Evidence3`. Los registros se comparan por IP numerica, fecha, hora y mensaje.

Antes de ordenar se pide una prediccion. Se mide el tiempo de insertar y extraer, sin incluir la escritura del archivo. Para comprobar el crecimiento de comparaciones, se repite el experimento insertando dos veces la bitacora. Se clasifica el factor observado por su cercania a 1, 2, `2 log2(2n)/log2(n)` o 4, correspondientes a las cuatro predicciones; si dos referencias empatan, se elige la ultima. Con menos de dos registros se indica que la prediccion no es evaluable.

La opcion 3 recorre el BST y agrega cada IP con su contador al MaxHeap de la Act 2.7. Extrae las primeras diez; en empates va primero la IP menor y se cuentan las empatadas fuera del lugar 10. La opcion 4 valida la IP y usa search del BST de la Act 2.5; muestra conteo, comparaciones, altura y la referencia ceil(log2 n).

## Uso de IA

Se utilizo ChatGPT para revisar el codigo previo y apoyar la adaptacion de las estructuras, el lector JSON y las pruebas. Se incluyen directamente los archivos de Assignments; no hay implementaciones duplicadas de Heap o BST en Evidence3. El Heap parte del material del profesor David Alonso Cantu Delgado y de la Act 2.7; el BST conserva las funciones de la Act 2.5 y agrega los contadores necesarios. Los prompts resumidos, las decisiones y la correccion de las copias innecesarias estan en ReflexEvidencia3.pdf.

Se corrigio una sugerencia de IA en la clasificacion de la prediccion: con dos registros, el factor cuatro coincidia con dos referencias y se devolvia la opcion 3. Una prueba esperaba 4 y obtuvo 3; se ajusto el desempate y la prueba paso.

## Video explicativo

[Ver video explicativo](https://youtu.be/l5j_UI-0QxI)
