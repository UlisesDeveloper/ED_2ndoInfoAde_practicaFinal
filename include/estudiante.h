#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H


#include <iostream>
#include <string>


using namespace std;
/* =========================
Clase Estudiante
========================= */

/**
 * @brief Representa un estudiante del sistema de matriculas.
 */
class Estudiante {
private:
/** Identificador unico del estudiante. */
int id;
// NS si pongo mas informacion por si acaso para hacer mas detallado el informe
/** Nombre del estudiante. */
string nombre;
public:

/**
 * @brief constructor por defecto
 * 
 * @details pone todo o vacio o a 0
 */
Estudiante();
/**
 * @brief constructor por copia
 * 
 * @param id id a copiar
 * @param nombre nombre a copiar
 */
Estudiante(int id, const string& nombre)
: id(id), nombre(nombre) {}

/**
 * @brief constructor por copia
 * @param a Estudiante del que se copian los datos.
 */
Estudiante(const Estudiante& a);


/**
 * @brief getter del id
 * 
 * @return int del id
 */
int getId() const;

/**
 * @brief getter del nombre
 * 
 * @return string nombre
 */
string getNombre() const;

/**
 /**
 * @brief Compara dos estudiantes mediante sus identificadores.
 * @param otro Estudiante con el que se realiza la comparacion.
 * @return true si el ID actual es menor que el del otro
 * estudiante, false en caso contrario.
 */
 
bool operator<(const Estudiante& otro) const;


/**
 * @brief muestra en consola informacion del estudiante (variables de esta)
 * 
 * @details wrapper en funcion del operador <<
 * 
 
 */
void mostrar() const ;

friend istream& operator>>(istream& is, Estudiante& a);
friend ostream& operator<<(ostream& os, const Estudiante& a);
};


/**
 * @brief sobrecarga del operador de entrada >>
 * 
 * @param is istream para la entrada constante
 * 
 * @param a referencia a estudiante para insertarle los datos
 * 
 * 
 * @details he asumido que el formato es
 *          ID
 *          NOMBRE_ALUMNO
 * 
 * @return istream& referencia al mismo istream para poder hacer varios en la misma linea
 * 
 */
istream& operator>>(istream& is, Estudiante& a);

/**
 * @brief sobrecarga del operador de salida <<
 * 
 * @param os ostream para la salida constante
 * 
 * @param a referencia constante a estudiante para extraer los datos
 * 
 * @return ostream& referencia al mismo ostream para poder hacer varias en la misma linea
 * 
 */
ostream& operator<<(ostream& os, const Estudiante& a);

#endif