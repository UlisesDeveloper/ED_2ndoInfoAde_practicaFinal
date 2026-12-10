TRABAJO FINAL SISTEMA MATRICULAS 2NDO INFO ADE ESTRUCTURA DE DATOS UGR

Integrantes del Equipo: Isabel Maria Diaz Lopez, Lucia Bermudez Mellado y Ulises Romero López

Descripción del proyecto

El objetivo de nuestra práctica es desarrollar un sistema de gestión de matrículas universitarias que permita gestionar estudiantes,
asignaturas y sus correspondientes matrículas. El programa funciona mediante un menú interactivo desde el que podemos realizar las 
distintas operaciones.

Para organizar el código hemos utilizado tres clases principales:
- Estudiante: almacena el identificador y el nombre de cada estudiante.
- Asignatura: almacena el código, nombre, número de créditos, cuatrimestre y número máximo de alumnos de cada asignatura.
- SistemaMatriculas: se encarga de gestionar los estudiantes, las asignaturas, las matrículas y las listas de espera, y realizar 
las distintas consultas y estadísticas.
Como funcionalidades adicionales, hemos incorporado un sistema de listas de espera para las asignaturas que no tienen plazas disponibles 
y un apartado de estadísticas que permite conocer el número de matrículas y consultar un ranking de las asignaturas según su número de 
matriculados

JUSTIFICACIÓN DE LAS ESTRUCTURAS DE DATOS

- Map: Lo hemos utilizado para relacionar los estudiantes con su ID y las asignaturas con sus matrículas y listas de espera. Nos permite realizar 
búsquedas eficientes y mantener los elementos ordenados por su clave.

- Set: Lo hemos elegido para evitar asignaturas y matrículas duplicadas, además de mantener los elementos ordenados automáticamente.

- Deque: Lo utilizamos para las listas de espera, respetando el orden de llegada de los estudiantes. A diferencia de queue, también nos permite eliminar 
estudiantes de cualquier posición de la lista.

- Vector: Lo hemos utilizado para guardar temporalmente el código de cada asignatura y su número de matriculados, pudiendo ordenar los resultados
 mediante sort() y obtener así el ranking.


JUSTIFICACIÓN DEL OPERADOR <

En Estudiante comparamos por el ID y en Asignatura por su código, ya que ambos son identificadores únicos, el nombre de cada uno pofria causar problemas ya que
no prohibimos repetir los nombres. En el caso de Asignatura, este operador 
permite al set ordenarlas y evitar duplicados. En Estudiante, el map ordena directamente por su clave.


PRUEBAS DE FUNCIONAMIENTO

1. Matrícula duplicada: hemos intentado matricular dos veces al mismo estudiante en SEM y el programa no lo permite.

2. Baja de estudiante: hemos eliminado a un estudiante matriculado y comprobado que desaparece de sus matrículas.

3. Información inexistente: hemos consultado el estudiante con ID 99 y el programa nos indica que no existe.

4. Listados: los 10 estudiantes aparecen ordenados por ID y las 5 asignaturas por código.

5. Lista de espera: hemos intentado matricular a tres estudiantes en SEM, que solo tiene dos plazas, y el tercero pasa a la lista de espera.

6. Liberación de plaza: al dar de baja a un estudiante matriculado, entra automáticamente el que estaba esperando.

7. Estadísticas: con dos matriculados en EDD y uno en BD obtenemos un total de tres matrículas, una media de 0,6 y el ranking correctamente ordenado.

8. Actualización de estadísticas: al desmatricular a un estudiante, el total baja a dos matrículas y la media a 0,4.

Todas estas pruebas han funcionado correctamente.


ANÁLISIS DE EFICIENCIA Y ESCALABILIDAD

Tanto map como set permiten realizar búsquedas e inserciones con una eficiencia O(log n).

En deque, añadir un estudiante al final o eliminar al primero tiene una eficiencia O(1), mientras que buscar a un estudiante concreto es O(n).

En vector, utilizamos sort() para ordenar las estadísticas, con una eficiencia O(n log n), siendo n el número de asignaturas.

Las estructuras elegidas nos permiten trabajar con una gran cantidad de datos sin tener que recorrerlos todos en cada búsqueda. Sin embargo, 
algunas operaciones, como dar de baja a un estudiante o consultar sus asignaturas, requieren recorrer las asignaturas, por lo que su coste aumenta 
çcon el tamaño del sistema.

COMPILACION Y EJECUCION

Para compilar el programa hemos utilizado un Makefile, que nos facilita la compilación de los distintos archivos del proyecto sin tener que hacerlo 
de forma individual.

Al iniciar el programa desde la carpeta principal del proyecto, se cargan automáticamente los estudiantes y las asignaturas de los ficheros que se
encuentran en la carpeta `data`. Una vez cargados los datos, aparece un menú desde el que podemos acceder a las distintas funcionalidades del sistema.

Para documentar el código hemos utilizado Doxygen, añadiendo comentarios en los archivos `.h` y configurando el Doxyfile. La documentación se genera 
mediante el comando `doxygen Doxyfile` y se puede consultar abriendo el archivo `html/index.html` desde el navegador.





REPARTO DEL TRABAJO
Isabel María Díaz López: He realizado de las funciones de desmatriculación, consulta de asignaturas por estudiante y revisión de la baja de estudiantes.
También ha realizado la documentación mediante Doxygen, la configuración del Doxyfile, la justificación de las estructuras de datos y los operadores de comparación,
y la documentación de las pruebas de funcionamiento.

Lucía Bermúdez Mellado: He hecho las funciones de matriculación y eliminación de asignaturas, la implementación del menú interactivo, 
el control de errores, la carga de datos desde los ficheros, el Makefile y el análisis de eficiencia y escalabilidad.

Ulises Romero López: Me he encargado del diseño e implementación inicial de los TDA Estudiante, Asignatura y una gran parte de metodos del SistemaMatriculas,
así como del desarrollo de las funcionalidades restantes del sistema.

Juntos hemos trabajado en los módulos opcionales, la integración del código y la revisión del funcionamiento general del programa.

USO DE LA INTELIGENCIA ARTIFICIAL:
- Ulises:
Explicacion del makepair para añadir entradas
Explicacion de la diferencia ente el .sort de metodo y el sort() del algorithm
Tests brute force con 30000 entradas con github copilot para comprobar la integridad del programa
Recordatorio de los emplace 
Resolver conflictos de git con github copilot
- Isabel:
Ayuda para el doxygen
Ayuda con la descripcion de algunos TDA's su @brief y sus @details sobretodo en desmatricular
Mejoras de formado del readme.txt
- Lucia:
Ayuda para TDA's de matricula.
Explicacion de mi idea sobre la cola de espera y pequeñas dudas sobre comprobacion de mi implementación.
Creacion del makefile


INCISO:
No hemos puesto main page en el doxygen por lo de que habia que hacer un readme.txt hemos creido que esto es la sustitucion de la main page, pero igualmente sigue
perfectamente la barra del tope para ver las clases y sus tdas completos

