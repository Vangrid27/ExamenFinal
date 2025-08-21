#include <iostream>
#include <string>
#include <ctime>
#include <limits>
using namespace std;

// arreglos
const int MAX_EMPLEADOS = 100;
const int MAX_PROYECTOS = 100;
const int MAX_ASIG = 500;



// fecha
string armar_fecha_ymd(int y, int m, int d) {
    string yy = to_string(y);
    string mm = (m < 10 ? "0" : "") + to_string(m);
    string dd = (d < 10 ? "0" : "") + to_string(d);
    return yy + "-" + mm + "-" + dd;
}

// fecha de hoy
string fecha_hoy() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    return armar_fecha_ymd(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
}

// valida fecha 
bool fecha_valida(const string& f) {
    try {
        if (f.size() != 10) return false;
        if (f[4] != '-' || f[7] != '-') return false;
        int y = stoi(f.substr(0,4));
        int m = stoi(f.substr(5,2));
        int d = stoi(f.substr(8,2));
        if (m < 1 || m > 12) return false;
        int dm[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        bool bisiesto = ((y%4==0 && y%100!=0) || (y%400==0));
        if (bisiesto) dm[2] = 29;
        if (d < 1 || d > dm[m]) return false;
        return true;
    } catch (...) {
        return false;
    }
}

// calcula edad 
int calcular_edad(const string& f) {
    if (!fecha_valida(f)) return -1;
    int yN = stoi(f.substr(0,4));
    int mN = stoi(f.substr(5,2));
    int dN = stoi(f.substr(8,2));
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int y = now->tm_year + 1900;
    int m = now->tm_mon + 1;
    int d = now->tm_mday;
    int edad = y - yN;
    if (m < mN || (m == mN && d < dN)) edad--;
    return edad;
}


string normalizar_categoria(string c) {
    
    for (auto& ch : c) ch = (char)tolower((unsigned char)ch);
    if (c == "administrador") return "Administrador";
    if (c == "operario") return "Operario";
    if (c == "peon" || c == "peón") return "Peon";
    return "";
}

//clase empleado

class Empleado {
private:
    int carnet;
    string nombre;
    string fechanacimiento; 
    string categoria;      
    double salario;         
    string direccion;       
    string telefono;
    string correo;

public:
    Empleado()
        : carnet(0), nombre(""), fechanacimiento("2000-01-01"),
          categoria("Operario"), salario(250000.0),
          direccion("San Jose"), telefono(""), correo("") {}

    
    Empleado(int c, const string& n, const string& fn, const string& catIn,
             double s, const string& dir, const string& tel, const string& corr)
    {
        carnet = c;
        nombre = n;

        // valida fecha y edad
        if (fecha_valida(fn) && calcular_edad(fn) >= 18) fechanacimiento = fn;
        else fechanacimiento = "2000-01-01";

        // valida categoria
        string cat = normalizar_categoria(catIn);
        if (cat != "") categoria = cat; else categoria = "Operario";

        // valida salario
        if (s == 0.0) s = 250000.0;
        if (s < 250000.0 || s > 500000.0) salario = 250000.0;
        else salario = s;

        // direccion 
        if (dir == "") direccion = "San Jose"; else direccion = dir;

        telefono = tel;

        // correo no vacio
        if (corr == "") correo = "desconocido@correo.com"; else correo = corr;
    }

    // setters 
    void setCarnet(int v){ carnet = v; }
    void setNombre(const string& v){ nombre = v; }
    bool setFechaNacimiento(const string& v){
        if (!fecha_valida(v)) return false;
        if (calcular_edad(v) < 18) return false;
        fechanacimiento = v; return true;
    }
    bool setCategoria(const string& v){
        string cat = normalizar_categoria(v);
        if (cat == "") return false;
        categoria = cat; return true;
    }
    bool setSalario(double v){
        if (v == 0.0) v = 250000.0;
        if (v < 250000.0 || v > 500000.0) return false;
        salario = v; return true;
    }
    void setDireccion(const string& v){ direccion = (v==""?"San Jose":v); }
    void setTelefono(const string& v){ telefono = v; }
    bool setCorreo(const string& v){
        if (v == "") return false;
        correo = v; return true;
    }

    // getters
    int getCarnet() const { return carnet; }
    string getNombre() const { return nombre; }
    string getFechaNacimiento() const { return fechanacimiento; }
    string getCategoria() const { return categoria; }
    double getSalario() const { return salario; }
    string getDireccion() const { return direccion; }
    string getTelefono() const { return telefono; }
    string getCorreo() const { return correo; }

    // imprime datos
    void mostrar() const {
        cout << "carnet: " << carnet << "\n";
        cout << "nombre: " << nombre << "\n";
        cout << "fecha nacimiento: " << fechanacimiento << "\n";
        cout << "categoria: " << categoria << "\n";
        cout << "salario: " << salario << "\n";
        cout << "direccion: " << direccion << "\n";
        cout << "telefono: " << telefono << "\n";
        cout << "correo: " << correo << "\n";
    }
};

// clase proyecto

class Proyecto {
private:
    string codigo;
    string nombre;
    string fechainicio; 
    string fechafin;   

public:
    Proyecto(): codigo(""), nombre(""), fechainicio("2025-01-01"), fechafin("2025-12-31") {}

    Proyecto(const string& c, const string& n, const string& fi, const string& ff) {
        codigo = c;
        if (n != "") nombre = n; else nombre = "Proyecto";
        if (fecha_valida(fi)) fechainicio = fi; else fechainicio = "2025-01-01";
        if (fecha_valida(ff)) fechafin = ff; else fechafin = "2025-12-31";
        if (fechainicio > fechafin) { // corrige si estan invertidas
            string tmp = fechainicio;
            fechainicio = fechafin;
            fechafin = tmp;
        }
    }

    // setters 
    void setCodigo(const string& v){ codigo = v; }
    bool setNombre(const string& v){ if (v=="") return false; nombre = v; return true; }
    bool setFechaInicio(const string& v){
        if (!fecha_valida(v)) return false;
        if (fechafin != "" && v > fechafin) return false;
        fechainicio = v; return true;
    }
    bool setFechaFin(const string& v){
        if (!fecha_valida(v)) return false;
        if (fechainicio != "" && fechainicio > v) return false;
        fechafin = v; return true;
    }

    // getters
    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    string getFechaInicio() const { return fechainicio; }
    string getFechaFin() const { return fechafin; }

    // imprime datos
    void mostrar() const {
        cout << "codigo: " << codigo << "\n";
        cout << "nombre: " << nombre << "\n";
        cout << "fecha inicio: " << fechainicio << "\n";
        cout << "fecha fin: " << fechafin << "\n";
    }
};

//clase asignacion

class Asignacion {
private:
    int carnetempleado;
    string codigoproyecto;
    string fechaasignacion;
public:
    Asignacion(int ce=0, const string& cp="", const string& fa="")
        : carnetempleado(ce), codigoproyecto(cp),
          fechaasignacion(fa==""?fecha_hoy():fa) {}

    int getCarnetEmpleado() const { return carnetempleado; }
    string getCodigoProyecto() const { return codigoproyecto; }
    string getFechaAsignacion() const { return fechaasignacion; }

    void mostrar() const {
        cout << "carnet empleado: " << carnetempleado
             << " | proyecto: " << codigoproyecto
             << " | fecha asignacion: " << fechaasignacion << "\n";
    }
};

// clase gestor 

class Gestor {
private:
    Empleado empleados[MAX_EMPLEADOS];
    Proyecto proyectos[MAX_PROYECTOS];
    Asignacion asignaciones[MAX_ASIG];
    int ne, np, na;

public:
    Gestor(): ne(0), np(0), na(0) {}
    int idxEmpleadoPorCarnet(int carnet) const {
        for (int i=0;i<ne;i++) if (empleados[i].getCarnet()==carnet) return i;
        return -1;
    }
    int idxProyectoPorCodigo(const string& codigo) const {
        for (int i=0;i<np;i++) if (proyectos[i].getCodigo()==codigo) return i;
        return -1;
    }

    bool correoUsado(const string& corr) const {
        for (int i=0;i<ne;i++) if (empleados[i].getCorreo()==corr) return true;
        return false;
    }
    bool carnetUsado(int carnet) const {
        for (int i=0;i<ne;i++) if (empleados[i].getCarnet()==carnet) return true;
        return false;
    }
    bool nombreProyectoUsado(const string& n) const {
        for (int i=0;i<np;i++) if (proyectos[i].getNombre()==n) return true;
        return false;
    }
    bool codigoProyectoUsado(const string& c) const {
        for (int i=0;i<np;i++) if (proyectos[i].getCodigo()==c) return true;
        return false;
    }
    bool asignacionExiste(int carnet, const string& codigo) const {
        for (int i=0;i<na;i++) {
            if (asignaciones[i].getCarnetEmpleado()==carnet &&
                asignaciones[i].getCodigoProyecto()==codigo) return true;
        }
        return false;
    }

    // crear empleado
    bool crearEmpleado(int carnet, const string& nombre,
                       const string& fechanac, const string& categoriaIn,
                       double salario, const string& direccion,
                       const string& telefono, const string& correo)
    {
        cout << "intentando crear empleado: " << nombre << "\n";
        if (ne >= MAX_EMPLEADOS) { cout << "no se creo: limite de empleados\n"; return false; }
        if (carnetUsado(carnet)) { cout << "no se creo: carnet ya usado\n"; return false; }
        if (correo == "") { cout << "no se creo: correo requerido\n"; return false; }
        if (correoUsado(correo)) { cout << "no se creo: correo ya usado\n"; return false; }

        Empleado e(carnet, nombre, fechanac, categoriaIn, salario, direccion, telefono, correo);

        if (calcular_edad(e.getFechaNacimiento()) < 18) { cout << "no se creo: menor de edad\n"; return false; }
        if (normalizar_categoria(e.getCategoria()) == "") { cout << "no se creo: categoria no permitida\n"; return false; }
        if (e.getSalario() < 250000.0 || e.getSalario() > 500000.0) { cout << "no se creo: salario fuera de rango\n"; return false; }

        empleados[ne] = e;
        ne++;
        cout << "empleado creado\n";
        return true;
    }

    // crear proyecto
    bool crearProyecto(const string& codigo, const string& nombre,
                       const string& fechainicio, const string& fechafin)
    {
        cout << "intentando crear proyecto: " << nombre << "\n";
        if (np >= MAX_PROYECTOS) { cout << "no se creo: limite de proyectos\n"; return false; }
        if (codigoProyectoUsado(codigo)) { cout << "no se creo: codigo duplicado\n"; return false; }
        if (nombre == "") { cout << "no se creo: nombre requerido\n"; return false; }
        if (nombreProyectoUsado(nombre)) { cout << "no se creo: nombre duplicado\n"; return false; }
        if (!fecha_valida(fechainicio) || !fecha_valida(fechafin)) {
            cout << "no se creo: fechas invalidas\n"; return false;
        }
        if (fechainicio > fechafin) { cout << "no se creo: inicio mayor a fin\n"; return false; }

        Proyecto p(codigo, nombre, fechainicio, fechafin);
        proyectos[np] = p;
        np++;
        cout << "proyecto creado\n";
        return true;
    }

    // asignar empleado a proyecto
    bool asignarEmpleadoAProyecto(int carnet, const string& codigo) {
        if (na >= MAX_ASIG) { cout << "no se asigno: limite de asignaciones\n"; return false; }
        int ie = idxEmpleadoPorCarnet(carnet);
        if (ie == -1) { cout << "no se asigno: empleado no existe\n"; return false; }
        int ip = idxProyectoPorCodigo(codigo);
        if (ip == -1) { cout << "no se asigno: proyecto no existe\n"; return false; }
        if (asignacionExiste(carnet, codigo)) {
            cout << "no se asigno: ya existe esta asignacion\n"; return false;
        }
        asignaciones[na] = Asignacion(carnet, codigo, fecha_hoy());
        na++;
        cout << "asignacion creada\n";
        return true;
    }

    // modificar datos empl
    void modificarEmpleado(int carnet) {
        int i = idxEmpleadoPorCarnet(carnet);
        if (i == -1) { cout << "empleado no encontrado\n"; return; }
        cout << "modificando empleado " << empleados[i].getNombre() << "\n";
        cout << "1 nombre | 2 fecha nac | 3 categoria | 4 salario | 5 direccion | 6 telefono | 7 correo\n";
        int op; cout << "opcion: "; cin >> op; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (op == 1) {
            string v; cout << "nuevo nombre: "; getline(cin, v);
            empleados[i].setNombre(v);
        } else if (op == 2) {
            string v; cout << "nueva fecha (yyyy-mm-dd): "; getline(cin, v);
            if (!empleados[i].setFechaNacimiento(v)) cout << "dato no valido\n";
        } else if (op == 3) {
            string v; cout << "nueva categoria (Administrador/Operario/Peon): "; getline(cin, v);
            if (!empleados[i].setCategoria(v)) cout << "dato no valido\n";
        } else if (op == 4) {
            double v; cout << "nuevo salario (0 para 250000): "; cin >> v; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!empleados[i].setSalario(v)) cout << "dato no valido\n";
        } else if (op == 5) {
            string v; cout << "nueva direccion (vacio para San Jose): "; getline(cin, v);
            empleados[i].setDireccion(v);
        } else if (op == 6) {
            string v; cout << "nuevo telefono: "; getline(cin, v);
            empleados[i].setTelefono(v);
        } else if (op == 7) {
            string v; cout << "nuevo correo: "; getline(cin, v);
            if (v == "" || correoUsado(v)) cout << "correo vacio o repetido\n";
            else empleados[i].setCorreo(v);
        } else {
            cout << "opcion no valida\n";
        }
    }

    // modificar datos proy
    void modificarProyecto(const string& codigo) {
        int i = idxProyectoPorCodigo(codigo);
        if (i == -1) { cout << "proyecto no encontrado\n"; return; }
        cout << "modificando proyecto " << proyectos[i].getNombre() << "\n";
        cout << "1 nombre | 2 fecha inicio | 3 fecha fin\n";
        int op; cout << "opcion: "; cin >> op; cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (op == 1) {
            string v; cout << "nuevo nombre: "; getline(cin, v);
            if (v == "" || nombreProyectoUsado(v)) cout << "nombre vacio o repetido\n";
            else proyectos[i].setNombre(v);
        } else if (op == 2) {
            string v; cout << "nueva fecha inicio (yyyy-mm-dd): "; getline(cin, v);
            if (!proyectos[i].setFechaInicio(v)) cout << "dato no valido\n";
        } else if (op == 3) {
            string v; cout << "nueva fecha fin (yyyy-mm-dd): "; getline(cin, v);
            if (!proyectos[i].setFechaFin(v)) cout << "dato no valido\n";
        } else {
            cout << "opcion no valida\n";
        }
    }

    // listar empleados
    void listarEmpleados() const {
        cout << "--- listado de empleados ---\n";
        if (ne == 0) { cout << "no hay empleados\n"; return; }
        for (int i=0;i<ne;i++) {
            empleados[i].mostrar();
            int cnt = 0;
            for (int j=0;j<na;j++)
                if (asignaciones[j].getCarnetEmpleado()==empleados[i].getCarnet()) cnt++;
            if (cnt==0) cout << "[advertencia] empleado sin proyectos\n";
            cout << "----------------------------\n";
        }
    }

    // listar proyectos
    void listarProyectos() const {
        cout << "--- listado de proyectos ---\n";
        if (np == 0) { cout << "no hay proyectos\n"; return; }
        for (int i=0;i<np;i++) {
            proyectos[i].mostrar();
            cout << "---------------------------\n";
        }
    }

    // listar empleados de un proyecto
    void listarEmpleadosDeProyecto(const string& codigo) const {
        cout << "--- empleados del proyecto " << codigo << " ---\n";
        bool hay = false;
        for (int i=0;i<na;i++) {
            if (asignaciones[i].getCodigoProyecto()==codigo) {
                int ie = idxEmpleadoPorCarnet(asignaciones[i].getCarnetEmpleado());
                if (ie != -1) {
                    cout << empleados[ie].getCarnet() << " - "
                         << empleados[ie].getNombre()
                         << " | asignado: " << asignaciones[i].getFechaAsignacion() << "\n";
                    hay = true;
                }
            }
        }
        if (!hay) cout << "no hay empleados asignados\n";
    }

    // listar proyectos de un empleado
    void listarProyectosDeEmpleado(int carnet) const {
        cout << "--- proyectos del empleado " << carnet << " ---\n";
        bool hay = false;
        for (int i=0;i<na;i++) {
            if (asignaciones[i].getCarnetEmpleado()==carnet) {
                int ip = idxProyectoPorCodigo(asignaciones[i].getCodigoProyecto());
                if (ip != -1) {
                    cout << proyectos[ip].getCodigo() << " - "
                         << proyectos[ip].getNombre()
                         << " | asignado: " << asignaciones[i].getFechaAsignacion() << "\n";
                    hay = true;
                }
            }
        }
        if (!hay) cout << "no existen proyectos para este empleado\n";
    }

    // listar todas las asignaciones
    void listarAsignaciones() const {
        cout << "--- asignaciones ---\n";
        if (na == 0) { cout << "no hay asignaciones\n"; return; }
        for (int i=0;i<na;i++) asignaciones[i].mostrar();
    }
};


