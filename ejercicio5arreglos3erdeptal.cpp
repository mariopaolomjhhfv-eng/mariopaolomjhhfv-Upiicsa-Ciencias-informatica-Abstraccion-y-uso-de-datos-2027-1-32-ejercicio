#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_NODOS = 10;
const int INF = 999999;

class Grafo {
private:
    string nodos[MAX_NODOS];
    int matriz[MAX_NODOS][MAX_NODOS];
    int totalNodos;

    int obtenerIndice(string nombre) {
        for (int i = 0; i < totalNodos; i++) {
            if (nodos[i] == nombre) return i;
        }
        return -1;
    }

public:
    Grafo() {
        totalNodos = 0;
        for (int i = 0; i < MAX_NODOS; i++) {
            for (int j = 0; j < MAX_NODOS; j++) {
                matriz[i][j] = (i == j) ? 0 : INF;
            }
        }
    }

    void agregarNodo(string nombre) {
        if (obtenerIndice(nombre) == -1 && totalNodos < MAX_NODOS) {
            nodos[totalNodos++] = nombre;
        }
    }

    void agregarArista(string origen, string destino, int peso) {
        int u = obtenerIndice(origen);
        int v = obtenerIndice(destino);
        if (u != -1 && v != -1 && u != v) {
            matriz[u][v] = peso;
            matriz[v][u] = peso;
        }
    }

    void eliminarArista(string origen, string destino) {
        int u = obtenerIndice(origen);
        int v = obtenerIndice(destino);
        if (u != -1 && v != -1 && u != v) {
            matriz[u][v] = INF;
            matriz[v][u] = INF;
        }
    }

    void guardarEnArchivo(string nombreArchivo) {
        ofstream out(nombreArchivo);
        out << "NODOS\n";
        for (int i = 0; i < totalNodos; i++) {
            out << nodos[i] << (i < totalNodos - 1 ? "," : "");
        }
        out << "\nRUTAS\n";
        char letra = 'a';
        for (int i = 0; i < totalNodos; i++) {
            for (int j = i + 1; j < totalNodos; j++) {
                if (matriz[i][j] != INF) {
                    out << nodos[i] << "," << nodos[j] << "," << letra++ << "," << matriz[i][j] << "\n";
                }
            }
        }
        out.close();
    }

    void cargarDesdeArchivo(string nombreArchivo) {
        ifstream in(nombreArchivo);
        string linea;
        bool leyendoRutas = false;

        while (getline(in, linea)) {
            if (linea.empty()) continue;
            if (linea == "NODOS") {
                leyendoRutas = false;
                continue;
            }
            if (linea == "RUTAS") {
                leyendoRutas = true;
                continue;
            }

            if (!leyendoRutas) {
                stringstream ss(linea);
                string nodo;
                while (getline(ss, nodo, ',')) {
                    agregarNodo(nodo);
                }
            } else {
                stringstream ss(linea);
                string ni, nf, arista, pesoStr;
                getline(ss, ni, ',');
                getline(ss, nf, ',');
                getline(ss, arista, ',');
                getline(ss, pesoStr, ',');
                agregarArista(ni, nf, stoi(pesoStr));
            }
        }
        in.close();
    }

    void mostrar() {
        cout << "Nodos: ";
        for (int i = 0; i < totalNodos; i++) cout << nodos[i] << " ";
        cout << "\nRutas:\n";
        for (int i = 0; i < totalNodos; i++) {
            for (int j = i + 1; j < totalNodos; j++) {
                if (matriz[i][j] != INF) {
                    cout << "  " << nodos[i] << " <-> " << nodos[j] << " (" << matriz[i][j] << ")\n";
                }
            }
        }
    }

    void dijkstra(string inicioStr, string finStr) {
        int inicio = obtenerIndice(inicioStr);
        int fin = obtenerIndice(finStr);
        if (inicio == -1 || fin == -1) {
            cout << "Nodo no valido\n";
            return;
        }

        int dist[MAX_NODOS];
        int previo[MAX_NODOS];
        bool visitado[MAX_NODOS];

        for (int i = 0; i < totalNodos; i++) {
            dist[i] = INF;
            previo[i] = -1;
            visitado[i] = false;
        }

        dist[inicio] = 0;

        for (int count = 0; count < totalNodos - 1; count++) {
            int minDist = INF, u = -1;
            for (int i = 0; i < totalNodos; i++) {
                if (!visitado[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }
            if (u == -1) break;
            visitado[u] = true;

            for (int v = 0; v < totalNodos; v++) {
                if (!visitado[v] && matriz[u][v] != INF && dist[u] + matriz[u][v] < dist[v]) {
                    dist[v] = dist[u] + matriz[u][v];
                    previo[v] = u;
                }
            }
        }

        if (dist[fin] == INF) {
            cout << "No hay ruta\n";
            return;
        }

        string camino[MAX_NODOS];
        int pasos = 0, actual = fin;
        while (actual != -1) {
            camino[pasos++] = nodos[actual];
            actual = previo[actual];
        }

        cout << "Ruta mas corta: ";
        for (int i = pasos - 1; i >= 0; i--) {
            cout << camino[i] << (i > 0 ? " -> " : "");
        }
        cout << "\nCosto total: " << dist[fin] << "\n";
    }
};

void crearArchivoGrafo() {
    ofstream out("grafo.csv");
    out << "NODOS\n";
    out << "A,B,C,E,F\n";
    out << "RUTAS\n";
    out << "A,F,a,5\n";
    out << "A,B,b,4\n";
    out << "B,F,c,2\n";
    out << "B,C,d,3\n";
    out << "C,F,e,6\n";
    out << "C,E,f,4\n";
    out << "F,E,g,8\n";
    out.close();
}

int main() {
    crearArchivoGrafo();
    Grafo g;
    g.cargarDesdeArchivo("grafo.csv");

    int op = -1;
    while (op != 0) {
        cout << "\n1.Ver 2.Nuevo nodo 3.Agregar/Editar ruta 4.Borrar ruta 5.Dijkstra 0.Salir: ";
        if (!(cin >> op)) {
            cin.clear();
            cin.ignore(1000, '\n');
            op = -1;
            continue;
        }

        if (op == 1) {
            g.mostrar();
        } else if (op == 2) {
            string nom;
            cout << "Nodo: ";
            cin >> nom;
            g.agregarNodo(nom);
            g.guardarEnArchivo("grafo.csv");
        } else if (op == 3) {
            string u, v;
            int p;
            cout << "Origen: ";
            cin >> u;
            cout << "Destino: ";
            cin >> v;
            cout << "Peso: ";
            cin >> p;
            g.agregarArista(u, v, p);
            g.guardarEnArchivo("grafo.csv");
        } else if (op == 4) {
            string u, v;
            cout << "Origen: ";
            cin >> u;
            cout << "Destino: ";
            cin >> v;
            g.eliminarArista(u, v);
            g.guardarEnArchivo("grafo.csv");
        } else if (op == 5) {
            string u, v;
            cout << "Inicio: ";
            cin >> u;
            cout << "Fin: ";
            cin >> v;
            g.dijkstra(u, v);
        }
    }
    return 0;
}