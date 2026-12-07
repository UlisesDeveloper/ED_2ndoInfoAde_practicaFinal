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
    //Código
    // Debería eliminar al estudiante de todas las matrículas
    auto busquedaMain = estudiantes.find(id);
    if (busquedaMain == estudiantes.end()) {
        return false; //no existe por lo que no recorro nada
    }
    bool algoBorrado = false;
    //primweo borrar instances del nombre en las matriculas
    for(auto it = matriculas.begin(); it != matriculas.end(); it++){
        auto busqueda = (*it).second.find(id);
        //if( (*it).second.size() == 1 && (busqueda != it->second.end()) ){
        //    matriculas.erase(it); //Borramos asignatura de la matricula ya que no hace falta or no haber nadie
        //}else if (busqueda != it->second.end()) {
        if (busqueda != it->second.end()) {
            (*it).second.erase(busqueda);
        } 
    }
    //una vez borrado todas las instancias del alumno en cada asignatura podemos borrar el alumno de estudiantes
    estudiantes.erase(busquedaMain);
    algoBorrado=true;

    return algoBorrado;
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
//Código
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
    if (busqueda != matriculas.end() && !busqueda->second.empty()){
        for(auto it = (*busqueda).second.begin(); it!= (*busqueda).second.end(); it++){
            //tengo que sacar full << de cada estudiante por lo que esto sera lentisimo ahora tengo que buscar donde esta en el estudiantes 
            //Si no solo dejar lo de debajo y quitar todo lo de debajo
            //cout << (*it) << '\n';

            auto temp = estudiantes.find((*it));
            if (temp != estudiantes.end()){ //creo que no pasara nunca pero por si acaso
                cout << temp->second;
            }

        } 
    } else {
        cout << "No esta la asignatura o no tiene alumnos" << '\n';
    }

}   