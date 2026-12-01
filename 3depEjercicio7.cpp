#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <queue>
#include <algorithm>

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

class Arbol {
private:
    struct Nodo {
        int dato;
        Nodo* izq;
        Nodo* der;
        Nodo(int d) : dato(d), izq(0), der(0) {}
    };
    Nodo* raiz;
    int cant;

    Arbol(const Arbol&);
    Arbol& operator=(const Arbol&);

    Nodo* insertar(Nodo* n, int x, bool& ok) {
        if (n == 0) { ok = true; return new Nodo(x); }
        if (x < n->dato)      n->izq = insertar(n->izq, x, ok);
        else if (x > n->dato) n->der = insertar(n->der, x, ok);
        else ok = false;
        return n;
    }

    Nodo* minimoNodo(Nodo* n) const {
        while (n->izq != 0) n = n->izq;
        return n;
    }

    Nodo* eliminar(Nodo* n, int x, bool& ok) {
        if (n == 0) { ok = false; return 0; }
        if (x < n->dato)      n->izq = eliminar(n->izq, x, ok);
        else if (x > n->dato) n->der = eliminar(n->der, x, ok);
        else {
            ok = true;
            if (n->izq == 0) { Nodo* r = n->der; delete n; return r; }
            if (n->der == 0) { Nodo* l = n->izq; delete n; return l; }
            Nodo* suc = minimoNodo(n->der);
            n->dato = suc->dato;
            bool aux;
            n->der = eliminar(n->der, suc->dato, aux);
        }
        return n;
    }

    void liberar(Nodo* n) {
        if (n == 0) return;
        liberar(n->izq);
        liberar(n->der);
        delete n;
    }

    int altura(Nodo* n) const {
        if (n == 0) return 0;
        return 1 + max(altura(n->izq), altura(n->der));
    }

    int hojas(Nodo* n) const {
        if (n == 0) return 0;
        if (n->izq == 0 && n->der == 0) return 1;
        return hojas(n->izq) + hojas(n->der);
    }

    void preorden(Nodo* n, vector<int>& v) const {
        if (n == 0) return;
        v.push_back(n->dato); preorden(n->izq, v); preorden(n->der, v);
    }
    void inorden(Nodo* n, vector<int>& v) const {
        if (n == 0) return;
        inorden(n->izq, v); v.push_back(n->dato); inorden(n->der, v);
    }
    void postorden(Nodo* n, vector<int>& v) const {
        if (n == 0) return;
        postorden(n->izq, v); postorden(n->der, v); v.push_back(n->dato);
    }

    void dibujar(Nodo* n, int nivel) const {
        if (n == 0) return;
        dibujar(n->der, nivel + 1);
        cout << string(nivel * 6, ' ') << n->dato << endl;
        dibujar(n->izq, nivel + 1);
    }

    Json nodoAJson(Nodo* n) const {
        if (n == 0) return Json();
        Json j = Json::Objeto();
        j.poner("valor", Json::Num(n->dato));
        j.poner("izq", nodoAJson(n->izq));
        j.poner("der", nodoAJson(n->der));
        return j;
    }

    void cargarNodo(const Json& j) {
        if (j.tipo == Json::NULO) return;
        bool ok;
        raiz = insertar(raiz, (int)j["valor"].n, ok);
        if (ok) cant++;
        cargarNodo(j["izq"]);
        cargarNodo(j["der"]);
    }

public:
    Arbol() : raiz(0), cant(0) {}
    ~Arbol() { liberar(raiz); }

    bool vacio() const { return raiz == 0; }
    int tamano() const { return cant; }

    bool insertar(int x) {
        bool ok = false;
        raiz = insertar(raiz, x, ok);
        if (ok) cant++;
        return ok;
    }

    bool eliminar(int x) {
        bool ok = false;
        raiz = eliminar(raiz, x, ok);
        if (ok) cant--;
        return ok;
    }

    bool ruta(int x, vector<int>& camino) const {
        camino.clear();
        Nodo* n = raiz;
        while (n != 0) {
            camino.push_back(n->dato);
            if (x == n->dato) return true;
            n = (x < n->dato) ? n->izq : n->der;
        }
        camino.clear();
        return false;
    }

    int altura() const { return altura(raiz); }
    int hojas() const { return hojas(raiz); }
    bool minimo(int& m) const { if (!raiz) return false; m = minimoNodo(raiz)->dato; return true; }
    bool maximo(int& m) const {
        if (!raiz) return false;
        Nodo* n = raiz;
        while (n->der) n = n->der;
        m = n->dato;
        return true;
    }

