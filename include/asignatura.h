#ifndef ASIGNATURA_H
#define ASIGNATURA_H


#include <iostream>
#include <map>
#include <set>
#include <string>




using namespace std;
/* =========================
Asignatura
========================= */
/**
 * @brief Representa una asignatura del sistema de matriculas.
 *
 * Almacena el codigo, nombre, numero de creditos,
 * cuatrimestre y numero maximo de alumnos.
 */
class Asignatura {
private:
//el codigo de asignatura es una string porque es principalmente numeros pero si hay una asignatura del mismo nombre para dobles grados ponemos una d al final o algo asi
/** Codigo unico de la asignatura. */
string codigoAsignatura;
/** Nombre de la asignatura. */
string nombreAsignatura;
/** Numero de creditos de la asignatura. */
/** Cuatrimestre en el que se imparte la asignatura. */
/** Numero maximo de alumnos matriculados. */
int numCreditos, cuatrimestre, maxAlumnos;
public:

/**
 * @brief constructor por defecto
 * 
 * @details pone todo o vacio o a 0
 */
Asignatura();


/**
 * @brief constructor por parametros
 * 
 * @param codeAsign codigo 
 * @param nomAsign nombre 
 * @param numCreds num de creditos
 * @param cuatrs cuatrimestres
 * @param maxAls maximo Alumnos
 * 
 */
Asignatura(string codeAsign, string nomAsign, int numCreds, int cuatrs, int maxAls);


/**
 * @brief constructor de copia
 * 
 * @param a referencia constante del que se va a copiar
 * 
 */
Asignatura(const Asignatura& a);
/**
 * @brief getter de codigo de la asignatura
 * 
 * @return string codigo asignatura
 * 
 */
string getCodigoAsignatura() const;
/**
 * @brief getter del nombre de la asignatura
 * 
 * @return string nombre asignatura
 * 
 */
string getNombreAsignatura() const;
/**
 * @brief getter de num de creditos
 * 
 * @return int num creditos
 * 
 */
int getNumCreditos() const;
/**
 * @brief getter de cuatrimestre
 * 
 * @return int cuatrimestre
 * 
 */
int getCuatrimestre() const;
/**
 * @brief getter de max Alumnos
 * 
 * @return int max alumnos
 * 
 */
int getMaxAlumnos() const;


/**
 * @brief Compara dos asignaturas mediante su codigo.
 *
 * @details Permite ordenar las asignaturas dentro del set
 * e identificar asignaturas con el mismo codigo.
 *
 * @param a Asignatura con la que se realiza la comparacion.
 *
 * @return true si el codigo de la asignatura actual
 * es menor que el de a, false en caso contrario.
 */

bool operator<(const Asignatura& a) const;


/**
 * @brief Muestra en consola la informacion de la asignatura.
 *
 * @details Utiliza el operador de salida <<.
 */
void mostrar() const;

friend istream& operator>>(istream& is, Asignatura& a);
friend ostream& operator<<(ostream& os, const Asignatura& a);
};

/**
 * @brief sobrecarga del operador de entrada >>
 * 
 * @param is istream para la entrada constante
 * 
 * @param a referencia a asignatura para insertarle los datos
 * 
 * 
 * @details he asumido que el formato es
 *          CODIGO
 *          NOMBRE_ASIGNATURA
 *          NUM_CREDS CUATRIMESTRE MAXALUMNOS
 * 
 * @return istream& referencia al mismo istream para poder hacer varios en la misma linea
 * 
 */
istream& operator>>(istream& is, Asignatura& a);

/**
 * @brief sobrecarga del operador de salida <<
 * 
 * @param os ostream para la salida constante
 * 
 * @param a referencia constante a asignatura para extraer los datos
 * 
 * @return ostream& referencia al mismo ostream para poder hacer varias en la misma linea
 * 
 */
ostream& operator<<(ostream& os, const Asignatura& a);


#endif