void limpiar_entrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string leer_linea(const string& prompt) {
    cout << prompt;
    string s; getline(cin, s);
    return s;
}

int leer_entero(const string& prompt) {
    cout << prompt;
    int v;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "valor invalido, intente de nuevo: ";
    }
    limpiar_entrada();
    return v;
}

double leer_double(const string& prompt) {
    cout << prompt;
    double v;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "valor invalido, intente de nuevo: ";
    }
    limpiar_entrada();
    return v;
}

// lee fecha
string leer_fecha_dia_mes_anio(const string& titulo) {
    while (true) {
        cout << titulo << "\n";
        int d = leer_entero("  dia: ");
        int m = leer_entero("  mes: ");
        int y = leer_entero("  anio: ");
        string f = armar_fecha_ymd(y, m, d);
        if (fecha_valida(f)) return f;
        cout << "fecha invalida, intente de nuevo.\n";
    }
}

// menus

void menu_empleados(Gestor& g) {
    int op = -1;
    do {
        cout << "\n--- gestionar empleados ---\n";
        cout << "1. crear empleado\n";
        cout << "2. listar empleados\n";
        cout << "3. modificar empleado\n";
        cout << "0. volver\n";
        cout << "opcion: ";
        cin >> op;
        limpiar_entrada();

        if (op == 1) {
            int carnet = leer_entero("carnet: ");
            string nombre = leer_linea("nombre: ");
            string fechanac = leer_fecha_dia_mes_anio("fecha nacimiento");
            string categoria = leer_linea("categoria (Administrador/Operario/Peon): ");
            double salario = leer_double("salario (0 para 250000 por defecto): ");
            string direccion = leer_linea("direccion (vacio para San Jose): ");
            string telefono = leer_linea("telefono: ");
            string correo = leer_linea("correo: ");
            g.crearEmpleado(carnet, nombre, fechanac, categoria, salario, direccion, telefono, correo);
        } else if (op == 2) {
            g.listarEmpleados();
        } else if (op == 3) {
            int carnet = leer_entero("carnet del empleado a modificar: ");
            g.modificarEmpleado(carnet);
        } else if (op == 0) {
            // volver
        } else {
            cout << "opcion invalida\n";
        }
    } while (op != 0);
}

