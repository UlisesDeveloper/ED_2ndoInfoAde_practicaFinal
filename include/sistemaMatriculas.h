#ifndef SISTEMAMATRICULAS_H
#define SISTEMAMATRICULAS_H


#include "estudiante.h"
#include "asignatura.h"

#include <iostream>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

/**
 * @brief resultado posible al intentar matricular a un estudiante
 */
enum class ResultadoMatricula {
    MATRICULADO,             ///< se ha matriculado correctamente
    EN_LISTA_ESPERA,         ///< la asignatura estaba llena y pasa a la lista de espera
    YA_MATRICULADO,          ///< ya estaba matriculado en esa asignatura
    YA_EN_LISTA_ESPERA,      ///< ya estaba esperando plaza en esa asignatura
    ESTUDIANTE_INEXISTENTE,  ///< no existe ningun estudiante con ese ID
    ASIGNATURA_INEXISTENTE   ///< no existe ninguna asignatura con ese codigo
};

/* =========================
Sistema de Matrículas
========================= */
/**
 * @brief Sistema de gestion de matriculas universitarias.
 *
 * Permite gestionar estudiantes, asignaturas,
 * matriculas y listas de espera.
 */
class SistemaMatriculas {
private:
 /** Mapa de estudiantes identificados por su ID. */
std::map<int, Estudiante> estudiantes; // ID -> Estudiante

/** Conjunto de asignaturas ordenadas por su codigo. */
std::set<Asignatura> asignaturas; // Asignaturas únicas

/** Mapa que relaciona cada asignatura con los IDs
        de sus estudiantes matriculados. */
std::map<std::string, std::set<int>> matriculas; // Asignatura -> IDs estudiantes
/**
 * lista de espera de las asignaturas
 */
std::map<std::string, std::deque<int>> listaEspera; // Asignatura -> IDs esperando plaza (FIFO)


/**
 * @brief mientras haya plazas libres en la asignatura, matricula a los primeros de su lista de espera
 *
 * Hay que llamarla cada vez que se libera una plaza (baja de estudiante, desmatricular...).
 *
 * @param codigo codigo de la asignatura
 */
void promoverDeEspera(const std::string& codigo);

//sistema de comparacion para el sort, criterio de comparacion mas bien 
/**
 * @brief criterio de comparacion para el sort denro de mostrarEstadistica
 * 
 * @param a primer argumento a comparar
 * @param b segundo argumento a comparar
 * 
 * @return bool de resultado de comparacion
 * 
 */
static bool compararEstadisticas(const pair<string, int>& a, const pair<string, int>& b);
public:

/**
 * @brief Sistema de gestion de matriculas universitarias.
 *
 * Permite gestionar estudiantes, asignaturas y las
 * matriculas de los estudiantes en las asignaturas.
 */
SistemaMatriculas();

//no tiene demasiado sentido un constructor de parametros




/* ----- Gestión de estudiantes ----- */
/**
 * @brief comprobar si esta el Estudiante y crearlo si no esta
 * 
 * 
 * @param id del estudiante a buscar
 * @param nombre del estudiante a buscar
 * 
 * @return bool diciendo false si ya estaba o true si se ha añadido
 */
bool altaEstudiante(int id, const std::string& nombre);
/**
 * @brief Elimina un estudiante del sistema y de todas
 * las asignaturas en las que esta matriculado.
 *
 * @param id Identificador del estudiante.
 *
 * @return true si se elimina correctamente,
 * false si el estudiante no existe.
 */
bool bajaEstudiante(int id);

/* ----- Gestión de asignaturas ----- */

/**
 * @brief crea la asignatura con un nombre y se le asigna id automatico
 * 
 * 
 * @param a referencia constante de asignatura para poner una asignatura ya hecha o simplemente una con constructor de parametros
 * 
 * @return bool diciendo false si se ha borrado o false si no estaba
 */
bool crearAsignatura(const Asignatura& a); //uso instancia ya que como tiene constructor de aprametros que sea solo un Asignatura("datos")

/**
 * @brief elimina la asignatura del set y su entrada en el map de matriculas
 *
 * @param codigo codigo de la asignatura a eliminar
 *
 * @return bool true si se ha eliminado, false si no existia
 */
bool eliminarAsignatura(const std::string& codigo);
/* ----- Matrículas ----- */
/**
 * @brief matricula a un estudiante en una asignatura; si esta llena, lo pone en su lista de espera
 *
 * maxAlumnos <= 0 se interpreta como sin limite.
 *
 * @param id del estudiante
 * @param asignatura codigo de la asignatura
 *
 * @return ResultadoMatricula que indica que ha ocurrido (matriculado, en espera, error...)
 */
ResultadoMatricula matricular(int id, const std::string& asignatura);

/**
 * @brief Elimina la matricula de un estudiante en una asignatura.
 *
 * @param id Identificador del estudiante.
 * @param asignatura Codigo de la asignatura.
 */
void desmatricular(int id, const std::string& asignatura);
/* ----- Carga desde ficheros ----- */
/**
 * @brief lee estudiantes de un fichero (una linea por estudiante: "id nombre") y los da de alta
 *
 * Los estudiantes con un ID ya existente se ignoran.
 *
 * @param ruta ruta del fichero
 *
 * @return int numero de estudiantes dados de alta, o -1 si no se ha podido abrir el fichero
 */
int cargarEstudiantes(const std::string& ruta);
/**
 * @brief lee asignaturas de un fichero (por asignatura: linea con el codigo, linea con el nombre
 * y linea con "creditos cuatrimestre maxAlumnos") y las crea
 *
 * Las asignaturas con un codigo ya existente se ignoran.
 *
 * @param ruta ruta del fichero
 *
 * @return int numero de asignaturas creadas, o -1 si no se ha podido abrir el fichero
 */
int cargarAsignaturas(const std::string& ruta);
/* ----- Consultas ----- */


/**
 * @brief cout de todos los estudiantes

 */
void listarEstudiantes() const;
/**
 * @brief cout de todos las asignaturas

 */
void listarAsignaturas() const;
/**
 * @brief cout de todos los estudiantes en asignatura dada
 * 
 * @param asignatura la de la cual se lista los estudiantes
 */
void estudiantesPorAsignatura(const std::string& asignatura) const;

/**
 * @brief Muestra las asignaturas en las que esta matriculado
 * un estudiante.
 *
 * @param id Identificador del estudiante.
 *
 * @return true si tiene alguna asignatura matriculada,
 * false si no existe o no tiene matriculas.
 */
bool asignaturasPorEstudiante(int id) const;

/**
 * @brief cout de los estudiantes que esperan plaza en una asignatura, por orden de llegada
 *
 * @param asignatura codigo de la asignatura
 */
void listarListaEspera(const std::string& asignatura) const;


/**
 * @brief mostrador de estadisticas generales de matriculacion.
 *
 * @details Muestra el numero de estudiantes, asignaturas, matriculas totales, media y ranking de asignaturas segun el num de matriculados.
 */
void mostrarEstadisticas() const;



};


#endif