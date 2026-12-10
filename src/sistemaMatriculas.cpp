#include "sistemaMatriculas.h"

#include <algorithm>
#include <fstream>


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
    //primero lo sacamos de todas las listas de espera
    for(auto it = listaEspera.begin(); it != listaEspera.end(); it++){
        auto pos = find(it->second.begin(), it->second.end(), id);
        if (pos != it->second.end()) {
            it->second.erase(pos);
        }
    }
    //luego borrar instances del nombre en las matriculas
    for(auto it = matriculas.begin(); it != matriculas.end(); it++){
        auto busqueda = (*it).second.find(id);
        if (busqueda != it->second.end()) {
            (*it).second.erase(busqueda);
            promoverDeEspera(it->first); //se ha liberado una plaza: entra el siguiente de la lista de espera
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
        listaEspera[a.getCodigoAsignatura()]; //y su lista de espera, tambien vacia
        res = true;
    }
    return res;
}
bool SistemaMatriculas::eliminarAsignatura(const string& codigo) {
    // El set ordena solo por codigo, asi que solo hace falta una asigantura con ese codigo para buscar
    auto it = asignaturas.find(Asignatura(codigo, "", 0, 0, 0));
    if (it == asignaturas.end()) {
        return false; // no existe
    }
    asignaturas.erase(it);
    matriculas.erase(codigo); // los estudiantes siguen existiendo, solo se pierde su matricula
    listaEspera.erase(codigo); // y tambien su lista de espera
    return true;
}

void SistemaMatriculas::promoverDeEspera(const string& codigo) {
    auto itAsig = asignaturas.find(Asignatura(codigo, "", 0, 0, 0));
    auto itEspera = listaEspera.find(codigo);
    if (itAsig == asignaturas.end() || itEspera == listaEspera.end()) {
        return; // no existe la asignatura o no tiene lista de espera
    }
    int max = itAsig->getMaxAlumnos();
    // mientras haya plaza libre y alguien esperando, entra el primero de la cola (FIFO)
    while (!itEspera->second.empty() && (max <= 0 || matriculas[codigo].size() < max)) {
        int idSiguiente = itEspera->second.front();
        itEspera->second.pop_front();
        matriculas[codigo].insert(idSiguiente);
    }
}

ResultadoMatricula SistemaMatriculas::matricular(int id, const string& asignatura) {
    if (estudiantes.find(id) == estudiantes.end()) {
        return ResultadoMatricula::ESTUDIANTE_INEXISTENTE;
    }
    auto itAsig = asignaturas.find(Asignatura(asignatura, "", 0, 0, 0));
    if (itAsig == asignaturas.end()) {
        return ResultadoMatricula::ASIGNATURA_INEXISTENTE;
    }
    if (matriculas[asignatura].find(id) != matriculas[asignatura].end()) {
        return ResultadoMatricula::YA_MATRICULADO;
    }
    int max = itAsig->getMaxAlumnos();
    if (max > 0 && matriculas[asignatura].size() >= max) {
        // asignatura completa: va al final de la lista de espera, salvo que ya estuviera
        deque<int>& espera = listaEspera[asignatura];
        if (find(espera.begin(), espera.end(), id) != espera.end()) {
            return ResultadoMatricula::YA_EN_LISTA_ESPERA;
        }
        espera.push_back(id);
        return ResultadoMatricula::EN_LISTA_ESPERA;
    }
    matriculas[asignatura].insert(id);
    return ResultadoMatricula::MATRICULADO;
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
        auto busquedaEspera = listaEspera.find(asignatura);
        if (busquedaEspera != listaEspera.end()) {
            auto estudianteEspera = find(
                busquedaEspera->second.begin(), busquedaEspera->second.end(), id);
            if (estudianteEspera != busquedaEspera->second.end()) {
                busquedaEspera->second.erase(estudianteEspera);
                cout << "Estudiante eliminado de la lista de espera" << endl;
                return;
            }
        }
        cout << "El estudiante no esta matriculado" << endl;
        return;
    }

    // Eliminar la matricula
    busquedaAsig->second.erase(busquedaMat);
    promoverDeEspera(asignatura);

    cout << "Estudiante desmatriculado correctamente" << endl;
}
/* ----- Carga desde ficheros ----- */
int SistemaMatriculas::cargarEstudiantes(const string& ruta) {
    ifstream fichero(ruta);
    if (!fichero.is_open()) {
        return -1; // no se ha podido abrir
    }
    int cargados = 0;
    Estudiante e;
    while (fichero >> e) { // el operator>> lee "id nombre"
        if (altaEstudiante(e.getId(), e.getNombre())) {
            cargados++;
        }
    }
    return cargados;
}
int SistemaMatriculas::cargarAsignaturas(const string& ruta) {
    ifstream fichero(ruta);
    if (!fichero.is_open()) {
        return -1; // no se ha podido abrir
    }
    int cargadas = 0;
    Asignatura a;
    // fichero >> ws se come el salto de linea que deja la asignatura anterior,
    // porque el operator>> de Asignatura empieza leyendo una linea entera con getline
    while (fichero >> ws && fichero >> a) {
        if (crearAsignatura(a)) {
            cargadas++;
        }
    }
    return cargadas;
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

void SistemaMatriculas::listarListaEspera(const string& asignatura) const {
    auto busqueda = listaEspera.find(asignatura);
    if (busqueda == listaEspera.end()) {
        cout << "No existe esa asignatura" << '\n';
    } else if (busqueda->second.empty()) {
        cout << "No hay nadie en la lista de espera" << '\n';
    } else {
        int posicion = 1;
        for(auto it = busqueda->second.begin(); it != busqueda->second.end(); it++){
            auto temp = estudiantes.find(*it);
            if (temp != estudiantes.end()){
                cout << posicion << ". " << temp->second;
            }
            posicion++;
        }
    }
}



void SistemaMatriculas::mostrarEstadisticas() const{
    /**
    * Guarda las estadisticas
     */
    std::vector<pair<string, int>> estadisticas;
    
    
    int totalMatriculas = 0;
    for (auto it = matriculas.begin(); it != matriculas.end(); it++) {
        totalMatriculas += it->second.size();

        estadisticas.push_back(make_pair(it->first, it->second.size()));
    }


    double media = 0;
    if (!asignaturas.empty()) {
        media = static_cast<double>(totalMatriculas) / asignaturas.size(); //Lo del static cast para que sea double en la division
    }

    cout << "===== ESTADISTICAS DE MATRICULACION =====\n" << '\n';
    cout << "Estudiantes registrados:" << estudiantes.size() << '\n';
    cout << "Asignaturas disponible" << asignaturas.size() << '\n';
    cout << "Matriculas totales:" << totalMatriculas << '\n';
    cout << "Media de matriculados por asignatura:" << media << '\n' << '\n';

    sort(estadisticas.begin(), estadisticas.end(), compararEstadisticas); //sorteamos con el criterio de compararEstadisticas

    cout << "===== RANKING DE ASIGNATURAS =====\n";

    for (auto it = estadisticas.begin(); it != estadisticas.end(); it++) {
        cout << it->first << ": " << it->second << " alumnos\n";
    }

 } 


//sistema de comparacion para el sort, criterio de comparacion mas bien 
bool SistemaMatriculas::compararEstadisticas(const pair<string, int>& a, const pair<string, int>& b) {
    return a.second > b.second;
}