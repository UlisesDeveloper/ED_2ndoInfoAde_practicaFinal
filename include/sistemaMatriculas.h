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
std::set<std::string> asignaturas; // Asignaturas únicas
std::map<std::string, std::set<int>> matriculas; // Asignatura -> IDs estudiantes
public:
/* ----- Gestión de estudiantes ----- */
void altaEstudiante(int id, const std::string& nombre);
void bajaEstudiante(int id);
/* ----- Gestión de asignaturas ----- */
void crearAsignatura(const std::string& nombre);
void eliminarAsignatura(const std::string& nombre);
/* ----- Matrículas ----- */
void matricular(int id, const std::string& asignatura);

void desmatricular(int id, const std::string& asignatura);
/* ----- Consultas ----- */
void listarEstudiantes() const;
void listarAsignaturas() const;
void estudiantesPorAsignatura(const std::string& asignatura) const;
};


#endif