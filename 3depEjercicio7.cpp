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

struct E { string c, a, b; double p; };
vector<string> N;
vector<E> R;
const string F = "arbol_general.json";
string T;
size_t P;

int ix(const string& n) { for (size_t i = 0; i < N.size(); i++) if (N[i] == n) return i; return -1; }
int ie(const string& c) { for (size_t i = 0; i < R.size(); i++) if (R[i].c == c) return i; return -1; }
int ve(int k, int u) { int a = ix(R[k].a), b = ix(R[k].b); return a == u ? b : (b == u ? a : -1); }
bool en(const vector<string>& v, const string& x) { return find(v.begin(), v.end(), x) != v.end(); }
void ok(const string& s) { if (s.empty() || s.find_first_of("\"\\") != string::npos) throw runtime_error("Nombre invalido"); }

void bfs(vector<int>& pad, vector<int>& ar, vector<int>& ord) {
    pad.assign(N.size(), -1); ar = pad; ord.clear();
    if (N.empty()) return;
    vector<bool> vis(N.size(), false);
    queue<int> q; q.push(0); vis[0] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); ord.push_back(u);
        for (size_t k = 0; k < R.size(); k++) {
            int v = ve(k, u);
            if (v >= 0 && !vis[v]) { vis[v] = true; pad[v] = u; ar[v] = k; q.push(v); }
        }
    }
}

void chk() {
    for (size_t i = 0; i < N.size(); i++)
        for (size_t j = i + 1; j < N.size(); j++)
            if (N[i] == N[j]) throw runtime_error("Nodo repetido: " + N[i]);
    for (size_t i = 0; i < R.size(); i++) {
        for (size_t j = i + 1; j < R.size(); j++)
            if (R[i].c == R[j].c) throw runtime_error("Ruta repetida: " + R[i].c);
        if (ix(R[i].a) < 0 || ix(R[i].b) < 0) throw runtime_error("La ruta '" + R[i].c + "' usa un nodo que no existe");
        if (R[i].a == R[i].b) throw runtime_error("La ruta '" + R[i].c + "' es un bucle");
        if (R[i].p < 0) throw runtime_error("La ruta '" + R[i].c + "' tiene peso negativo");
    }
    if (N.empty()) { if (!R.empty()) throw runtime_error("Hay rutas pero no hay nodos"); return; }
    vector<int> pad, ar, ord; bfs(pad, ar, ord);
    if (R.size() != N.size() - 1 || ord.size() != N.size())
        throw runtime_error("No es un arbol: con N nodos debe haber N-1 rutas y todos conectados");
}

string tk() {
    while (P < T.size() && isspace((unsigned char)T[P])) P++;
    if (P >= T.size()) throw runtime_error("JSON incompleto");
    char c = T[P];
    if (c == '"') {
        size_t q = T.find('"', P + 1);
        if (q == string::npos) throw runtime_error("JSON invalido");
        string s = T.substr(P + 1, q - P - 1); P = q + 1; return s;
    }
    if (strchr(",:[]{}", c)) { P++; return string(1, c); }
    size_t q = P;
    while (q < T.size() && !strchr(",:[]{} \n\r\t", T[q])) q++;
    string s = T.substr(P, q - P); P = q; return s;
}

void cargar() {
    ifstream in(F.c_str());
    if (!in) throw runtime_error("No se pudo abrir " + F);
    stringstream ss; ss << in.rdbuf(); T = ss.str(); P = 0;
    vector<string> n0 = N; vector<E> r0 = R;
    N.clear(); R.clear();
    try {
        if (tk() != "{") throw runtime_error("JSON invalido");
        string k, s, q;
        while ((k = tk()) != "}") {
            if (k == ",") continue;
            tk(); tk();
            while ((s = tk()) != "]") {
                if (s == ",") continue;
                if (k == "nodos") N.push_back(s);
                else if (k == "rutas") {
                    E e = E();
                    while ((q = tk()) != "}") {
                        if (q == ",") continue;
                        tk(); string v = tk();
                        if (q == "ni") e.a = v; else if (q == "nf") e.b = v;
                        else if (q == "ac") e.c = v; else if (q == "p") e.p = atof(v.c_str());
                    }
                    R.push_back(e);
                }
            }
        }
        chk();
    } catch (...) { N = n0; R = r0; throw; }
}

void guardar() {
    ofstream f(F.c_str());
    if (!f) throw runtime_error("No se pudo escribir " + F);
    vector<int> pad, ar, ord; bfs(pad, ar, ord);
    f << "{\n  \"nodos\": [";
    for (size_t i = 0; i < N.size(); i++) f << (i ? ", " : "") << "\"" << N[i] << "\"";
    f << "],\n  \"aristas\": [";
    for (size_t i = 0; i < R.size(); i++) f << (i ? ", " : "") << "\"" << R[i].c << "\"";
    f << "],\n  \"rutas\": [";
    bool pri = true;
    for (size_t i = 0; i < ord.size(); i++) {
        int v = ord[i]; if (ar[v] < 0) continue;
        f << (pri ? "\n" : ",\n") << "    {\"ni\": \"" << N[pad[v]] << "\", \"nf\": \"" << N[v]
          << "\", \"ac\": \"" << R[ar[v]].c << "\", \"p\": " << R[ar[v]].p << "}";
        pri = false;
    }
    f << "\n  ]\n}\n";
}

