#include "sistemaMatriculas.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

/* =========================
Funciones auxiliares de entrada
========================= */

/**
 * @brief pide un entero por consola y repite hasta que el usuario escribe uno valido
 *
 * @param mensaje texto que se muestra al usuario
 *
 * @return int el entero leido
 */
int leerEntero(const string& mensaje) {
    int n;
    cout << mensaje;
    while (!(cin >> n)) {
        cin.clear(); // quita el estado de error de cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // descarta lo escrito
        cout << "Entrada no valida. " << mensaje;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // descarta el salto de linea
    return n;
}

/**
 * @brief pide una linea de texto (puede tener espacios) y repite si esta vacia
 *
 * @param mensaje texto que se muestra al usuario
 *
 * @return string el texto leido
 */
string leerTexto(const string& mensaje) {
    string s;
    cout << mensaje;
    getline(cin, s);
    while (s.empty()) {
        cout << "No puede estar vacio. " << mensaje;
        getline(cin, s);
    }
    return s;
}

/**
 * @brief muestra las opciones del menu
 */
void mostrarMenu() {
    cout << "\n===== SISTEMA DE MATRICULAS =====\n"
         << "1. Alta de estudiante\n"
         << "2. Baja de estudiante\n"
         << "3. Crear asignatura\n"
         << "4. Eliminar asignatura\n"
         << "5. Matricular estudiante en asignatura\n"
         << "6. Desmatricular estudiante\n"
         << "7. Listar estudiantes\n"
         << "8. Listar asignaturas\n"
         << "9. Estudiantes de una asignatura\n"
         << "10. Asignaturas de un estudiante\n"
         << "11. Lista de espera de una asignatura\n"
         << "12. Mostrar estadisticas de matriculacion\n"
         << "0. Salir\n";
}

/**
 * @brief carga los estudiantes y las asignaturas desde los ficheros de la carpeta data/
 *
 * Las rutas son relativas, asi que el programa hay que ejecutarlo desde la raiz del proyecto.
 *
 * @param sistema sistema al que se anaden los datos
 */
void cargarDatos(SistemaMatriculas& sistema) {
    int estudiantes = sistema.cargarEstudiantes("data/estudiantes.txt");
    if (estudiantes < 0)
        cout << "No se ha podido abrir data/estudiantes.txt\n";
    else
        cout << "Estudiantes cargados: " << estudiantes << '\n';

    int asignaturas = sistema.cargarAsignaturas("data/asignaturas.txt");
    if (asignaturas < 0)
        cout << "No se ha podido abrir data/asignaturas.txt\n";
    else
        cout << "Asignaturas cargadas: " << asignaturas << '\n';
}

/*
Programa principal
*/
int main() {
    SistemaMatriculas sistema;
    cargarDatos(sistema);

    int opcion;
    do {
        mostrarMenu();
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case 1: {
                int id = leerEntero("ID del estudiante: ");
                string nombre = leerTexto("Nombre: ");
                if (sistema.altaEstudiante(id, nombre))
                    cout << "Estudiante dado de alta.\n";
                else
                    cout << "Ya existe un estudiante con ese ID.\n";
                break;
            }
            case 2: {
                int id = leerEntero("ID del estudiante: ");
                if (sistema.bajaEstudiante(id))
                    cout << "Estudiante dado de baja.\n";
                else
                    cout << "No existe ese estudiante.\n";
                break;
            }
            case 3: {
                string codigo = leerTexto("Codigo: ");
                string nombre = leerTexto("Nombre: ");
                int creditos = leerEntero("Creditos: ");
                int cuatrimestre = leerEntero("Cuatrimestre (1-8): ");
                int maxAlumnos = leerEntero("Maximo de alumnos (0 = sin limite): ");
                if (sistema.crearAsignatura(Asignatura(codigo, nombre, creditos, cuatrimestre, maxAlumnos)))
                    cout << "Asignatura creada.\n";
                else
                    cout << "Ya existe una asignatura con ese codigo.\n";
                break;
            }
            case 4: {
                string codigo = leerTexto("Codigo de la asignatura: ");
                if (sistema.eliminarAsignatura(codigo))
                    cout << "Asignatura eliminada.\n";
                else
                    cout << "No existe esa asignatura.\n";
                break;
            }
            case 5: {
                int id = leerEntero("ID del estudiante: ");
                string codigo = leerTexto("Codigo de la asignatura: ");
                switch (sistema.matricular(id, codigo)) {
                    case ResultadoMatricula::MATRICULADO:
                        cout << "Matricula realizada.\n";
                        break;
                    case ResultadoMatricula::EN_LISTA_ESPERA:
                        cout << "Asignatura completa: el estudiante pasa a la lista de espera.\n";
                        break;
                    case ResultadoMatricula::YA_MATRICULADO:
                        cout << "El estudiante ya esta matriculado en esa asignatura.\n";
                        break;
                    case ResultadoMatricula::YA_EN_LISTA_ESPERA:
                        cout << "El estudiante ya esta en la lista de espera de esa asignatura.\n";
                        break;
                    case ResultadoMatricula::ESTUDIANTE_INEXISTENTE:
                        cout << "No existe ese estudiante.\n";
                        break;
                    case ResultadoMatricula::ASIGNATURA_INEXISTENTE:
                        cout << "No existe esa asignatura.\n";
                        break;
                }
                break;
            }
            case 6: {
                int id = leerEntero("ID del estudiante: ");
                string codigo = leerTexto("Codigo de la asignatura: ");
                sistema.desmatricular(id, codigo);
                break;
            }
            case 7:
                sistema.listarEstudiantes();
                break;
            case 8:
                sistema.listarAsignaturas();
                break;
            case 9: {
                string codigo = leerTexto("Codigo de la asignatura: ");
                sistema.estudiantesPorAsignatura(codigo);
                break;
            }
            case 10: {
                int id = leerEntero("ID del estudiante: ");
                sistema.asignaturasPorEstudiante(id);
                break;
            }
            case 11: {
                string codigo = leerTexto("Codigo de la asignatura: ");
                sistema.listarListaEspera(codigo);
                break;
            }
            case 12: {
                sistema.mostrarEstadisticas();
                break;
            }
            case 0:
                cout << "Hasta luego.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    return 0;
}
