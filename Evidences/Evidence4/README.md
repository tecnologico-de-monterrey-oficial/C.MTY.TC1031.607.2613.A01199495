# Evidencia 4 - Red de ciudades de Europa

Diego Villanueva Fernandez  
A01199495  
Grupo 607

## Estado actual

Primer avance: lectura y validacion del CSV, normalizacion de nombres,
tabla hash con encadenamiento y grafo dirigido con listas de adyacencia.

La aplicacion carga los datos y permite consultar ciudades por nombre.
Las opciones de ordenamiento, recorridos y rutas se agregaran posteriormente.

## Compilar y ejecutar

Desde el directorio `Evidences/Evidence4`:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o evidence4
clang++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o tests

./tests
./evidence4
```

Cada ejecutable se compila por separado porque ambos archivos tienen main.

Por defecto se utiliza `data/EuropeCities2026.csv`.
Tambien se puede proporcionar la ruta del archivo como argumento:

```bash
./evidence4 data/EuropeCities2026.csv
```

Para terminar las consultas se escribe `salir`.

## Estructuras reutilizadas

- `Assignments/Act2.7-Heap/Heap.h`: se incluye sin modificaciones.
  Las pruebas verifican MinHeap con enteros y pares costo/vertice.
- `Assignments/Act3.2-HashTable/HashTables.h`: se adapta el encadenamiento,
  la funcion polinomial y la reinsercion para almacenar ciudad -> indice.
- `Assignments/Act3.1-Graph/GraphBase.h`: se adapta el almacenamiento
  mediante vertices y listas para guardar ambos medios de transporte.

El grafo original no se incluye directamente porque utiliza std::sort
y std::priority_queue, prohibidos para esta evidencia.

## Validacion de datos

Se descartan renglones con:

- Cantidad de campos diferente de seis.
- Ciudad de origen o destino vacia.
- Origen y destino iguales despues de normalizar.
- Tiempo distinto del formato h:mm, con minutos entre 00 y 59.
- Distancia que no sea un entero positivo.
- Medio incompleto.
- Ausencia de ambos medios de transporte.
- Conexion dirigida duplicada, conservando la primera valida.

Las ciudades se agregan despues de validar el renglon completo.
El CSV original permanece sin modificaciones.

La normalizacion cubre los nombres del archivo, incluyendo acentos,
dieresis, mayusculas y acentos combinantes. No es un normalizador
Unicode general para todos los alfabetos.

## Resultados esperados de carga

```text
Renglones leidos: 237
Validos: 230
Descartados: 7
Ciudades: 85
Hash: m=197 n=85 alfa=0.4315 vacias=127 lista_max=3 rehashes=4 promedio_exitoso=1.2000
```

El encabezado no se incluye en los renglones leidos.
Para reportar errores, el encabezado corresponde a la linea 1.

Las lineas descartadas son 44, 55, 68, 103, 118, 191 y 236.

Graz aparece solamente en una linea invalida y no existe en el grafo.
Hofn si existe porque aparece en conexiones validas posteriores.

## Pruebas

Se verifica:

- Normalizacion de nombres.
- Colisiones y comparaciones de la tabla hash.
- Conservacion del primer valor de una clave.
- Rehash de 11 a 23, 47 y 97.
- MinHeap existente.
- Grafo manual dirigido con ambos medios de transporte.
- Reglas de validacion con un CSV sintetico.
- Conteos y estadisticas del CSV original.

Las pruebas del archivo real esperan el CSV original de la actividad.

Al terminar correctamente:

```text
TODAS LAS PRUEBAS DEL PASO 1 PASARON
```

## Pendientes

- Ordenamiento y lista de adyacencias.
- BFS y DFS.
- Dijkstra y pruebas obligatorias de rutas.
- Experimento comparativo de funciones hash.
- Archivos output602.
- Reflexion individual y capturas.
- Video y enlace.