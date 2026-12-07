#include "estudiante.h"

Estudiante::Estudiante(){
id = 0; nombre = "";
}

Estudiante::Estudiante(const Estudiante& a){
    (*this) = a;    
}

int Estudiante::getId() const {
return id;
}
string Estudiante::getNombre() const {
return nombre;
}



bool Estudiante::operator<(const Estudiante& otro) const{
    return id<otro.id;
}


void Estudiante::mostrar() const {
    cout << (*this);
}


istream& operator>>(istream& is, Estudiante& a){
    if (is >> a.id) {
        is >> ws;
        getline(is, a.nombre);
    }
    return is;
}

ostream& operator<<(ostream& os, const Estudiante& a){
    os << "ID: " << a.id << ", Nombre: " << a.nombre << '\n';

    return os;
}