void ejemplo() {
    const char* d[][3] = {{"a", "A", "F"}, {"c", "A", "B"}, {"n", "F", "E"}, {"d", "B", "C"}, {"b", "C", "D"}};
    double w[] = {2, 4, 3, 2, 1};
    N.clear(); R.clear();
    for (char c = 'A'; c <= 'F'; c++) N.push_back(string(1, c));
    for (int i = 0; i < 5; i++) { E e = {d[i][0], d[i][1], d[i][2], w[i]}; R.push_back(e); }
}

void pr(int u, const string& pre, const vector<int>& pad, const vector<int>& ar) {
    vector<int> h;
    for (size_t v = 0; v < N.size(); v++) if (pad[v] == u) h.push_back(v);
    for (size_t i = 0; i < h.size(); i++) {
        bool ult = (i + 1 == h.size());
        cout << pre << (ult ? "`-- " : "|-- ") << N[h[i]] << "  [" << R[ar[h[i]]].c << ", p=" << R[ar[h[i]]].p << "]\n";
        pr(h[i], pre + (ult ? "    " : "|   "), pad, ar);
    }
}

void info() {
    if (N.empty()) { cout << "(arbol vacio)\n"; return; }
    vector<int> pad, ar, ord; bfs(pad, ar, ord);
    vector<int> prof(N.size(), 0), hij(N.size(), 0);
    int alt = 0, hojas = 0; double tot = 0;
    for (size_t i = 0; i < ord.size(); i++) {
        int v = ord[i];
        if (pad[v] >= 0) { prof[v] = prof[pad[v]] + 1; hij[pad[v]]++; tot += R[ar[v]].p; }
        alt = max(alt, prof[v]);
    }
    for (size_t v = 0; v < N.size(); v++) if (!hij[v]) hojas++;
    cout << "Raiz:        " << N[0] << "\nNodos:       " << N.size() << "\nRutas:       " << R.size()
         << "\nAltura:      " << alt << "\nHojas:       " << hojas << "\nPeso total:  " << tot << endl;
}

void ins(const string& n, const string& pa, const string& c, double p) {
    ok(n);
    if (ix(n) >= 0) throw runtime_error("Ya existe el nodo " + n);
    if (!N.empty()) {
        ok(c);
        if (ix(pa) < 0) throw runtime_error("El nodo padre no existe: " + pa);
        if (ie(c) >= 0) throw runtime_error("Ya existe la arista " + c);
        if (p < 0) throw runtime_error("Peso invalido (debe ser un numero >= 0)");
        E e = {c, pa, n, p}; R.push_back(e);
    }
    N.push_back(n);
}

void edN(const string& v, const string& n) {
    int i = ix(v);
    if (i < 0) throw runtime_error("No existe el nodo " + v);
    ok(n);
    if (n != v && ix(n) >= 0) throw runtime_error("Ya existe el nodo " + n);
    N[i] = n;
    for (size_t k = 0; k < R.size(); k++) { if (R[k].a == v) R[k].a = n; if (R[k].b == v) R[k].b = n; }
}

void edR(const string& c, const string& nc, double p) {
    int k = ie(c);
    if (k < 0) throw runtime_error("No existe la arista " + c);
    ok(nc);
    if (nc != c && ie(nc) >= 0) throw runtime_error("Ya existe la arista " + nc);
    if (p < 0) throw runtime_error("Peso invalido (debe ser un numero >= 0)");
    R[k].c = nc; R[k].p = p;
}

vector<string> sub(const string& x) {
    int s = ix(x);
    if (s < 0) throw runtime_error("No existe el nodo " + x);
    vector<int> pad, ar, ord; bfs(pad, ar, ord);
    vector<string> r;
    for (size_t v = 0; v < N.size(); v++) {
        int u = v;
        while (u != -1 && u != s) u = pad[u];
        if (u == s) r.push_back(N[v]);
    }
    return r;
}

void ruta(const string& o, const string& d) {
    int s = ix(o), t = ix(d), n = N.size();
    if (s < 0 || t < 0) throw runtime_error("Nodo inexistente");
    const double INF = 1e18;
    vector<double> dist(n, INF); vector<int> prev(n, -1), pk(n, -1); vector<bool> vis(n, false);
    dist[s] = 0;
    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++) if (!vis[i] && dist[i] < INF && (u < 0 || dist[i] < dist[u])) u = i;
        if (u < 0 || u == t) break;
        vis[u] = true;
        for (size_t k = 0; k < R.size(); k++) {
            int v = ve(k, u);
            if (v >= 0 && !vis[v] && dist[u] + R[k].p < dist[v]) { dist[v] = dist[u] + R[k].p; prev[v] = u; pk[v] = k; }
        }
    }
    if (dist[t] >= INF) { cout << "NO existe ruta entre esos nodos.\n"; return; }
    vector<int> c;
    for (int v = t; v != -1; v = prev[v]) c.push_back(v);
    reverse(c.begin(), c.end());
    cout << "Ruta mas corta: ";
    for (size_t i = 0; i < c.size(); i++) cout << N[c[i]];
    cout << "   aristas: ";
    for (size_t i = 1; i < c.size(); i++) cout << R[pk[c[i]]].c << " ";
    cout << "  costo total: " << dist[t] << endl;
}

