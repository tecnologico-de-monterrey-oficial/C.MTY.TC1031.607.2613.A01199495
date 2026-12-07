# Evidencia 4 - Red de ciudades de Europa

Diego Villanueva Fernandez  
A01199495  
Grupo 607  
Estructura de Datos y Algoritmos Fundamentales

## Estado actual

La aplicacion carga y valida el archivo EuropeCities2026.csv, construye
un grafo dirigido y permite ordenar ciudades, mostrar adyacencias,
ejecutar BFS/DFS y calcular rutas en tren o carro con Dijkstra.

Estan implementadas y probadas las opciones 1, 2, 3 y 4 del menu.
El experimento de funciones hash y la documentacion final siguen pendientes.

## Compilar y ejecutar

Se utiliza C++20. Desde la raiz del repositorio:

```bash
cd Evidences/Evidence4

clang++ -std=c++20 -Wall -Wextra -pedantic main.cpp -o evidence4
clang++ -std=c++20 -Wall -Wextra -pedantic tests.cpp -o tests

./tests
./evidence4
```

Cada ejecutable se compila por separado porque main.cpp y tests.cpp
contienen su propio main.

El programa utiliza data/EuropeCities2026.csv por defecto. Tambien acepta
la ruta del CSV como argumento:

```bash
./evidence4 data/EuropeCities2026.csv
```

Las pruebas aceptan el mismo argumento y esperan el CSV original de la actividad.

### Ejecucion en CLion

El CMakeLists.txt principal del repositorio define los ejecutables
Evidence4 y Evidence4Tests.

En Run -> Edit Configurations, el Working directory de ambos debe ser
la carpeta Evidences/Evidence4 del repositorio. Esto permite encontrar
el archivo data/EuropeCities2026.csv y guardar los archivos de salida
junto al codigo de la evidencia.

## Archivos principales

| Archivo | Funcion |
| --- | --- |
| Normalizacion.h | Normaliza nombres y valida UTF-8. |
| TablaCiudades.h | Tabla hash con encadenamiento, comparaciones y rehash. |
| Ruta.h | Datos de ciudades conectadas, medios, aristas y formato de tiempo. |
| GrafoCiudades.h | Grafo dirigido mediante listas de adyacencia. |
| LectorCSV.h | Lectura, validacion, reporte de errores y construccion. |
| OrdenCiudades.h | Ordenamiento con el Heap Sort existente. |
| Salidas.h | Formato de ciudades y adyacencias; escritura de archivos. |
| Recorridos.h | BFS, DFS y ciudades no alcanzables. |
| Dijkstra.h | Rutas por medio y metrica con MinHeap. |
| PruebasSalidas.h | Pruebas de ordenamiento y adyacencias. |
| PruebasRecorridos.h | Pruebas de BFS y DFS. |
| PruebasDijkstra.h | Pruebas de rutas y contadores. |
| main.cpp | Menu e interaccion con el usuario. |
| tests.cpp | Ejecuta las pruebas de estructuras y algoritmos. |

## Reutilizacion del repositorio

- Se reutiliza Assignments/Act2.7-Heap/Heap.h sin modificaciones
  para Heap Sort, Dijkstra y las pruebas del MinHeap.
- TablaCiudades.h adapta el encadenamiento, Horner y la reinsercion de
  Assignments/Act3.2-HashTable/HashTables.h para guardar ciudad -> indice.
- GrafoCiudades.h adapta el almacenamiento en listas de Act3.1.
  Recorridos.h adapta sus recorridos para visitar vecinos alfabeticamente.
- GraphBase.h no se incluye directamente porque utiliza std::sort
  y std::priority_queue, prohibidos en esta evidencia.

## Lectura y validacion del CSV

El encabezado corresponde a la linea 1 y no cuenta en los renglones leidos.
Se conserva cada ruta valida en un vector<Ruta> y se construye el grafo
sin modificar los datos originales.