void menu_proyectos(Gestor& g) {
    int op = -1;
    do {
        cout << "\n--- gestionar proyectos ---\n";
        cout << "1. crear proyecto\n";
        cout << "2. listar proyectos\n";
        cout << "3. modificar proyecto\n";
        cout << "0. volver\n";
        cout << "opcion: ";
        cin >> op;
        limpiar_entrada();

        if (op == 1) {
            string codigo = leer_linea("codigo: ");
            string nombre = leer_linea("nombre: ");
            string fechainicio = leer_fecha_dia_mes_anio("fecha inicio");
            string fechafin = leer_fecha_dia_mes_anio("fecha fin");
            g.crearProyecto(codigo, nombre, fechainicio, fechafin);
        } else if (op == 2) {
            g.listarProyectos();
        } else if (op == 3) {
            string codigo = leer_linea("codigo del proyecto a modificar: ");
            g.modificarProyecto(codigo);
        } else if (op == 0) {
            // volver
        } else {
            cout << "opcion invalida\n";
        }
    } while (op != 0);
}

void menu_asignaciones(Gestor& g) {
    int op = -1;
    do {
        cout << "\n--- gestionar asignaciones ---\n";
        cout << "1. asignar empleado a proyecto\n";
        cout << "2. listar empleados de un proyecto\n";
        cout << "3. listar proyectos de un empleado\n";
        cout << "4. listar todas las asignaciones\n";
        cout << "0. volver\n";
        cout << "opcion: ";
        cin >> op;
        limpiar_entrada();

        if (op == 1) {
            int carnet = leer_entero("carnet del empleado: ");
            string codigo = leer_linea("codigo del proyecto: ");
            g.asignarEmpleadoAProyecto(carnet, codigo);
        } else if (op == 2) {
            string codigo = leer_linea("codigo del proyecto: ");
            g.listarEmpleadosDeProyecto(codigo);
        } else if (op == 3) {
            int carnet = leer_entero("carnet del empleado: ");
            g.listarProyectosDeEmpleado(carnet);
        } else if (op == 4) {
            g.listarAsignaciones();
        } else if (op == 0) {
            // volver
        } else {
            cout << "opcion invalida\n";
        }
    } while (op != 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Gestor g;
    int op = -1;
    do {
        cout << "\n=== menu principal ===\n";
        cout << "1. gestionar empleados\n";
        cout << "2. gestionar proyectos\n";
        cout << "3. gestionar asignaciones\n";
        cout << "0. salir\n";
        cout << "opcion: ";
        cin >> op;
        limpiar_entrada();

        if (op == 1) menu_empleados(g);
        else if (op == 2) menu_proyectos(g);
        else if (op == 3) menu_asignaciones(g);
        else if (op == 0) cout << "saliendo...\n";
        else cout << "opcion invalida\n";
    } while (op != 0);

    return 0;
}