string s(const char* m) { string x; cout << m; cin >> x; return x; }
double d(const char* m) { double x; cout << m; if (cin >> x) return x; cin.clear(); cin.ignore(10000, '\n'); return -1; }

int main() {
    int op = -1;
    try {
        ifstream t(F.c_str());
        if (!t) { ejemplo(); guardar(); cout << "Se creo " << F << " de ejemplo.\n"; }
        cargar(); cout << "Archivo " << F << " cargado.\n";
    } catch (exception& e) { cerr << "ERROR: " << e.what() << endl; }

    do {
        cout << "\n===== ARBOL (NODOS Y RUTAS) =====\n"
             << "  1. Mostrar arbol\n  2. Listar nodos y rutas\n  3. Insertar nodo (hijo de un nodo existente)\n"
             << "  4. Editar nodo (cambiar nombre)\n  5. Editar ruta (arista y peso)\n  6. Borrar nodo (con su subarbol)\n"
             << "  7. Ruta mas corta (Dijkstra)\n  8. Informacion del arbol\n  9. Guardar en " << F << "\n"
             << " 10. Cargar desde " << F << "\n 11. Cargar arbol de ejemplo\n  0. Salir\nOpcion: ";
        if (!(cin >> op)) {
            if (cin.eof()) break;
            cin.clear(); cin.ignore(10000, '\n'); op = -1;
            cout << "Opcion invalida.\n"; continue;
        }
        try {
            switch (op) {
            case 1: {
                if (N.empty()) { cout << "(arbol vacio)\n"; break; }
                vector<int> pad, ar, ord; bfs(pad, ar, ord);
                cout << N[0] << "  (raiz)\n"; pr(0, "", pad, ar);
                break;
            }
            case 2:
                cout << "Nodos: ";
                if (N.empty()) cout << "(ninguno)";
                for (size_t i = 0; i < N.size(); i++) cout << N[i] << " ";
                cout << "\nRutas (ni -> nf, arista, peso):\n";
                if (R.empty()) cout << "  (ninguna)\n";
                for (size_t k = 0; k < R.size(); k++)
                    cout << "  " << R[k].a << " -> " << R[k].b << "   arista " << R[k].c << "   p=" << R[k].p << endl;
                break;
            case 3: {
                bool raiz = N.empty();
                string a = s(raiz ? "Nombre de la raiz: " : "Nombre del nodo nuevo: "), b, c;
                double p = 0;
                if (!raiz) { b = s("Nodo padre: "); c = s("Codigo de la arista: "); p = d("Peso: "); }
                ins(a, b, c, p);
                cout << (raiz ? "Raiz insertada.\n" : "Nodo insertado.\n");
                break;
            }
            case 4: {
                string a = s("Nodo a editar: "), b = s("Nombre nuevo: ");
                edN(a, b); cout << "Nodo editado.\n";
                break;
            }
            case 5: {
                string a = s("Codigo de la arista a editar: "), b = s("Codigo nuevo: ");
                double p = d("Peso nuevo: ");
                edR(a, b, p); cout << "Ruta editada.\n";
                break;
            }
            case 6: {
                string a = s("Nodo a borrar: ");
                vector<string> sb = sub(a);
                if (sb.size() > 1) {
                    string c;
                    cout << "Se borraran " << sb.size() << " nodos (el nodo y sus descendientes). Confirmar (s/n): ";
                    cin >> c;
                    if (c != "s" && c != "S") { cout << "Cancelado.\n"; break; }
                }
                vector<string> n2; vector<E> r2;
                for (size_t i = 0; i < N.size(); i++) if (!en(sb, N[i])) n2.push_back(N[i]);
                for (size_t k = 0; k < R.size(); k++) if (!en(sb, R[k].a) && !en(sb, R[k].b)) r2.push_back(R[k]);
                N = n2; R = r2;
                cout << "Borrados " << sb.size() << " nodo(s).\n";
                break;
            }
            case 7: {
                string a = s("Nodo origen: "), b = s("Nodo destino: ");
                ruta(a, b);
                break;
            }
            case 8: info(); break;
            case 9: guardar(); cout << "Arbol guardado en " << F << endl; break;
            case 10: cargar(); cout << "Arbol cargado desde " << F << endl; break;
            case 11: ejemplo(); cout << "Arbol de ejemplo cargado.\n"; break;
            case 0: cout << "Hasta luego.\n"; break;
            default: cout << "Opcion invalida.\n";
            }
        } catch (exception& e) { cerr << "ERROR: " << e.what() << endl; }
    } while (op != 0);
    return 0;
}