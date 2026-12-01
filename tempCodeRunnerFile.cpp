
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>

using namespace std;

class Alumno {
public:
    int id;
    string nombre;
    int edad;
    float promedio;

    Alumno() {
        id = 0;
        edad = 0;
        promedio = 0;
    }

    Alumno(int i, string n, int e, float p) {
        id = i;
        nombre = n;
        edad = e;
        promedio = p;
    }

    void mostrar() {
        cout << id << " " << nombre << " "
             << edad << " " << promedio << endl;
    }
};

class ArchivoTXT {
private:
    list<Alumno> alumnos;

public:
    void cargarDatos() {
        Alumno alumno1(1, "Carlos", 20, 9.5);

        Alumno arreglo[2] = {
            Alumno(2, "Ana", 19, 8.7),
            Alumno(3, "Luis", 21, 9.0)
        };

        alumnos.clear();
        alumnos.push_back(alumno1);

        for (int i = 0; i < 2; i++) {
            alumnos.push_back(arreglo[i]);
        }
    }

    void escribir() {
        ofstream archivo("alumnos.txt");

        for (Alumno a : alumnos) {
            archivo << a.id << "|"
                    << a.nombre << "|"
                    << a.edad << "|"
                    << a.promedio << "\n";
        }

        archivo.close();
        cout << "Archivo TXT guardado.\n";
    }

    void leer() {
        ifstream archivo("alumnos.txt");
        string linea;

        if (!archivo) {
            cout << "No se pudo abrir el archivo.\n";
            return;
        }

        alumnos.clear();

        while (getline(archivo, linea)) {
            stringstream ss(linea);
            string id, nombre, edad, promedio;

            getline(ss, id, '|');
            getline(ss, nombre, '|');
            getline(ss, edad, '|');
            getline(ss, promedio, '|');

            if (!id.empty() && !edad.empty() && !promedio.empty()) {
                Alumno a(stoi(id), nombre, stoi(edad), stof(promedio));
                alumnos.push_back(a);
            }
        }

        archivo.close();
        mostrar();
    }

    void mostrar() {
        for (Alumno a : alumnos) {
            a.mostrar();
        }
    }
};

int main() {
    int opcion;
    ArchivoTXT archivo;

    archivo.cargarDatos();

    do {
        cout << "\n1. Escribir TXT\n";
        cout << "2. Leer TXT\n";
        cout << "3. Mostrar lista\n";
        cout << "0. Salir\n";
        cin >> opcion;

        switch (opcion) {
            case 1:
                archivo.escribir();
                break;
            case 2:
                archivo.leer();
                break;
            case 3:
                archivo.mostrar();
                break;
        }

    } while (opcion != 0);

    return 0;
}