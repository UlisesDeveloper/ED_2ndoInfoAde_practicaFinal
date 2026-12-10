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
 *
 * Almacena su identificador unico y su nombre.
 */
class Estudiante {
private:
/** Identificador unico del estudiante. */

int id;
/** Nombre completo del estudiante. */
string nombre;
public:

/**
 * @brief constructor por defecto
 * 
 * @details pone todo o vacio o a 0
 */
Estudiante();
/**
 * @brief Constructor por parametros.
 *
 * @param id Identificador del estudiante.
 * @param nombre Nombre del estudiante.
 */
Estudiante(int id, const string& nombre)
: id(id), nombre(nombre) {}

/**
 * @brief Constructor de copia.
 *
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
 * @brief Compara dos estudiantes mediante su identificador.
 *
 * @param otro Estudiante con el que se realiza la comparacion.
 *
 * @return true si el ID del estudiante actual es menor
 * que el del otro estudiante, false en caso contrario.
 */
bool operator<(const Estudiante& otro) const;


/**
 * @brief muestra en consola informacion del estudiante (variables de esta)
 * 
 * @details wrapper en funcion del operador <<
 * 
 */
void mostrar() const ;
/**
 * @brief Sobrecarga del operador de entrada >>.
 *
 * @param is Flujo de entrada del que se leen los datos.
 * @param a Estudiante en el que se almacenan los datos.
 *
 * @details Lee el identificador y el nombre completo del estudiante.
 *
 * @return Referencia al flujo de entrada.
 */
friend istream& operator>>(istream& is, Estudiante& a);
/**
 * @brief Sobrecarga del operador de salida <<.
 *
 * @param os Flujo de salida en el que se escriben los datos.
 * @param a Estudiante cuya informacion se muestra.
 *
 * @return Referencia al flujo de salida.
 */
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