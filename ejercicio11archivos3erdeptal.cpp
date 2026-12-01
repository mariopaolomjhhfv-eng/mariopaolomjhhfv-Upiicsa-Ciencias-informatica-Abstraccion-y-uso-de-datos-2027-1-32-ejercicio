#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Auto {
public:
    string modelo;
    int anio;
    float precio;

    Auto() : modelo(""), anio(0), precio(0.0f) {}
    Auto(string m, int a, float p) : modelo(m), anio(a), precio(p) {}
};

struct Nodo {
    int dato;
    Nodo* siguiente;
};

class Pila {
private:
    Nodo* tope;
public:
    Pila() : tope(nullptr) {}

    void push(int valor) {
        Nodo* nuevo = new Nodo();
        nuevo->dato = valor;
        nuevo->siguiente = tope;
        tope = nuevo;
    }

    int pop() {
        if (tope == nullptr) return -1;
        Nodo* temp = tope;
        int val = temp->dato;
        tope = tope->siguiente;
        delete temp;
        return val;
    }

    bool modificar(int viejo, int nuevoVal) {
        Nodo* actual = tope;
        while (actual != nullptr) {
            if (actual->dato == viejo) {
                actual->dato = nuevoVal;
                return true;
            }
            actual = actual->siguiente;
        }
        return false;
    }

    Nodo* getTope() {
        return tope;
    }

    void mostrar() {
        Nodo* actual = tope;
        while (actual != nullptr) {
            cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        cout << "\n";
    }
};

void variableCSV() {
    ofstream out("1_variable.csv");
    out << "18,9.45,Abstraccion y Uso de Datos\n";
    out.close();

    ifstream in("1_variable.csv");
    string linea, edadStr, promStr, matStr;
    if (getline(in, linea)) {
        stringstream ss(linea);
        getline(ss, edadStr, ',');
        getline(ss, promStr, ',');
        getline(ss, matStr, ',');
        cout << stoi(edadStr) << " " << stof(promStr) << " " << matStr << "\n";
    }
    in.close();
}

void arregloCSV() {
    ofstream out("2_arreglo.csv");
    out << "10,20,30,40,50\n";
    out.close();

    ifstream in("2_arreglo.csv");
    string linea, valor;
    int leidos[5], idx = 0;
    if (getline(in, linea)) {
        stringstream ss(linea);
        while (getline(ss, valor, ',') && idx < 5) {
            leidos[idx++] = stoi(valor);
        }
    }
    in.close();

    for (int i = 0; i < idx; i++) cout << leidos[i] << " ";
    cout << "\n";
}

void objetoVariableCSV() {
    ofstream out("3_objeto_variable.csv");
    out << "Mazda 3,2024,385000.50\n";
    out.close();

    ifstream in("3_objeto_variable.csv");
    string linea, anioStr, precioStr;
    Auto miAuto;
    if (getline(in, linea)) {
        stringstream ss(linea);
        getline(ss, miAuto.modelo, ',');
        getline(ss, anioStr, ',');
        getline(ss, precioStr, ',');
        miAuto.anio = stoi(anioStr);
        miAuto.precio = stof(precioStr);
    }
    in.close();

    cout << miAuto.modelo << " " << miAuto.anio << " " << miAuto.precio << "\n";
}

void guardarAgencia(Auto agencia[], int total) {
    ofstream out("4_arreglo_objetos.csv");
    for (int i = 0; i < total; i++) {
        out << agencia[i].modelo << "," << agencia[i].anio << "," << agencia[i].precio << "\n";
    }
    out.close();
}

void arregloObjetosCSV() {
    Auto agencia[10] = {
        Auto("Nissan Versa", 2023, 290000.0f),
        Auto("Honda Civic", 2025, 450000.0f),
        Auto("Toyota Yaris", 2022, 265000.0f)
    };
    int total = 3;
    guardarAgencia(agencia, total);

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
            cout << "Modelo: ";
            getline(cin >> ws, agencia[total].modelo);
            cout << "Anio: ";
            cin >> agencia[total].anio;
            cout << "Precio: ";
            cin >> agencia[total].precio;
            total++;
            guardarAgencia(agencia, total);
        } else if (op == 2) {
            ifstream in("4_arreglo_objetos.csv");
            string linea;
            int idx = 0;
            while (getline(in, linea)) {
                cout << idx++ << ": " << linea << "\n";
            }
            in.close();
        } else if (op == 3) {
            int idx;
            cout << "Indice: ";
            cin >> idx;
            if (idx >= 0 && idx < total) {
                cout << "Nuevo modelo: ";
                getline(cin >> ws, agencia[idx].modelo);
                cout << "Nuevo anio: ";
                cin >> agencia[idx].anio;
                cout << "Nuevo precio: ";
                cin >> agencia[idx].precio;
                guardarAgencia(agencia, total);
            }
        } else if (op == 4) {
            int idx;
            cout << "Indice: ";
            cin >> idx;
            if (idx >= 0 && idx < total) {
                for (int i = idx; i < total - 1; i++) agencia[i] = agencia[i + 1];
                total--;
                guardarAgencia(agencia, total);
            }
        }
    }
}

void guardarPila(Pila& p) {
    ofstream out("5_adt_pila.csv");
    Nodo* actual = p.getTope();
    while (actual != nullptr) {
        out << actual->dato << (actual->siguiente != nullptr ? "," : "");
        actual = actual->siguiente;
    }
    out << "\n";
    out.close();
}

void adtPilaCSV() {
    Pila p;
    p.push(100);
    p.push(200);
    p.push(300);
    guardarPila(p);

    int op = -1;
    while (op != 0) {
        cout << "\n1.Push 2.Ver 3.Editar 4.Pop 0.Salir: ";
        if (!(cin >> op)) {
            cin.clear();
            cin.ignore(1000, '\n');
            op = -1;
            continue;
        }

        if (op == 1) {
            int val;
            cout << "Dato: ";
            cin >> val;
            p.push(val);
            guardarPila(p);
        } else if (op == 2) {
            ifstream in("5_adt_pila.csv");
            string linea, valor;
            int temp[50], count = 0;
            if (getline(in, linea)) {
                stringstream ss(linea);
                while (getline(ss, valor, ',') && count < 50) {
                    temp[count++] = stoi(valor);
                }
            }
            in.close();

            Pila aux;
            for (int i = count - 1; i >= 0; i--) aux.push(temp[i]);
            aux.mostrar();
        } else if (op == 3) {
            int viejo, nuevoVal;
            cout << "Buscar: ";
            cin >> viejo;
            cout << "Nuevo: ";
            cin >> nuevoVal;
            if (p.modificar(viejo, nuevoVal)) guardarPila(p);
        } else if (op == 4) {
            p.pop();
            guardarPila(p);
        }
    }
}

int main() {
    variableCSV();
    arregloCSV();
    objetoVariableCSV();
    arregloObjetosCSV();
    adtPilaCSV();
    return 0;
}