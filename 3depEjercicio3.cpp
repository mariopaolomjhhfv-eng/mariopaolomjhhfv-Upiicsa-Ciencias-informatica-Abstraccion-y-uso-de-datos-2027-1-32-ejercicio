#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <cstdlib>

using namespace std;

class Json {
public:
    enum Tipo { NULO, BOOLEANO, NUMERO, TEXTO, ARREGLO, OBJETO };

    Tipo tipo;
    bool b;
    double n;
    string s;
    vector<Json> arr;
    vector<string> claves;
    vector<Json> valores;

    Json() : tipo(NULO), b(false), n(0) {}

    static Json Bool(bool v)            { Json j; j.tipo = BOOLEANO; j.b = v; return j; }
    static Json Num(double v)           { Json j; j.tipo = NUMERO;   j.n = v; return j; }
    static Json Texto(const string& v)  { Json j; j.tipo = TEXTO;    j.s = v; return j; }
    static Json Arreglo()               { Json j; j.tipo = ARREGLO;  return j; }
    static Json Objeto()                { Json j; j.tipo = OBJETO;   return j; }

    void agregar(const Json& v) { arr.push_back(v); }
    void poner(const string& clave, const Json& v) {
        claves.push_back(clave);
        valores.push_back(v);
    }

    const Json& operator[](const string& clave) const {
        for (size_t i = 0; i < claves.size(); i++)
            if (claves[i] == clave) return valores[i];
        throw runtime_error("Clave no encontrada: " + clave);
    }
    const Json& operator[](size_t i) const { return arr.at(i); }
    size_t tam() const { return tipo == ARREGLO ? arr.size() : valores.size(); }

    string serializar(int nivel = 0) const {
        string sang(nivel * 2, ' ');
        string sang2((nivel + 1) * 2, ' ');
        ostringstream out;
        switch (tipo) {
            case NULO:     return "null";
            case BOOLEANO: return b ? "true" : "false";
            case NUMERO:
                if (n == (long long)n) out << (long long)n;
                else { out.precision(10); out << n; }
                return out.str();
            case TEXTO:    return escapar(s);
            case ARREGLO:
                if (arr.empty()) return "[]";
                out << "[\n";
                for (size_t i = 0; i < arr.size(); i++) {
                    out << sang2 << arr[i].serializar(nivel + 1);
                    if (i + 1 < arr.size()) out << ",";
                    out << "\n";
                }
                out << sang << "]";
                return out.str();
            case OBJETO:
                if (claves.empty()) return "{}";
                out << "{\n";
                for (size_t i = 0; i < claves.size(); i++) {
                    out << sang2 << escapar(claves[i]) << ": "
                        << valores[i].serializar(nivel + 1);
                    if (i + 1 < claves.size()) out << ",";
                    out << "\n";
                }
                out << sang << "}";
                return out.str();
        }
        return "null";
    }

private:
    static string escapar(const string& t) {
        string r = "\"";
        for (size_t i = 0; i < t.size(); i++) {
            char c = t[i];
            if (c == '"')       r += "\\\"";
            else if (c == '\\') r += "\\\\";
            else if (c == '\n') r += "\\n";
            else if (c == '\t') r += "\\t";
            else if (c == '\r') r += "\\r";
            else                r += c;
        }
        return r + "\"";
    }
};

class ParserJson {
    string t;
    size_t p;

    void espacios() { while (p < t.size() && isspace((unsigned char)t[p])) p++; }
    char ver() { espacios(); if (p >= t.size()) throw runtime_error("JSON incompleto"); return t[p]; }
    void esperar(char c) {
        if (ver() != c) throw runtime_error(string("Se esperaba '") + c + "'");
        p++;
    }
    bool literal(const string& lit) {
        if (t.compare(p, lit.size(), lit) == 0) { p += lit.size(); return true; }
        return false;
    }

    string leerTexto() {
        esperar('"');
        string r;
        while (p < t.size() && t[p] != '"') {
            if (t[p] == '\\') {
                p++;
                if (p >= t.size()) break;
                char c = t[p];
                if (c == 'n') r += '\n';
                else if (c == 't') r += '\t';
                else if (c == 'r') r += '\r';
                else if (c == 'u') { r += '?'; p += 4; }
                else r += c;
            } else r += t[p];
            p++;
        }
        if (p >= t.size()) throw runtime_error("Texto sin cerrar");
        p++;
        return r;
    }