    vector<int> preorden() const  { vector<int> v; preorden(raiz, v);  return v; }
    vector<int> inorden() const   { vector<int> v; inorden(raiz, v);   return v; }
    vector<int> postorden() const { vector<int> v; postorden(raiz, v); return v; }

    vector<int> porNiveles() const {
        vector<int> v;
        if (!raiz) return v;
        queue<Nodo*> q;
        q.push(raiz);
        while (!q.empty()) {
            Nodo* n = q.front(); q.pop();
            v.push_back(n->dato);
            if (n->izq) q.push(n->izq);
            if (n->der) q.push(n->der);
        }
        return v;
    }

    void dibujar() const {
        if (!raiz) { cout << "(arbol vacio)" << endl; return; }
        cout << "(la raiz esta a la izquierda; arriba = hijo derecho)" << endl;
        dibujar(raiz, 0);
    }

    void vaciar() { liberar(raiz); raiz = 0; cant = 0; }

    Json aJson() const { return nodoAJson(raiz); }

    void cargarDesdeJson(const Json& j) {
        vaciar();
        cargarNodo(j);
    }
};

void imprimir(const string& titulo, const vector<int>& v) {
    cout << titulo;
    if (v.empty()) cout << "(vacio)";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << " ";
    cout << endl;
}

bool leerEntero(const string& msg, int& x) {
    cout << msg;
    if (cin >> x) return true;
    if (cin.eof()) return false;
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Entrada invalida." << endl;
    return false;
}

int main() {
    Arbol arbol;
    const string archivo = "arbol.json";
    int op = -1, x;

    do {
        cout << "\n===== ARBOL BINARIO DE BUSQUEDA =====\n"
             << " 1. Insertar un valor\n"
             << " 2. Eliminar un valor\n"
             << " 3. Buscar un valor (muestra la ruta desde la raiz)\n"
             << " 4. Mostrar recorridos (pre, in, post, por niveles)\n"
             << " 5. Informacion (tamano, altura, hojas, minimo, maximo)\n"
             << " 6. Dibujar el arbol\n"
             << " 7. Guardar en " << archivo << "\n"
             << " 8. Cargar desde " << archivo << "\n"
             << " 9. Cargar arbol de ejemplo\n"
             << " 0. Salir\n"
             << "Opcion: ";
        if (!(cin >> op)) {
            if (cin.eof()) break;
            cin.clear(); cin.ignore(10000, '\n'); op = -1;
            cout << "Opcion invalida." << endl;
            continue;
        }

        try {
            switch (op) {
            case 1:
                if (leerEntero("Valor a insertar: ", x))
                    cout << (arbol.insertar(x) ? "Insertado." : "Ya existe, no se inserto.") << endl;
                break;
            case 2:
                if (leerEntero("Valor a eliminar: ", x))
                    cout << (arbol.eliminar(x) ? "Eliminado." : "No existe ese valor.") << endl;
                break;
            case 3:
                if (leerEntero("Valor a buscar: ", x)) {
                    vector<int> camino;
                    if (arbol.ruta(x, camino)) {
                        imprimir("Encontrado. Ruta desde la raiz: ", camino);
                    } else cout << "No se encontro el " << x << "." << endl;
                }
                break;
            case 4:
                imprimir("Preorden:    ", arbol.preorden());
                imprimir("Inorden:     ", arbol.inorden());
                imprimir("Postorden:   ", arbol.postorden());
                imprimir("Por niveles: ", arbol.porNiveles());
                break;
            case 5: {
                cout << "Tamano: " << arbol.tamano() << "\nAltura: " << arbol.altura()
                     << "\nHojas:  " << arbol.hojas() << endl;
                int m;
                if (arbol.minimo(m)) cout << "Minimo: " << m << endl;
                if (arbol.maximo(m)) cout << "Maximo: " << m << endl;
                break;
            }
            case 6:
                arbol.dibujar();
                break;
            case 7:
                guardarArchivo(archivo, arbol.aJson());
                cout << "Arbol guardado en " << archivo << endl;
                break;
            case 8:
                arbol.cargarDesdeJson(cargarArchivo(archivo));
                cout << "Arbol cargado: " << arbol.tamano() << " nodos." << endl;
                break;
            case 9: {
                arbol.vaciar();
                int ej[] = {50, 30, 70, 20, 40, 60, 80};
                for (int i = 0; i < 7; i++) arbol.insertar(ej[i]);
                cout << "Arbol de ejemplo cargado." << endl;
                break;
            }
            case 0:
                cout << "Hasta luego." << endl;
                break;
            default:
                cout << "Opcion invalida." << endl;
            }
        } catch (const exception& ex) {
            cerr << "ERROR: " << ex.what() << endl;
        }
    } while (op != 0);

    return 0;
}