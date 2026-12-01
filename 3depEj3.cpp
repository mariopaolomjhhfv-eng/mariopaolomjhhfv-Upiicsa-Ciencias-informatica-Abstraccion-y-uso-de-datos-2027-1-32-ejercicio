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

class ListaEstudiantes {
private:
    vector<Estudiante> datos;

public:
    void agregar(const Estudiante& e) { datos.push_back(e); }
    size_t cantidad() const { return datos.size(); }

    const Estudiante* buscar(const string& nombre) const {
        for (size_t i = 0; i < datos.size(); i++)
            if (datos[i].getNombre() == nombre) return &datos[i];
        return 0;
    }

    Json aJson() const {
        Json j = Json::Arreglo();
        for (size_t i = 0; i < datos.size(); i++) j.agregar(datos[i].aJson());
        return j;
    }

    static ListaEstudiantes desdeJson(const Json& j) {
        ListaEstudiantes l;
        for (size_t i = 0; i < j.tam(); i++)
            l.agregar(Estudiante::desdeJson(j[i]));
        return l;
    }

    void mostrar() const {
        for (size_t i = 0; i < datos.size(); i++) datos[i].mostrar();
    }
};

int main() {
    try {
        cout << "Parte 1: Datos basicos" << endl;
        Json basico = Json::Objeto();
        basico.poner("nombre", Json::Texto("Ana Lopez"));
        basico.poner("edad", Json::Num(21));
        basico.poner("estatura", Json::Num(1.65));
        basico.poner("becado", Json::Bool(true));
        basico.poner("comentario", Json::Texto("Dijo: \"hola\"\nLinea 2"));

        guardarArchivo("datos_basicos.json", basico);

        Json leido = cargarArchivo("datos_basicos.json");
        cout << "Nombre:   " << leido["nombre"].s << endl;
        cout << "Edad:     " << (int)leido["edad"].n << endl;
        cout << "Estatura: " << leido["estatura"].n << endl;
        cout << "Becado:   " << (leido["becado"].b ? "si" : "no") << endl;
        cout << "Coment.:  " << leido["comentario"].s << endl;

        cout << "\nParte 2: Arreglos" << endl;

        int numeros[5] = {10, 20, 30, 40, 50};
        vector<string> frutas;
        frutas.push_back("manzana");
        frutas.push_back("mango");
        frutas.push_back("pera");
        int matriz[2][3] = { {1, 2, 3}, {4, 5, 6} };

        Json docArr = Json::Objeto();

        Json jNum = Json::Arreglo();
        for (int i = 0; i < 5; i++) jNum.agregar(Json::Num(numeros[i]));
        docArr.poner("numeros", jNum);

        Json jFrutas = Json::Arreglo();
        for (size_t i = 0; i < frutas.size(); i++) jFrutas.agregar(Json::Texto(frutas[i]));
        docArr.poner("frutas", jFrutas);

        Json jMat = Json::Arreglo();                 
        for (int f = 0; f < 2; f++) {
            Json fila = Json::Arreglo();
            for (int c = 0; c < 3; c++) fila.agregar(Json::Num(matriz[f][c]));
            jMat.agregar(fila);
        }
        docArr.poner("matriz", jMat);

        guardarArchivo("arreglos.json", docArr);

        Json la = cargarArchivo("arreglos.json");
        int numerosLeidos[5];
        for (size_t i = 0; i < la["numeros"].tam(); i++)
            numerosLeidos[i] = (int)la["numeros"][i].n;

        cout << "Numeros: ";
        for (int i = 0; i < 5; i++) cout << numerosLeidos[i] << " ";
        cout << "\nFrutas:  ";
        for (size_t i = 0; i < la["frutas"].tam(); i++) cout << la["frutas"][i].s << " ";
        cout << "\nMatriz:" << endl;
        for (size_t f = 0; f < la["matriz"].tam(); f++) {
            cout << "  ";
            for (size_t c = 0; c < la["matriz"][f].tam(); c++)
                cout << (int)la["matriz"][f][c].n << " ";
            cout << endl;
        }

        cout << "\nParte 3: ADT (Estudiante y ListaEstudiantes)" << endl;

        ListaEstudiantes lista;
        Estudiante e1("Carlos", 20, true);
        e1.agregarNota(8.5); e1.agregarNota(9.0); e1.agregarNota(7.5);
        Estudiante e2("Maria", 22, false);
        e2.agregarNota(10); e2.agregarNota(9.5);
        lista.agregar(e1);
        lista.agregar(e2);

        guardarArchivo("estudiantes.json", lista.aJson());
        cout << "Guardados " << lista.cantidad() << " estudiantes en estudiantes.json" << endl;

        ListaEstudiantes cargada = ListaEstudiantes::desdeJson(cargarArchivo("estudiantes.json"));
        cout << "Leidos " << cargada.cantidad() << " estudiantes:" << endl;
        cargada.mostrar();

        const Estudiante* r = cargada.buscar("Maria");
        if (r) cout << "\nBusqueda: encontre a " << r->getNombre()
                    << " con promedio " << r->promedio() << endl;

        cout << "\nContenido de estudiantes.json:\n"
             << cargada.aJson().serializar() << endl;

    } catch (const exception& ex) {
        cerr << "ERROR: " << ex.what() << endl;
        return 1;
    }
    return 0;
}