    Json leerValor() {
        char c = ver();
        if (c == '{') return leerObjeto();
        if (c == '[') return leerArreglo();
        if (c == '"') return Json::Texto(leerTexto());
        if (literal("true"))  return Json::Bool(true);
        if (literal("false")) return Json::Bool(false);
        if (literal("null"))  return Json();
        const char* ini = t.c_str() + p;
        char* fin;
        double v = strtod(ini, &fin);
        if (fin == ini) throw runtime_error("Valor JSON invalido");
        p += (fin - ini);
        return Json::Num(v);
    }

    Json leerArreglo() {
        Json j = Json::Arreglo();
        esperar('[');
        if (ver() == ']') { p++; return j; }
        while (true) {
            j.agregar(leerValor());
            if (ver() == ',') { p++; continue; }
            esperar(']');
            break;
        }
        return j;
    }

    Json leerObjeto() {
        Json j = Json::Objeto();
        esperar('{');
        if (ver() == '}') { p++; return j; }
        while (true) {
            ver();
            string clave = leerTexto();
            esperar(':');
            j.poner(clave, leerValor());
            if (ver() == ',') { p++; continue; }
            esperar('}');
            break;
        }
        return j;
    }

public:
    ParserJson(const string& texto) : t(texto), p(0) {}
    Json parsear() { return leerValor(); }
};

void guardarArchivo(const string& nombre, const Json& j) {
    ofstream f(nombre.c_str());
    if (!f) throw runtime_error("No se pudo abrir para escribir: " + nombre);
    f << j.serializar() << endl;
}

Json cargarArchivo(const string& nombre) {
    ifstream f(nombre.c_str());
    if (!f) throw runtime_error("No se pudo abrir para leer: " + nombre);
    stringstream buf;
    buf << f.rdbuf();
    return ParserJson(buf.str()).parsear();
}

class Estudiante {
private:
    string nombre;
    int edad;
    bool activo;
    vector<double> notas;

public:
    Estudiante() : edad(0), activo(true) {}
    Estudiante(const string& n, int e, bool a) : nombre(n), edad(e), activo(a) {}

    void setNombre(const string& n) { nombre = n; }
    void setEdad(int e) { edad = e; }
    void setActivo(bool a) { activo = a; }
    void limpiarNotas() { notas.clear(); }
    void agregarNota(double nota) { notas.push_back(nota); }

    double promedio() const {
        if (notas.empty()) return 0;
        double suma = 0;
        for (size_t i = 0; i < notas.size(); i++) suma += notas[i];
        return suma / notas.size();
    }

    const string& getNombre() const { return nombre; }
    int getEdad() const { return edad; }

    Json aJson() const {
        Json j = Json::Objeto();
        j.poner("nombre", Json::Texto(nombre));
        j.poner("edad", Json::Num(edad));
        j.poner("activo", Json::Bool(activo));
        Json jn = Json::Arreglo();
        for (size_t i = 0; i < notas.size(); i++) jn.agregar(Json::Num(notas[i]));
        j.poner("notas", jn);
        return j;
    }

    static Estudiante desdeJson(const Json& j) {
        Estudiante e;
        e.nombre = j["nombre"].s;
        e.edad   = (int)j["edad"].n;
        e.activo = j["activo"].b;
        const Json& jn = j["notas"];
        for (size_t i = 0; i < jn.tam(); i++) e.notas.push_back(jn[i].n);
        return e;
    }

    void mostrar() const {
        cout << "  " << nombre << " | edad: " << edad
             << " | activo: " << (activo ? "si" : "no")
             << " | notas: ";
        for (size_t i = 0; i < notas.size(); i++) cout << notas[i] << " ";
        cout << "| promedio: " << promedio() << endl;
    }
};

class Pila {
private:
    struct Nodo {
        Estudiante dato;
        Nodo* sig;
        Nodo(const Estudiante& d, Nodo* s) : dato(d), sig(s) {}
    };
    Nodo* cima;
    int cant;

