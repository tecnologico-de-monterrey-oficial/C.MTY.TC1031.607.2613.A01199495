# Act 3.2 - Hash Tables

## Datos y entregables

Se utilizó el archivo `Students.csv` proporcionado: 28 matrículas únicas, una
por línea, sin encabezado, con formato `A00000000`. El programa valida el
archivo antes de escribir los reportes. El orden del CSV se conserva y afecta
al sondeo. Los archivos `encadenamiento.out` y `sondeo.out` contienen los seis
pasos ejecutados con estos datos; la tabla siguiente también usa el CSV real.

## Compilación y ejecución

Desde la raíz del repositorio:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act3.2-HashTable/main.cpp -o /tmp/act32
/tmp/act32 Assignments/Act3.2-HashTable/Students.csv
```

También se puede usar el target `Act32HashTable` en CLion, pasando la ruta
absoluta del CSV como argumento. El segundo argumento opcional indica el
directorio de salida; por defecto se usa el directorio del CSV.

El programa ejecuta los seis pasos en orden y escribe `encadenamiento.out` y
`sondeo.out`, además de imprimirlos en pantalla. Genera `comparacion.md` y
actualiza el bloque de resultados de este README si está en el directorio de
salida. Conserva las predicciones. Cada ejecución reemplaza los reportes.

```sh
c++ -std=c++20 -Wall -Wextra -pedantic Assignments/Act3.2-HashTable/tests/HashTests.cpp -o /tmp/act32-tests
/tmp/act32-tests
```

No usar `-DNDEBUG` al probar. También está disponible el target
`Act32HashTests` con CTest.

## Diseño y criterios de conteo

`TablaEncadenamiento` usa `vector<list<string>>`.
`TablaSondeoLineal` usa un arreglo dinámico de casillas (`vector<Casilla>`),
con estados VACIA, OCUPADA y BORRADA. No se usan map, set ni sus variantes
unordered. Las tablas permiten insertar, buscar, eliminar, imprimir, obtener
estadísticas y hacer rehash. `Resultado` contiene éxito, casilla y costo.

En encadenamiento se cuenta cada matrícula comparada: una lista vacía cuesta
cero. En sondeo se cuenta cada casilla inspeccionada, incluyendo la VACIA final.
Las búsquedas e inserciones revisan como máximo m casillas. La inserción
recuerda la primera lápida, pero sigue buscando duplicados hasta una VACIA o
hasta completar una vuelta. No cuenta una escritura como un sondeo adicional.
En una búsqueda fallida por sondeo, la casilla devuelta es m (centinela).

El modo sin lápidas se ejecuta sobre una copia independiente de la carga
inicial, con las mismas bajas en orden. Es deliberadamente incorrecto y se
usa solo para comparar búsquedas; no contamina los pasos 4 a 6.

Las estadísticas se calculan sobre el estado actual:

- n cuenta matrículas activas; α = n/m excluye lápidas.
- Vacías cuenta listas sin nodos o casillas VACIA, según la representación.
- Colisiones cuenta las matrículas adicionales que comparten origen hash:
  suma de max(0, cantidad con ese hash − 1). No es un contador histórico de
  choques ni de sondeos; permite comparar ambas tablas con el mismo criterio.
- El bloque máximo incluye OCUPADAS y BORRADAS, es circular y no excede m.
- El promedio exitoso busca cada matrícula activa una vez y promedia su costo.
  No se reporta este promedio para la tabla experimental incorrecta.

El rehash recorre de 0 a m−1, y cada lista de principio a fin, e inserta en
una tabla nueva con la misma función hash. No copia lápidas. El sondeo rechaza
capacidades menores que n y conserva la tabla anterior si se rechazan.

## Predicciones previas a ejecutar el archivo original

Estas hipótesis se registraron antes de ejecutar el CSV y se conservan para
contrastarlas con los resultados. Son predicciones de esta implementación,
no una atribución de reflexión personal al alumno.

1. **Paso 1:** espero peor promedio en sondeo lineal: con 28/31 ≈ 0.9032,
   las colisiones pueden unir bloques largos y desplazar muchas matrículas.
2. **Paso 3:** como hipótesis de prueba, predigo que las cinco matrículas que
   deberían seguir inscritas podrían fallar sin lápidas si sus cadenas cruzan
   las bajas. El número exacto depende de las matrículas y del orden original;
   el conteo de falsos negativos permite contrastar esta hipótesis. A01287161 debe estar
   ausente y no cuenta como fallo incorrecto de búsqueda.
3. **Polinomial con m=31:** espero mala distribución. Al calcular
   `h = (31*h + carácter) mod 31`, cada iteración elimina el aporte anterior:
   solo queda el código ASCII del último dígito módulo 31. Hay como máximo
   diez orígenes distintos. Si el resultado parece sorprendente, esta identidad
   explica por qué incluir todos los caracteres en el bucle no basta.

## Función hash propia

Propongo mezclar el número de matrícula antes del módulo:

```text
x = numero * 2654435761
x = x XOR (x >> 16)
x = x * 2246822519
x = x XOR (x >> 13)
h = x mod m
```

Se usan enteros sin signo de 64 bits; el desbordamiento está definido módulo
2^64. La idea combina multiplicaciones por constantes impares con mezclas de
bits altos y bajos para reducir patrones de números cercanos. Se inspira en
mezclas multiplicativas, no es criptográfica y no garantiza mejorar al módulo
para este grupo. Su calidad se decidirá con los resultados, no por su aspecto.
La polinomial utiliza todos los caracteres, incluida la A, con códigos ASCII.

## Resultados y tabla de funciones hash

<!-- RESULTADOS_INICIO -->

Falsos negativos sin lápidas en paso 3: **5**.

Promedio encadenamiento, paso 1 → 5: 1.53571 → 1.5. Sondeo: 2.82143 → 2.82143.

n, paso 1 → 5: 28 → 28.

Tabla calculada con las 28 matrículas originales, sin bajas. Se separan las columnas de vacías porque difieren entre representaciones.

| Función | m | Vacías enc. | Vacías sondeo | Lista más larga | Bloque más largo | Promedio enc. | Promedio sondeo |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Número mod m | 31 | 14 | 3 | 4 | 26 | 1.53571 | 2.82143 |
| Número mod m | 67 | 42 | 39 | 2 | 4 | 1.10714 | 1.17857 |
| Polinomial base 31 (con A) | 31 | 21 | 3 | 7 | 28 | 2.53571 | 10.6786 |
| Polinomial base 31 (con A) | 67 | 42 | 39 | 2 | 6 | 1.10714 | 1.10714 |
| Mezcla propia | 31 | 9 | 3 | 3 | 25 | 1.25 | 1.71429 |
| Mezcla propia | 67 | 46 | 39 | 3 | 7 | 1.28571 | 1.32143 |

<!-- RESULTADOS_FIN -->

## Respuestas

**¿Por qué fallan búsquedas sin lápidas?** Una VACIA señala el final de una
cadena de sondeo. Vaciar una casilla intermedia oculta elementos desplazados
que siguen después. BORRADA conserva la continuidad. En encadenamiento se
recorre directamente la lista del hash y eliminar un nodo no interrumpe el
acceso a los demás.

**¿Por qué puede costar mucho buscar A01287161 tras su baja?** No basta con
visitar su antigua casilla: una lápida no prueba ausencia. Hay que seguir
hasta una VACIA o completar la vuelta. Con cientos de bajas pueden persistir
bloques largos aunque n y α disminuyan. Un rehash limpia las lápidas.
Con este CSV cuesta **21 sondeos**, desde la casilla 10 hasta la VACIA en
30, incluida esta última; en encadenamiento cuesta 0 comparaciones porque su
lista quedó vacía.

**¿Qué pasa si se inserta A00846007 en la primera lápida sin seguir?** Si ya
está más adelante en el bloque, se crea un duplicado. La implementación sigue
buscando antes de decidir la inserción y devuelve NO si la encuentra. En
este escenario, A00846007 está en la casilla 18; usar inmediatamente la
lápida de la 17 crearía un duplicado. Se rechaza tras 2 sondeos.

**¿Qué método se degrada más con α=0.90?** Se espera mayor degradación del
sondeo lineal por agrupamiento primario: los bloques atraen nuevas colisiones
y se fusionan. Encadenamiento puede tener listas largas, pero no ocupa
casillas vecinas. Con 28/67 ≈ 0.4179 hay más espacio; el rehash también elimina
lápidas. La mejora concreta depende de la función y los datos. Tener el mismo
n después de bajas y altas no garantiza el mismo promedio: cambian los hashes,
las posiciones y las lápidas. El programa compara los promedios de ambos pasos.

**¿Qué hace buena una función hash?** Debe dispersar las matrículas usando
los dígitos variables y evitando concentraciones. Al comparar las filas
calculadas: para encadenamiento interesan menos listas largas y menor promedio;
para sondeo, bloques cortos y menor promedio. Sin bajas, las vacías del sondeo
siempre son m−28, por lo que ese dato solo no evalúa la función. La polinomial
con m=31 usa como máximo diez orígenes y deja al menos 21 listas vacías; esa
concentración es una limitación demostrable. Con m=31, la mezcla propia mejora el promedio de encadenamiento de 1.53571
a 1.25 y el de sondeo de 2.82143 a 1.71429. Sin embargo, con m=67 empeora
frente al módulo: 1.28571 frente a 1.10714 en encadenamiento y 1.32143 frente
a 1.17857 en sondeo. Por ello no hay una mejora universal para estas matrículas.


## Contraste de predicciones y conclusiones

- **Paso 1:** se confirmó el peor promedio del sondeo: 2.82143 frente a
  1.53571 comparaciones en encadenamiento. Su bloque máximo ocupa 26 casillas.
- **Paso 3:** las cinco matrículas aún inscritas producen falsos negativos
  sin lápidas, como se planteó en la hipótesis. Las seis consultas devuelven
  ausencia en ese modo, pero A01287161 sí estaba dada de baja y su ausencia
  es correcta. Con lápidas se encuentran las otras cinco.
- **Paso 5:** ambas tablas vuelven a n=28. El promedio de encadenamiento
  disminuye de 1.53571 a 1.5; el de sondeo permanece en 2.82143. Permanece
  una lápida en la casilla 21, aunque el número de alumnos es el mismo.
- **Paso 6:** el rehash a 67 elimina la lápida. Los promedios quedan en
  1.10714 y 1.17857, respectivamente, y el bloque máximo baja de 26 a 4.
- **Polinomial:** con m=31 se confirmó la concentración en diez orígenes:
  21 listas vacías, lista máxima de 7 y bloque de 28. El promedio de sondeo
  sube a 10.6786. No contradice la predicción: el módulo anula cada término
  anterior. Con m=67 esa degeneración desaparece y ambos promedios son
  1.10714.

La comparación de funciones reinicia las tablas y carga las 28 matrículas
originales sin bajas. El paso 6, en cambio, usa las matrículas que quedan
después de las bajas y altas. Son experimentos diferentes aunque algunos
resultados coincidan.
