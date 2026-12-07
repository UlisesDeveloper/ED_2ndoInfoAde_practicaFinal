#include "asignatura.h"

Asignatura::Asignatura(){
    numCreditos = 0; cuatrimestre = 0; maxAlumnos= 0;
    codigoAsignatura = nombreAsignatura = "";
}


Asignatura::Asignatura():codigoAsignatura(""), nombreAsignatura(""), numCreditos(0), cuatrimestre(0), maxAlumnos(0){

}

Asignatura::Asignatura(string codeAsign, string nomAsign, int numCreds, int cuatrs, int maxAls){
    codigoAsignatura = codeAsign;
    nombreAsignatura =nomAsign;
    numCreditos = numCreds;
    cuatrimestre = cuatrs;
    maxAlumnos =maxAls;
}

Asignatura::Asignatura(const Asignatura& a){
    (*this) = a;
}

string Asignatura::getCodigoAsignatura() const{
    return codigoAsignatura;
}

string Asignatura::getNombreAsignatura() const{
    return nombreAsignatura;
}
int Asignatura::getNumCreditos() const{
    return numCreditos;
}
int Asignatura::getCuatrimestre() const{
    return cuatrimestre;
}
int Asignatura::getMaxAlumnos() const{
    return maxAlumnos;
}


bool Asignatura::operator<(const Asignatura& a) const{
    return codigoAsignatura < a.codigoAsignatura;
}



void Asignatura::mostrar() const{
    cout << (*this);
}


istream& operator>>(istream& is, Asignatura& a){
    string temp;
    getline(is, a.codigoAsignatura);
    is >> ws;
    getline(is, a.nombreAsignatura);
    is >> a.numCreditos >> a.cuatrimestre >> a.maxAlumnos;

    return is;
}

ostream& operator<<(ostream& os, const Asignatura& a){
    os << "Asignatura:"<< a.nombreAsignatura << ", Codigo:" << a.codigoAsignatura << 
    ", Numero de Creditos:" << a.numCreditos << ", Curso:" << (a.cuatrimestre + 1) / 2
    << ", Cuatrimestre:" << ((a.cuatrimestre - 1) % 2 ) + 1<< ", Cuatrimestre (total):" << a.cuatrimestre 
    << ", Max Alumnos:" << a.maxAlumnos << '\n';

    return os;
}