    Pila(const Pila&);
    Pila& operator=(const Pila&);

public:
    Pila() : cima(0), cant(0) {}
    ~Pila() { while (!vacia()) pop(); }

    bool vacia() const { return cima == 0; }
    int tamano() const { return cant; }

    void push(const Estudiante& e) {
        cima = new Nodo(e, cima);
        cant++;
    }

    Estudiante pop() {
        if (vacia()) throw runtime_error("La pila esta vacia");
        Nodo* t = cima;
        Estudiante e = t->dato;
        cima = t->sig;
        delete t;
        cant--;
        return e;
    }

    const Estudiante& tope() const {
        if (vacia()) throw runtime_error("La pila esta vacia");
        return cima->dato;
    }

    bool modificarPorNombre(const string& buscado, const string& nuevoNombre, int nuevaEdad) {
        for (Nodo* n = cima; n != 0; n = n->sig) {
            if (n->dato.getNombre() == buscado) {
                n->dato.setNombre(nuevoNombre);
                n->dato.setEdad(nuevaEdad);
                return true;
            }
        }
        return false;
    }

    Json aJson() const {
        vector<const Estudiante*> tmp;
        for (Nodo* n = cima; n != 0; n = n->sig) tmp.push_back(&n->dato);
        Json j = Json::Arreglo();
        for (int i = (int)tmp.size() - 1; i >= 0; i--) j.agregar(tmp[i]->aJson());
        return j;
    }

    void cargarDesdeJson(const Json& j) {
        while (!vacia()) pop();
        for (size_t i = 0; i < j.tam(); i++) push(Estudiante::desdeJson(j[i]));
    }

    void mostrar() const {
        for (Nodo* n = cima; n != 0; n = n->sig) n->dato.mostrar();
    }
};

void guardarGrupoJson(Estudiante grupo[], int total) {
    Json jGrupo = Json::Arreglo();
    for (int i = 0; i < total; i++) jGrupo.agregar(grupo[i].aJson());
    guardarArchivo("grupo.json", jGrupo);
}

