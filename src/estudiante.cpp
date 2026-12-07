#include "estudiante.h"

int Estudiante::getId() const {
return id;
}
string Estudiante::getNombre() const {
return nombre;
}
void Estudiante::mostrar() const {
    cout << "ID: " << id << ", Nombre: " << nombre << '\n';
}