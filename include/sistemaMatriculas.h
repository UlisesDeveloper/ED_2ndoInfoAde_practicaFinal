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
std::map<int, Estudiante> estudiantes; // ID -> Estudiante
std::set<Asignatura> asignaturas; // Asignaturas únicas
std::map<std::string, std::set<int>> matriculas; // Asignatura -> IDs estudiantes
public:

/**
 * @brief constructor por defecto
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

void eliminarAsignatura(const std::string& nombre);
/* ----- Matrículas ----- */
void matricular(int id, const std::string& asignatura);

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


//creo que es lo que se refiere con el numero 7 tambien pero no lo se hacer por si acaso y si no hace falta no usarlo
bool asignaturasPorEstudiante(int id) const; //ns si ponemos id o nombre o Estudiante directamente Isa o Lucia miradlo

};


#endif