int main() {
    try {
        cout << "=== Parte 1: Datos basicos ===" << endl;
        Json basico = Json::Objeto();
        basico.poner("nombre", Json::Texto("Ana Lopez"));
        basico.poner("edad", Json::Num(21));
        basico.poner("estatura", Json::Num(1.65));
        basico.poner("becado", Json::Bool(true));

        guardarArchivo("datos_basicos.json", basico);

        Json leido = cargarArchivo("datos_basicos.json");
        cout << "Nombre:   " << leido["nombre"].s << endl;
        cout << "Edad:     " << (int)leido["edad"].n << endl;
        cout << "Estatura: " << leido["estatura"].n << endl;
        cout << "Becado:   " << (leido["becado"].b ? "si" : "no") << endl;

        cout << "\n=== Parte 2: Arreglos ===" << endl;
        int numeros[5] = {10, 20, 30, 40, 50};
        Json docArr = Json::Objeto();
        Json jNum = Json::Arreglo();
        for (int i = 0; i < 5; i++) jNum.agregar(Json::Num(numeros[i]));
        docArr.poner("numeros", jNum);

        guardarArchivo("arreglos.json", docArr);

        Json la = cargarArchivo("arreglos.json");
        cout << "Numeros: ";
        for (size_t i = 0; i < la["numeros"].tam(); i++)
            cout << (int)la["numeros"][i].n << " ";
        cout << endl;

        cout << "\n=== Parte 3: Objeto individual ===" << endl;
        Estudiante e1("Carlos", 20, true);
        e1.agregarNota(8.5); e1.agregarNota(9.0);
        guardarArchivo("estudiante.json", e1.aJson());
        Estudiante e1Leido = Estudiante::desdeJson(cargarArchivo("estudiante.json"));
        e1Leido.mostrar();

        cout << "\n=== Parte 4: CRUD Arreglo de Objetos (grupo.json) ===" << endl;
        Estudiante grupo[10];
        grupo[0] = e1;
        grupo[1] = Estudiante("Maria", 22, false);
        grupo[1].agregarNota(10); grupo[1].agregarNota(9.5);
        grupo[2] = Estudiante("Luis", 19, true);
        grupo[2].agregarNota(6); grupo[2].agregarNota(7.5);
        int total = 3;
        guardarGrupoJson(grupo, total);

        int op = -1;
        while (op != 0) {
            cout << "\n1.Agregar 2.Ver 3.Editar 4.Borrar 0.Siguiente: ";
            if (!(cin >> op)) {
                cin.clear();
                cin.ignore(1000, '\n');
                op = -1;
                continue;
            }

            if (op == 1 && total < 10) {
                string nom;
                int ed;
                double cal;
                cout << "Nombre: ";
                getline(cin >> ws, nom);
                cout << "Edad: ";
                cin >> ed;
                cout << "Calificacion: ";
                cin >> cal;
                grupo[total] = Estudiante(nom, ed, true);
                grupo[total].agregarNota(cal);
                total++;
                guardarGrupoJson(grupo, total);
            } else if (op == 2) {
                Json gLeido = cargarArchivo("grupo.json");
                for (size_t i = 0; i < gLeido.tam(); i++) {
                    cout << "[" << i << "]";
                    Estudiante::desdeJson(gLeido[i]).mostrar();
                }
            } else if (op == 3) {
                int idx;
                cout << "Indice: ";
                cin >> idx;
                if (idx >= 0 && idx < total) {
                    string nom;
                    int ed;
                    double cal;
                    cout << "Nuevo nombre: ";
                    getline(cin >> ws, nom);
                    cout << "Nueva edad: ";
                    cin >> ed;
                    cout << "Nueva calificacion: ";
                    cin >> cal;
                    grupo[idx].setNombre(nom);
                    grupo[idx].setEdad(ed);
                    grupo[idx].limpiarNotas();
                    grupo[idx].agregarNota(cal);
                    guardarGrupoJson(grupo, total);
                }
            } else if (op == 4) {
                int idx;
                cout << "Indice: ";
                cin >> idx;
                if (idx >= 0 && idx < total) {
                    for (int i = idx; i < total - 1; i++) grupo[i] = grupo[i + 1];
                    total--;
                    guardarGrupoJson(grupo, total);
                }
            }
        }

        cout << "\n=== Parte 5: CRUD ADT Pila (pila.json) ===" << endl;
        Pila pila;
        for (int i = 0; i < total; i++) pila.push(grupo[i]);
        guardarArchivo("pila.json", pila.aJson());

        op = -1;
        while (op != 0) {
            cout << "\n1.Push 2.Ver 3.Editar 4.Pop 0.Salir: ";
            if (!(cin >> op)) {
                cin.clear();
                cin.ignore(1000, '\n');
                op = -1;
                continue;
            }

            if (op == 1) {
                string nom;
                int ed;
                double cal;
                cout << "Nombre: ";
                getline(cin >> ws, nom);
                cout << "Edad: ";
                cin >> ed;
                cout << "Calificacion: ";
                cin >> cal;
                Estudiante nuevo(nom, ed, true);
                nuevo.agregarNota(cal);
                pila.push(nuevo);
                guardarArchivo("pila.json", pila.aJson());
            } else if (op == 2) {
                Pila aux;
                aux.cargarDesdeJson(cargarArchivo("pila.json"));
                aux.mostrar();
            } else if (op == 3) {
                string buscar, nuevoNom;
                int nuevaEdad;
                cout << "Nombre a buscar: ";
                getline(cin >> ws, buscar);
                cout << "Nuevo nombre: ";
                getline(cin >> ws, nuevoNom);
                cout << "Nueva edad: ";
                cin >> nuevaEdad;
                if (pila.modificarPorNombre(buscar, nuevoNom, nuevaEdad)) {
                    guardarArchivo("pila.json", pila.aJson());
                }
            } else if (op == 4) {
                if (!pila.vacia()) {
                    Estudiante x = pila.pop();
                    cout << "Pop -> " << x.getNombre() << endl;
                    guardarArchivo("pila.json", pila.aJson());
                }
            }
        }

    } catch (const exception& ex) {
        cerr << "ERROR: " << ex.what() << endl;
        return 1;
    }
    return 0;
}
