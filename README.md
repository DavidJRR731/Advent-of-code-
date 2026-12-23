# Advent-of-code-
Repositorio para el calendario de adviento 2026 con los problemas a entregar

## Problemas a entregar : 

### Día 1: 
La técnica que se emplea en este problema es el uso de la tabla Hash. Este problema se entrega para que se revise su implementación de tabla Hash. La motivación para entregar este problema es porque es un caso claro de frecuencias donde el uso de la tabla hash evita la búsqueda lineal y repetida. La forma de ejecutarlo es que  una vez estés en  la terminal , tienes que  introducir el problema   y luego poner un salto de línea y ejecutar control z , de esta manera termina la lectura e imprime los resultados por pantalla.

### Día 5: 
La técnica que se emplea en este problema son los Grafos, modelando cada número de la pantalla del microondas como un estado y aplicando un recorrido en anchura (BFS) para obtener los valores distintos alcanzables. Este problema se entrega para que se evalúe el uso de grafos en la exploración de estados. La motivación para elegirlo fue, primero, para la evaluación del uso de grafos , además de que el funcionamiento de los botones encaja bien en una búsqueda por niveles con cola y conjunto de visitados, sin necesitar construir un grafo explícito previo.

### Día 7: 
La técnica que se emplea en este problema son los Árboles, organizando las ubicaciones en un árbol con raíz en SHOVEL y recorriéndolo desde las hojas hasta la raíz para calcular sus coordenadas. La motivación principal fue elegirlo frente a otros como el día 6 porque pensamos que encaja mejor con la estructura del árbol. Para ejecutarlo, puedes pasar el fichero por terminal o lanzar el ejecutable, pegar la entrada, pulsar Enter y ejecutar Ctrl+Z + Enter para mostrar la solución por pantalla.

### Día 11: 
La técnica que se emplea en este problema es Divide y vencerás, mediante una implementación de  Merge Sort para ordenar y fusionar los intervalos solapados o contiguos que se presentan en el problema. Este problema se sube con el objetivo de que sea evaluado por su implementación de Divide y vencerás. La motivación principal de este problema fue que frente a otros ejemplos como el del día 8, en este la implementación de un Divide y Vencerás es más clara para manejar los intervalos, evitando probar de uno en uno por fuerza bruta y reduciendo el número de rangos en cada paso para mantener la eficiencia. La forma de ejecutarlo es que una vez estés en la terminal, insertes el problema y pongas un salto de línea y ejecutes control z para imprimir la solución por pantalla. 

### Día 12: 
La técnica empleada para este problema es la Programación Dinámica, guardando en tablas las distancias mínimas entre las puertas de cada sala por niveles para no tener que expandir todo el mapa. La motivación de resolver este problema es utilizar la Programación Dinámica, ya que no hemos encontrado ningún otro ejercicio que la emplee. Y sí que creemos que es apropiada para este problema.
Para compilarlo , puedes pasar el fichero por terminal o lanzar el ejecutable, poner la entrada, pulsar Enter y ejecutar Ctrl+Z + Enter para mostrar la solución por pantalla.