Se descartan renglones con:

- Cantidad de campos diferente de seis.
- Ciudad de origen o destino vacia.
- Origen igual al destino despues de normalizar.
- Tiempos que no cumplen el formato h:mm con minutos de 00 a 59.
- Distancias que no son enteros positivos.
- Datos incompletos de un medio.
- Ausencia de ambos medios de transporte.
- Conexion dirigida duplicada.

Se conserva la primera conexion valida de cada origen -> destino.
Las ciudades se agregan solamente despues de validar el renglon completo.
Si una fila tiene varios errores, se informa el primero detectado.

El lector admite campos vacios y finales de linea CRLF. Sigue el formato
sin campos entrecomillados utilizado por el archivo de la actividad.

La tabla comienza con m=11 y usa Horner en base 31, aplicando modulo m
en cada paso. Si despues de una insercion alfa supera 0.75, se hace
rehash al primer numero primo mayor o igual que 2m.

### Resultado de carga

```text
Linea 44 descartada: origen y destino son la misma ciudad
Linea 55 descartada: tren: tiempo invalido (usa h:mm con minutos de 00 a 59)
Linea 68 descartada: se esperaban 6 campos; se encontraron 4
Linea 103 descartada: ciudad de origen o destino vacia
Linea 118 descartada: tren: distancia invalida (debe ser entero positivo)
Linea 191 descartada: conexion dirigida duplicada (se conserva la primera)
Linea 236 descartada: no hay datos de tren ni de carro

Resumen de carga (sin encabezado)
Renglones leidos: 237
Validos: 230
Descartados: 7
Ciudades: 85
Hash: m=197 n=85 alfa=0.4315 vacias=127 lista_max=3 rehashes=4 promedio_exitoso=1.2000
```

Graz aparece solamente en una fila invalida, por lo que no existe en el grafo.
Höfn si existe porque aparece en conexiones validas posteriores.

## Normalizacion de nombres

Las claves se comparan en minusculas y sin acentos. Por ejemplo,
malaga, MALAGA y Málaga encuentran el mismo vertice. Tambien se aceptan
nombres con espacios, como Santiago de Compostela.

Se conservan los nombres originales de su primera aparicion valida
para mostrarlos en pantalla y en los archivos.

La normalizacion cubre los nombres del CSV, incluyendo dieresis y
acentos combinantes; no es un normalizador Unicode general.

## Menu

```text
1. Ciudades en orden alfabetico
2. Lista de adyacencias
3. Recorridos BFS y DFS
4. Rutas entre dos ciudades
5. Salir
```

Los nombres y opciones se leen con getline. Una opcion invalida,
una ciudad inexistente o una entrada vacia producen un mensaje
y permiten volver a intentar.

## Opcion 1: ciudades ordenadas

Se utiliza Heap Sort propio, comparando por nombre normalizado y,
en caso de empate, por nombre original. Se muestran el algoritmo,
el numero de ciudades y las comparaciones realizadas.

Se genera output602-1.out con una ciudad por linea.

### Prediccion y resultado

Antes de ordenar predije que Málaga quedaria en la posicion 32 y
Östersund en la 45. Los resultados fueron 46 y 54, respectivamente.
Se ordenaron 85 ciudades con 830 comparaciones.

| Ciudad | Prediccion | Posicion normalizada | String sin normalizar |
| --- | --- | --- | --- |
| Málaga | 32 | 46 | 50 |
| Östersund | 45 | 54 | 85 |

Sobre comparar los string sin normalizar respondi "no se".
La comparacion directa de bytes UTF-8 no trata las letras acentuadas
como sus letras base. Normalizar permite comparar usando malaga y
ostersund, conservando los nombres originales al mostrarlos.

## Opcion 2: lista de adyacencias

Se ordenan alfabeticamente las ciudades y sus vecinos con Heap Sort.
Cada conexion muestra el tiempo h:mm y la distancia en km para ambos
medios. Un guion indica que el medio no existe.

