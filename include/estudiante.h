#include <iostream>
#include <string>
#include <map>
#include <set>

using namespace std;
/* =========================
Clase Estudiante
========================= */
class Estudiante {
private:
int id;
string nombre;
public:

Estudiante(int id, const string& nombre)
: id(id), nombre(nombre) {}
int getId() const;
string getNombre() const;
void mostrar() const ;
};