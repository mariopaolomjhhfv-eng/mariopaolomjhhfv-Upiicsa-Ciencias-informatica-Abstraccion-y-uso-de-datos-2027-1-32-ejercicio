#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <stdexcept>

using namespace std;

struct Ruta {
    string arista, ni, nf;
    double peso;
};

vector<string> nodos;
vector<Ruta> rutas;
const string ARCHIVO = "arbol_general.json";
string textoJson;
size_t pos;

int buscarNodo(const string& nombre) {
    for (size_t i = 0; i < nodos.size(); i++) {
        if (nodos[i] == nombre) return i;
    }
    return -1;
}

int buscarArista(const string& codigo) {
    for (size_t i = 0; i < rutas.size(); i++) {
        if (rutas[i].arista == codigo) return i;
    }
    return -1;
}

int vecino(int k, int u) {
    int a = buscarNodo(rutas[k].ni);
    int b = buscarNodo(rutas[k].nf);
    if (a == u) return b;
    if (b == u) return a;
    return -1;
}

void recorrerBFS(vector<int>& padre, vector<int>& aristaPadre, vector<int>& orden) {
    padre.assign(nodos.size(), -1);
    aristaPadre = padre;
    orden.clear();
    if (nodos.empty()) return;

    vector<bool> visitado(nodos.size(), false);
    queue<int> cola;
    cola.push(0);
    visitado[0] = true;

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        orden.push_back(u);
        for (size_t k = 0; k < rutas.size(); k++) {
            int v = vecino(k, u);
            if (v >= 0 && !visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                aristaPadre[v] = k;
                cola.push(v);
            }
        }
    }
}

void validarArbol() {
    for (size_t i = 0; i < rutas.size(); i++) {
        if (buscarNodo(rutas[i].ni) < 0 || buscarNodo(rutas[i].nf) < 0)
            throw runtime_error("Nodo inexistente en ruta " + rutas[i].arista);
        if (rutas[i].ni == rutas[i].nf)
            throw runtime_error("Bucle no permitido en ruta " + rutas[i].arista);
    }
    if (nodos.empty()) return;

    vector<int> padre, aristaPadre, orden;
    recorrerBFS(padre, aristaPadre, orden);
    if (rutas.size() != nodos.size() - 1 || orden.size() != nodos.size()) {
        throw runtime_error("No cumple propiedad de arbol (debe ser conexo y tener N-1 aristas)");
    }
}

string leerToken() {
    while (pos < textoJson.size() && isspace((unsigned char)textoJson[pos])) pos++;
    if (pos >= textoJson.size()) throw runtime_error("JSON incompleto");
    char c = textoJson[pos];
    if (c == '"') {
        size_t fin = textoJson.find('"', pos + 1);
        if (fin == string::npos) throw runtime_error("JSON invalido");
        string s = textoJson.substr(pos + 1, fin - pos - 1);
        pos = fin + 1;
        return s;
    }
    if (strchr(",:[]{}", c)) {
        pos++;
        return string(1, c);
    }
    size_t fin = pos;
    while (fin < textoJson.size() && !strchr(",:[]{} \n\r\t", textoJson[fin])) fin++;
    string s = textoJson.substr(pos, fin - pos);
    pos = fin;
    return s;
}

void cargarJSON() {
    ifstream in(ARCHIVO.c_str());
    if (!in) throw runtime_error("No se pudo abrir " + ARCHIVO);
    stringstream ss;
    ss << in.rdbuf();
    textoJson = ss.str();
    pos = 0;

    vector<string> nodosBackup = nodos;
    vector<Ruta> rutasBackup = rutas;
    nodos.clear();
    rutas.clear();

    try {
        if (leerToken() != "{") throw runtime_error("JSON invalido");
        string clave, elem, campo;
        while ((clave = leerToken()) != "}") {
            if (clave == ",") continue;
            leerToken(); // :
            leerToken(); // [
            while ((elem = leerToken()) != "]") {
                if (elem == ",") continue;
                if (clave == "nodos") {
                    nodos.push_back(elem);
                } else if (clave == "rutas") {
                    Ruta r;
                    while ((campo = leerToken()) != "}") {
                        if (campo == ",") continue;
                        leerToken(); // :
                        string val = leerToken();
                        if (campo == "ni") r.ni = val;
                        else if (campo == "nf") r.nf = val;
                        else if (campo == "ac") r.arista = val;
                        else if (campo == "p") r.peso = atof(val.c_str());
                    }
                    rutas.push_back(r);
                }
            }
        }
        validarArbol();
    } catch (...) {
        nodos = nodosBackup;
        rutas = rutasBackup;
        throw;
    }
}

void guardarJSON() {
    ofstream f(ARCHIVO.c_str());
    vector<int> padre, aristaPadre, orden;
    recorrerBFS(padre, aristaPadre, orden);

    f << "{\n  \"nodos\": [";
    for (size_t i = 0; i < nodos.size(); i++)
        f << (i ? ", " : "") << "\"" << nodos[i] << "\"";

    f << "],\n  \"aristas\": [";
    for (size_t i = 0; i < rutas.size(); i++)
        f << (i ? ", " : "") << "\"" << rutas[i].arista << "\"";

    f << "],\n  \"rutas\": [";
    bool primero = true;
    for (size_t i = 0; i < orden.size(); i++) {
        int v = orden[i];
        if (aristaPadre[v] < 0) continue;
        f << (primero ? "\n" : ",\n")
          << "    {\"ni\": \"" << nodos[padre[v]] << "\", \"nf\": \"" << nodos[v]
          << "\", \"ac\": \"" << rutas[aristaPadre[v]].arista << "\", \"p\": " << rutas[aristaPadre[v]].peso << "}";
        primero = false;
    }
    f << "\n  ]\n}\n";
}