Ejemplos de la salida:

```text
Akureyri -> Reykjavik (tren - | carro 4:48 388 km)
Amsterdam -> Berlin (tren 3:19 650 km | carro 7:17 657 km), Brussels (tren 2:25 214 km | carro 2:54 208 km), Cologne (tren 3:20 220 km | carro 2:54 208 km)
```

Se genera output602-2.out y se muestran las estadisticas del hash al final.

## Opcion 3: recorridos BFS y DFS

Ambos recorridos consideran una arista cuando existe por tren o carro,
respetan su direccion y visitan los vecinos en orden alfabetico normalizado.

BFS utiliza una cola y muestra el nivel de cada ciudad, que corresponde
al menor numero de tramos desde el inicio, ignorando los pesos.

DFS utiliza una pila y reproduce el preorden recursivo colocando
los vecinos en orden inverso y marcandolos al extraerlos.

Desde Reykjavik se visitaron 3 ciudades:

| Ciudad | Nivel BFS | Orden DFS |
| --- | --- | --- |
| Reykjavik | 0 | 1 |
| Akureyri | 1 | 2 |
| Höfn | 1 | 3 |

Desde Madrid se visitaron 82 de las 85 ciudades.

La ultima ciudad recorrida fue Madrid. Los archivos output602-3.out (BFS)
y output602-4.out (DFS) corresponden a ese inicio. Cada archivo contiene
una ciudad por linea en orden de visita y termina con:

```text
No alcanzables: Akureyri, Höfn, Reykjavik
```

Graz se rechazo como ciudad inexistente. Una entrada vacia hizo
que se solicitara nuevamente un nombre.

## Opcion 4: rutas con Dijkstra

Se ejecuta Dijkstra cuatro veces para cada consulta:

- Tren por kilometros.
- Tren por minutos.
- Carro por kilometros.
- Carro por minutos.

Se muestra la ruta completa, distancia total, tiempo h:mm, numero de
tramos y contadores. Si no existe ruta, se informa con un mensaje claro.

Antes del calculo se solicitan predicciones sobre las rutas y el medio.

Dijkstra utiliza el MinHeap propio con eliminacion perezosa.
Los empates de costo se procesan por orden alfabetico normalizado;
una ruta de costo igual conserva el predecesor encontrado primero.

Los contadores tienen el siguiente significado:

- Push: inserciones al heap, incluyendo la ciudad de origen.
- Pop: extracciones del heap, incluyendo las descartadas.
- Pop descartados: entradas cuyo costo ya fue mejorado.
- Relajaciones exitosas: mejoras de costo que se guardaron.

Se vacia el heap para contar todas las entradas obsoletas.
Por eso los contadores describen la ejecucion completa desde el origen,
no solamente los tramos de la ruta que se muestra.

### Resultados de las pruebas obligatorias

Cada celda contiene kilometros / tiempo h:mm.

| Consulta | Tren por km | Tren por tiempo | Carro por km | Carro por tiempo |
| --- | --- | --- | --- | --- |
| Lisboa -> Helsinki | 4691 / 63:50 | 5642 / 46:51 | 5207 / 55:57 | 5207 / 55:57 |
| Barcelona -> Sevilla | 550 / 5:40 | 1099 / 5:20 | 994 / 9:49 | 994 / 9:49 |
| Sevilla -> Barcelona | 550 / 5:40 | 1099 / 5:05 | 993 / 10:16 | 1056 / 9:20 |
| Madrid -> Dubrovnik | Sin ruta | Sin ruta | 2719 / 32:22 | 2719 / 32:22 |
| Madrid -> Reykjavik | Sin ruta | Sin ruta | Sin ruta | Sin ruta |
| Madrid -> Paris | 1189 / 9:49 | 1739 / 9:23 | 1250 / 13:00 | 1250 / 13:00 |

