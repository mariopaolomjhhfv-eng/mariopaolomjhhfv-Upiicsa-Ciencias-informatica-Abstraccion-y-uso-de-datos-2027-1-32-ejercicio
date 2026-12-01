#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <cstdio>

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
    string nombreArchivo;

public:
    ArchivoTXT(string archivo = "alumnos.txt") {
        nombreArchivo = archivo;
    }

    void crearArchivo(string nuevoNombre) {
        nombreArchivo = nuevoNombre;
        ofstream archivo(nombreArchivo);
        archivo.close();
        cout << "Archivo TXT creado: " << nombreArchivo << "\n";
    }

    void eliminarArchivo() {
        if (remove(nombreArchivo.c_str()) == 0) {
            cout << "Archivo eliminado: " << nombreArchivo << "\n";
        } else {
            cout << "No se pudo eliminar el archivo.\n";
        }
    }

    void crearAlumno(int id, string nombre, int edad, float promedio) {
        Alumno nuevo(id, nombre, edad, promedio);
        alumnos.push_back(nuevo);
        cout << "Alumno agregado.\n";
    }

    void buscarAlumno(int id) {
        for (Alumno a : alumnos) {
            if (a.id == id) {
                a.mostrar();
                return;
            }
        }
        cout << "Alumno no encontrado.\n";
    }

    void actualizarAlumno(int id, string nombre, int edad, float promedio) {
        for (Alumno& a : alumnos) {
            if (a.id == id) {
                a.nombre = nombre;
                a.edad = edad;
                a.promedio = promedio;
                cout << "Alumno actualizado.\n";
                return;
            }
        }
        cout << "Alumno no encontrado.\n";
    }

    void eliminarAlumno(int id) {
        for (auto it = alumnos.begin(); it != alumnos.end(); ++it) {
            if (it->id == id) {
                alumnos.erase(it);
                cout << "Alumno eliminado de la lista.\n";
                return;
            }
        }
        cout << "Alumno no encontrado.\n";
    }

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
        ofstream archivo(nombreArchivo);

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
        ifstream archivo(nombreArchivo);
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
        cout << "\n1. Escribir / Guardar TXT\n";
        cout << "2. Leer TXT\n";
        cout << "3. Mostrar lista\n";
        cout << "4. Agregar alumno \n";
        cout << "5. Buscar alumno por ID \n";
        cout << "6. Modificar alumno \n";
        cout << "7. Eliminar alumno \n";
        cout << "8. Crear nuevo archivo TXT\n";
        cout << "9. Eliminar archivo TXT\n";
        cout << "0. Salir\n";
        cin >> opcion;

        int id, edad;
        float promedio;
        string nombre, nombreArch;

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
            case 4:
                cout << "ID: "; cin >> id;
                cin.ignore();
                cout << "Nombre: "; getline(cin, nombre);
                cout << "Edad: "; cin >> edad;
                cout << "Promedio: "; cin >> promedio;
                archivo.crearAlumno(id, nombre, edad, promedio);
                archivo.escribir();
                break;
            case 5:
                cout << "ID a buscar: "; cin >> id;
                archivo.buscarAlumno(id);
                break;
            case 6:
                cout << "ID a modificar: "; cin >> id;
                cin.ignore();
                cout << "Nuevo nombre: "; getline(cin, nombre);
                cout << "Nueva edad: "; cin >> edad;
                cout << "Nuevo promedio: "; cin >> promedio;
                archivo.actualizarAlumno(id, nombre, edad, promedio);
                archivo.escribir();
                break;
            case 7:
                cout << "ID a eliminar: "; cin >> id;
                archivo.eliminarAlumno(id);
                archivo.escribir();
                break;
            case 8:
                cout << "Nombre del nuevo archivo (ej. datos.txt): ";
                cin >> nombreArch;
                archivo.crearArchivo(nombreArch);
                break;
            case 9:
                archivo.eliminarArchivo();
                break;
        }

    } while (opcion != 0);

    return 0;
}