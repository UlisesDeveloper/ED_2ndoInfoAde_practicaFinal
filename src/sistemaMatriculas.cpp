#include "sistemaMatriculas.h"


SistemaMatriculas::SistemaMatriculas(){

}



bool SistemaMatriculas::altaEstudiante(int id, const string& nombre) {
    bool res = false;
    std::map<int, Estudiante>::iterator locBusqueda = estudiantes.find(id);
    if(locBusqueda == estudiantes.end()){ //Se usa id ya que de ese esta la sobrecarga del de comparacion hecho
        estudiantes.emplace(id,Estudiante(id, nombre));
        res= true;
    }

    //devolvemos false si ya existe
    return res;
}
bool SistemaMatriculas::bajaEstudiante(int id) {

    // Comprobar si existe el estudiante
    auto busquedaMain = estudiantes.find(id);

    if (busquedaMain == estudiantes.end()) {
        return false;
    }

    // Eliminar al estudiante de todas sus matriculas
    for (auto it = matriculas.begin(); 
         it != matriculas.end(); it++) {

        auto busqueda = it->second.find(id);

        if (busqueda != it->second.end()) {
            it->second.erase(busqueda);
        }
    }

    // Eliminar al estudiante del mapa de estudiantes
    estudiantes.erase(busquedaMain);

    return true;
}
/* ----- Gestión de asignaturas ----- */
bool SistemaMatriculas::crearAsignatura(const Asignatura& a) {
    bool res = false;
    auto resultado = asignaturas.insert(a);

    if(resultado.second){ //si se ha insertado y no estaba
        //la creamos en el map de matriculas
        matriculas[a.getCodigoAsignatura()]; //solo primer parametro el segundo va a estar vacio tdv
        res = true;
    }
    return res;
}
void SistemaMatriculas::eliminarAsignatura(const string& nombre) {
//Código
}
/* ----- Matrículas ----- */
void SistemaMatriculas::matricular(int id, const string& asignatura) {
//Código
}

void SistemaMatriculas::desmatricular(int id, const string& asignatura) {
/// Comprobar que existe el estudiante
    auto busquedaEst = estudiantes.find(id);

    if (busquedaEst == estudiantes.end()) {
        cout << "El estudiante no existe" << endl;
        return;
    }

    // Comprobar que existe la asignatura
    auto busquedaAsig = matriculas.find(asignatura);

    if (busquedaAsig == matriculas.end()) {
        cout << "La asignatura no existe" << endl;
        return;
    }

    // Comprobar que el estudiante esta matriculado
    auto busquedaMat = busquedaAsig->second.find(id);

    if (busquedaMat == busquedaAsig->second.end()) {
        cout << "El estudiante no esta matriculado" << endl;
        return;
    }

    // Eliminar la matricula
    busquedaAsig->second.erase(busquedaMat);

    cout << "Estudiante desmatriculado correctamente" << endl;
}

/* ----- Consultas ----- */
void SistemaMatriculas::listarEstudiantes() const {
    for(auto it= estudiantes.begin(); it != estudiantes.end(); it++){
        cout << ((*it).second);
    }
}
void SistemaMatriculas::listarAsignaturas() const {
    for(auto it= asignaturas.begin(); it != asignaturas.end(); it++){
        cout << ((*it));
    }
}
void SistemaMatriculas::estudiantesPorAsignatura(const string& asignatura) const {
    auto busqueda = matriculas.find(asignatura);

    if (busqueda != matriculas.end() && !busqueda->second.empty()) {

        for (auto it = (*busqueda).second.begin(); it != (*busqueda).second.end(); it++) {

            //tengo que sacar full << de cada estudiante por lo que esto sera lentisimo ahora tengo que buscar donde esta en el estudiantes 
            //Si no solo dejar lo de debajo y quitar todo lo de debajo
            //cout << (*it) << '\n';

            auto temp = estudiantes.find((*it));

            if (temp != estudiantes.end()) { //creo que no pasara nunca pero por si acaso
                cout << temp->second;
            }
        }

    } else {
        cout << "No esta la asignatura o no tiene alumnos" << '\n';
    }

} // ESTA ES LA LLAVE QUE TE FALTABA AQUI

bool SistemaMatriculas::asignaturasPorEstudiante(int id) const {

    auto busqueda = estudiantes.find(id);

    if (busqueda == estudiantes.end()) {
        cout << "El estudiante no existe" << '\n';
        return false;
    }

    bool encontrado = false;

    for (auto it = matriculas.begin();
         it != matriculas.end(); it++) {

        auto busquedaMat = it->second.find(id);

        if (busquedaMat != it->second.end()) {

            auto temp = asignaturas.find(
                Asignatura(it->first, "", 0, 0, 0));

            if (temp != asignaturas.end()) {
                cout << (*temp);
                encontrado = true;
            }
        }
    }

    if (!encontrado) {
        cout << "El estudiante no tiene asignaturas" << '\n';
    }

    return encontrado;
}