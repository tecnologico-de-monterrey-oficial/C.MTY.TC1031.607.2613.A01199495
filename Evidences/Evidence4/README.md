# Evidencia 4 - Red de ciudades de Europa

Diego Villanueva Fernandez  
A01199495  
Grupo 607

## Estado actual

Se implementaron la carga validada del CSV, tabla hash con encadenamiento,
grafo dirigido y opciones 1 y 2 del menu.

## Compilar y ejecutar

Desde `Evidences/Evidence4`:

```bash
clang++ -std=c++20 -Wall -Wextra -pedantic main.cpp -o evidence4
clang++ -std=c++20 -Wall -Wextra -pedantic tests.cpp -o tests

./tests
./evidence4
```

En CLion se utilizan Evidence4 y Evidence4Tests.
En ambas configuraciones, el Working directory debe ser la carpeta
Evidences/Evidence4 del repositorio.

El programa y las pruebas usan data/EuropeCities2026.csv por defecto.
Tambien aceptan la ruta de ese archivo como argumento.

## Reutilizacion

- Heap.h de Act2.7 se reutiliza sin cambios en Heap Sort y sus pruebas.
- TablaCiudades.h adapta el encadenamiento de Act3.2 para ciudad -> indice,
  con Horner base 31 y rehash automatico desde m=11.
- GrafoCiudades.h adapta las listas de Act3.1 para dos medios y dos metricas.
  El original no se incluye porque usa std::sort y std::priority_queue.

## Carga validada

```text
Renglones leidos: 237
Validos: 230
Descartados: 7
Ciudades: 85
Hash: m=197 n=85 alfa=0.4315 vacias=127 lista_max=3 rehashes=4 promedio_exitoso=1.2000
```

Se descartan las lineas 44, 55, 68, 103, 118, 191 y 236.

El encabezado es la linea 1 y no cuenta entre los renglones leidos.

Graz no existe porque solo aparece en una fila invalida.
Hofn si existe porque aparece en filas validas posteriores.

No se modifica el CSV.

## Opcion 1: ciudades ordenadas

Antes de ordenar pide las posiciones previstas de Malaga y Ostersund,
y una prediccion sobre comparar los string sin normalizar.

Se usa Heap Sort propio por nombre normalizado, con desempate por original.

Se muestran las predicciones, posiciones obtenidas, comparaciones y nombres
originales. Se genera output602-1.out con una ciudad por linea.

La normalizacion cubre los nombres del CSV y no es Unicode general.

## Opcion 2: lista de adyacencias

Ordena ciudades y vecinos con el mismo Heap Sort.
Muestra tiempos h:mm, distancias en km y un guion para los medios ausentes.

Genera output602-2.out y muestra las estadisticas del hash al final.

La opcion 5 termina el programa.

## Pruebas

Se mantienen las pruebas de normalizacion, hash, rehash, MinHeap,
grafo manual, validacion sintetica y CSV real.

PruebasSalidas.h agrega casos de orden con acentos, desempates,
posiciones, medios ausentes, grafo vacio, vertices sin vecinos
y formato exacto de adyacencias.

Las pruebas del archivo real esperan el CSV original de esta actividad.

```text
[OK] Heap Sort: acentos, desempate, posiciones y comparaciones
[OK] Adyacencias: vecinos ordenados, medios ausentes y formato
TODAS LAS PRUEBAS DEL PASO 2 PASARON
```

## Pendientes

- BFS, DFS y output602-3.out/output602-4.out.
- Dijkstra y las pruebas obligatorias de rutas.
- Experimento de funciones hash.
- Predicciones personales y resultados documentados con capturas.
- Reflexion individual y enlace al video.

## Resultados de mi prueba de la opcion 1

Predije que Malaga quedaria en la posicion 32 y Ostersund en la 45.
El resultado fue 46 y 54, respectivamente. No coincidieron mis predicciones.
Se ordenaron 85 ciudades con 830 comparaciones usando Heap Sort.

Sobre comparar string sin normalizar respondi "no se".
El programa mostro que asi Malaga quedaria en la posicion 50
y Ostersund en la 85. Esto ocurre porque la comparacion directa
de bytes UTF-8 no trata las letras acentuadas como sus letras base.
Normalizar permite comparar usando "malaga" y "ostersund",
conservando los nombres originales al mostrarlos.

## Opcion 3: recorridos BFS y DFS

BFS usa una cola y muestra el nivel de cada ciudad.
DFS usa una pila y reproduce el preorden recursivo.
Ambos consideran conexiones por tren o carro y visitan los vecinos
en orden alfabetico normalizado, respetando la direccion de las aristas.

Desde Reykjavik se visitaron 3 ciudades: Reykjavik, Akureyri y Höfn.
Sus niveles BFS fueron 0, 1 y 1.

Desde Madrid se visitaron 82 de las 85 ciudades.
Graz se rechazo como ciudad inexistente y una entrada vacia
hizo que se solicitara nuevamente el nombre.

La ultima ciudad recorrida fue Madrid. Los archivos output602-3.out
y output602-4.out corresponden a ese inicio y terminan con:

```text
No alcanzables: Akureyri, Höfn, Reykjavik
```

Todas las pruebas del paso 3 pasaron.