Barcelona -> Sevilla y Sevilla -> Barcelona tienen resultados diferentes
porque las conexiones son dirigidas y sus valores cambian por sentido.
La ruta de tren mas corta es directa, mientras que la mas rapida pasa por Madrid.

Madrid -> Dubrovnik solamente tiene ruta en carro. Madrid -> Reykjavik
no tiene ruta por ninguno de los dos medios.

Madrid -> Paris se utilizo como caso adicional: la ruta de tren mas corta
pasa por Bordeaux y la mas rapida por Barcelona, Montpellier, Marseille y Lyon.

### Predicciones y contraste

Las predicciones de esta opcion se formularon con ayuda de IA antes
de ejecutar las consultas. Se planteo que el tren podria ser mas rapido
y que las rutas por kilometros y por tiempo podrian ser diferentes.

El tren fue mas rapido en las parejas conectadas por ambos medios.

Las rutas de carro coincidieron para Lisboa -> Helsinki y Madrid -> Dubrovnik,
aunque las hipotesis contemplaban que podrian ser diferentes.

En Sevilla -> Barcelona las rutas corta y rapida de carro si fueron distintas.

### Entradas adicionales

Se comprobo Graz como origen inexistente, una entrada vacia y texto
en el menu. El programa mostro mensajes y permitio volver a intentar.

Madrid -> Madrid mostro:

```text
Origen y destino son la misma ciudad: Madrid. El recorrido tiene 0 km, 0:00 y 0 tramos.
```

## Pruebas automatizadas

Se incluyen casos pequenos con resultados conocidos para las estructuras,
validacion sintetica del CSV, contraste con los datos originales,
ordenamiento, recorridos y Dijkstra.

En Dijkstra se comprueban rutas diferentes por metrica, contadores conocidos,
eliminacion perezosa, medios ausentes, direcciones, empates, tiempos cero,
ciudades iguales y desbordamiento de costos.

Resultado de la ejecucion del paso 4:

```text
[OK] Normalizacion: acentos, mayusculas, espacios y UTF-8
[OK] Hash: colisiones, comparaciones, duplicados y rehash 11 -> 23 -> 47 -> 97
[OK] MinHeap reutilizado sin cambios de Act2.7 (enteros y costo/vertice)
[OK] Grafo manual: dirigido, dos medios, pesos y ciudades validas
[OK] CSV sintetico: reglas de descarte, CRLF, lineas y desbordamiento
[OK] CSV real: 237 leidos, 230 validos, 7 descartados, 85 ciudades
Hash: m=197 n=85 alfa=0.4315 vacias=127 lista_max=3 rehashes=4 promedio_exitoso=1.2000
[OK] Heap Sort: acentos, desempate, posiciones y comparaciones
[OK] Adyacencias: vecinos ordenados, medios ausentes y formato
[OK] BFS: cola, niveles, orden alfabetico y no alcanzables
[OK] DFS: preorden, ciclos, aristas cruzadas y grafo dirigido
[OK] Dijkstra: cuatro variantes, rutas, totales y contadores
[OK] Dijkstra: sin ruta, direccion, empates, tiempo cero y desbordamiento
TODAS LAS PRUEBAS DEL PASO 4 PASARON
```

## Archivos de salida

| Archivo | Contenido |
| --- | --- |
| output602-1.out | Ciudades en orden alfabetico. |
| output602-2.out | Lista de adyacencias ordenada. |
| output602-3.out | BFS desde Madrid y ciudades no alcanzables. |
| output602-4.out | DFS desde Madrid y ciudades no alcanzables. |

## Pendientes para completar la evidencia

- Experimento B.3 con ambas funciones hash, predicciones y resultados.
- Incorporar las evidencias completas de las consultas al repositorio.
- ReflexEvidencia4.pdf con la reflexion individual.
- Agregar el enlace al video de 3 a 5 minutos.

## Video

https://youtu.be/7B_Vm61TTIA
