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
    int edad = 18;
    float promedio = 9.45f;
    string materia = "Abstraccion y Uso de Datos";
    out << edad << "," << promedio << "," << materia << "\n";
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
    int numeros[5] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        out << numeros[i] << (i < 4 ? "," : "");
    }
    out << "\n";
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

    for (int i = 0; i < idx; i++) {
        cout << leidos[i] << " ";
    }
    cout << "\n";
}

void objetoVariableCSV() {
    ofstream out("3_objeto_variable.csv");
    Auto miAuto("Mazda 3", 2024, 385000.50f);
    out << miAuto.modelo << "," << miAuto.anio << "," << miAuto.precio << "\n";
    out.close();

    ifstream in("3_objeto_variable.csv");
    string linea, anioStr, precioStr;
    Auto autoLeido;
    if (getline(in, linea)) {
        stringstream ss(linea);
        getline(ss, autoLeido.modelo, ',');
        getline(ss, anioStr, ',');
        getline(ss, precioStr, ',');
        autoLeido.anio = stoi(anioStr);
        autoLeido.precio = stof(precioStr);
    }
    in.close();

    cout << autoLeido.modelo << " " << autoLeido.anio << " " << autoLeido.precio << "\n";
}

void arregloObjetosCSV() {
    ofstream out("4_arreglo_objetos.csv");
    Auto agencia[3] = {
        Auto("Nissan Versa", 2023, 290000.0f),
        Auto("Honda Civic", 2025, 450000.0f),
        Auto("Toyota Yaris", 2022, 265000.0f)
    };
    for (int i = 0; i < 3; i++) {
        out << agencia[i].modelo << "," << agencia[i].anio << "," << agencia[i].precio << "\n";
    }
    out.close();

    ifstream in("4_arreglo_objetos.csv");
    string linea, anioStr, precioStr;
    Auto agenciaLeida[3];
    int i = 0;
    while (getline(in, linea) && i < 3) {
        stringstream ss(linea);
        getline(ss, agenciaLeida[i].modelo, ',');
        getline(ss, anioStr, ',');
        getline(ss, precioStr, ',');
        agenciaLeida[i].anio = stoi(anioStr);
        agenciaLeida[i].precio = stof(precioStr);
        i++;
    }
    in.close();

    for (int j = 0; j < i; j++) {
        cout << agenciaLeida[j].modelo << " " << agenciaLeida[j].anio << " " << agenciaLeida[j].precio << "\n";
    }
}

void adtPilaCSV() {
    Pila pilaOriginal;
    pilaOriginal.push(100);
    pilaOriginal.push(200);
    pilaOriginal.push(300);

    ofstream out("5_adt_pila.csv");
    Nodo* actual = pilaOriginal.getTope();
    while (actual != nullptr) {
        out << actual->dato << (actual->siguiente != nullptr ? "," : "");
        actual = actual->siguiente;
    }
    out << "\n";
    out.close();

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

    Pila pilaLeida;
    for (int i = count - 1; i >= 0; i--) {
        pilaLeida.push(temp[i]);
    }
    pilaLeida.mostrar();
}

int main() {
    variableCSV();
    arregloCSV();
    objetoVariableCSV();
    arregloObjetosCSV();
    adtPilaCSV();
    return 0;
}