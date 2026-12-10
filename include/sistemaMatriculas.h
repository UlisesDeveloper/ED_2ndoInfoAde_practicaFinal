#ifndef SISTEMAMATRICULAS_H
#define SISTEMAMATRICULAS_H


#include "estudiante.h"
#include "asignatura.h"

#include <iostream>
#include <map>
#include <set>
#include <string>

/* =========================
Sistema de Matrículas
========================= */
class SistemaMatriculas {
private:
 /** Mapa de estudiantes identificados por su ID. */
std::map<int, Estudiante> estudiantes; // ID -> Estudiante

/** Conjunto de asignaturas ordenadas por su codigo. */
std::set<Asignatura> asignaturas; // Asignaturas únicas

/** Mapa que relaciona cada asignatura con los IDs
        de sus estudiantes matriculados. */
std::map<std::string, std::set<int>> matriculas; // Asignatura -> IDs estudiantes
public:

/**
 * @brief constructor por defecto
 */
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
 * @brief borrado si esta del estudiante de estudiantes y de las matriculas a las asignaturas correspondientes
 * 
 * 
 * @param id del estudiante a borrar
 * 
 * @return bool diciendo true si se ha borrado o false si no estaba
 */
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
 * @brief Elimina una asignatura y sus matriculas asociadas.
 *
 * @param nombre Codigo identificador de la asignatura.
 */
void eliminarAsignatura(const std::string& nombre);

/**
 * @brief Matricula a un estudiante en una asignatura
 * si existe, tiene plazas disponibles y no esta matriculado.
 *
 * @param id Identificador del estudiante.
 * @param asignatura Codigo de la asignatura.
 */
void matricular(int id, const std::string& asignatura);
/**
 * @brief Elimina la matricula de un estudiante en una asignatura.
 *
 * @param id Identificador del estudiante.
 * @param asignatura Codigo de la asignatura.
 */

void desmatricular(int id, const std::string& asignatura);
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
//creo que es lo que se refiere con el numero 7 tambien pero no lo se hacer por si acaso y si no hace falta no usarlo
bool asignaturasPorEstudiante(int id) const; //ns si ponemos id o nombre o Estudiante directamente Isa o Lucia miradlo

};


#endif