void crearEjemplo() {
    const char* datos[][3] = {{"a", "A", "F"}, {"c", "A", "B"}, {"n", "F", "E"}, {"d", "B", "C"}, {"b", "C", "D"}};
    double pesos[] = {2, 4, 3, 2, 1};
    nodos.clear();
    rutas.clear();
    for (char c = 'A'; c <= 'F'; c++) nodos.push_back(string(1, c));
    for (int i = 0; i < 5; i++) {
        Ruta r = {datos[i][0], datos[i][1], datos[i][2], pesos[i]};
        rutas.push_back(r);
    }
}

void imprimirArbol(int u, const string& prefijo, const vector<int>& padre, const vector<int>& aristaPadre) {
    vector<int> hijos;
    for (size_t v = 0; v < nodos.size(); v++) {
        if (padre[v] == u) hijos.push_back(v);
    }
    for (size_t i = 0; i < hijos.size(); i++) {
        bool ultimo = (i + 1 == hijos.size());
        cout << prefijo << (ultimo ? "`-- " : "|-- ") << nodos[hijos[i]]
             << " [" << rutas[aristaPadre[hijos[i]]].arista << ", p=" << rutas[aristaPadre[hijos[i]]].peso << "]\n";
        imprimirArbol(hijos[i], prefijo + (ultimo ? "    " : "|   "), padre, aristaPadre);
    }
}

void dijkstra(const string& origen, const string& destino) {
    int s = buscarNodo(origen), t = buscarNodo(destino), n = nodos.size();
    if (s < 0 || t < 0) {
        cout << "Nodo no valido.\n";
        return;
    }
    const double INF = 1e18;
    vector<double> dist(n, INF);
    vector<int> previo(n, -1);
    vector<bool> visitado(n, false);
    dist[s] = 0;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && dist[i] < INF && (u < 0 || dist[i] < dist[u])) u = i;
        }
        if (u < 0 || u == t) break;
        visitado[u] = true;

        for (size_t k = 0; k < rutas.size(); k++) {
            int v = vecino(k, u);
            if (v >= 0 && !visitado[v] && dist[u] + rutas[k].peso < dist[v]) {
                dist[v] = dist[u] + rutas[k].peso;
                previo[v] = u;
            }
        }
    }

    if (dist[t] >= INF) {
        cout << "No hay ruta.\n";
        return;
    }

    vector<int> camino;
    for (int v = t; v != -1; v = previo[v]) camino.push_back(v);
    reverse(camino.begin(), camino.end());

    cout << "Ruta mas corta: ";
    for (size_t i = 0; i < camino.size(); i++) {
        cout << nodos[camino[i]] << (i + 1 < camino.size() ? " -> " : "");
    }
    cout << "\nCosto total: " << dist[t] << "\n";
}

int main() {
    ifstream test(ARCHIVO.c_str());
    if (!test) {
        crearEjemplo();
        guardarJSON();
    }
    try {
        cargarJSON();
    } catch (exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    int op = -1;
    while (op != 0) {
        cout << "\n1.Ver arbol  2.Agregar nodo  3.Editar peso ruta  4.Borrar nodo hoja  5.Dijkstra  0.Salir: ";
        if (!(cin >> op)) {
            cin.clear();
            cin.ignore(1000, '\n');
            op = -1;
            continue;
        }

        if (op == 1) {
            if (nodos.empty()) { cout << "(vacio)\n"; continue; }
            vector<int> padre, aristaPadre, orden;
            recorrerBFS(padre, aristaPadre, orden);
            cout << nodos[0] << " (raiz)\n";
            imprimirArbol(0, "", padre, aristaPadre);
        } else if (op == 2) {
            string nuevo, padre, arista;
            double peso;
            cout << "Nodo nuevo: "; cin >> nuevo;
            cout << "Nodo padre: "; cin >> padre;
            cout << "Codigo arista: "; cin >> arista;
            cout << "Peso: "; cin >> peso;
            if (buscarNodo(nuevo) == -1 && buscarNodo(padre) != -1 && buscarArista(arista) == -1) {
                nodos.push_back(nuevo);
                rutas.push_back({arista, padre, nuevo, peso});
                guardarJSON();
            } else {
                cout << "Datos invalidos.\n";
            }
        } else if (op == 3) {
            string arista;
            double peso;
            cout << "Codigo arista: "; cin >> arista;
            int k = buscarArista(arista);
            if (k != -1) {
                cout << "Nuevo peso: "; cin >> peso;
                rutas[k].peso = peso;
                guardarJSON();
            } else {
                cout << "Arista no encontrada.\n";
            }
        } else if (op == 4) {
            string nom;
            cout << "Nodo hoja a borrar: "; cin >> nom;
            int idx = buscarNodo(nom);
            if (idx > 0) {
                int conexiones = 0, rutaIdx = -1;
                for (size_t k = 0; k < rutas.size(); k++) {
                    if (rutas[k].ni == nom || rutas[k].nf == nom) {
                        conexiones++;
                        rutaIdx = k;
                    }
                }
                if (conexiones == 1) {
                    nodos.erase(nodos.begin() + idx);
                    rutas.erase(rutas.begin() + rutaIdx);
                    guardarJSON();
                } else {
                    cout << "Solo se pueden borrar nodos hoja (sin hijos) para mantener el arbol.\n";
                }
            } else {
                cout << "No se puede borrar la raiz o nodo inexistente.\n";
            }
        } else if (op == 5) {
            string u, v;
            cout << "Origen: "; cin >> u;
            cout << "Destino: "; cin >> v;
            dijkstra(u, v);
        }
    }
    return 0;
}