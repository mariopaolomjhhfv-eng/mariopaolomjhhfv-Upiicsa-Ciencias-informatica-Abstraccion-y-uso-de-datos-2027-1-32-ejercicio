#include <iostream>
#include <fstream>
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

class ArchivoXML {
private:
    list<Alumno> alumnos;
    string nombreArchivo;

public:
    ArchivoXML(string archivo = "alumnos.xml") {
        nombreArchivo = archivo;
    }

    void crearArchivo(string nuevoNombre) {
        nombreArchivo = nuevoNombre;
        ofstream archivo(nombreArchivo);
        archivo << "<?xml version=\"1.0\"?>\n<alumnos>\n</alumnos>";
        archivo.close();
        cout << "Archivo XML creado: " << nombreArchivo << "\n";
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

        archivo << "<?xml version=\"1.0\"?>\n";
        archivo << "<alumnos>\n";

        for (Alumno a : alumnos) {
            archivo << "<alumno>\n";
            archivo << "<id>" << a.id << "</id>\n";
            archivo << "<nombre>" << a.nombre << "</nombre>\n";
            archivo << "<edad>" << a.edad << "</edad>\n";
            archivo << "<promedio>" << a.promedio << "</promedio>\n";
            archivo << "</alumno>\n";
        }

        archivo << "</alumnos>";

        archivo.close();
        cout << "Archivo XML guardado.\n";
    }

    string extraer(string texto, string etiqueta) {
        string inicio = "<" + etiqueta + ">";
        string fin = "</" + etiqueta + ">";

        size_t a = texto.find(inicio);
        size_t b = texto.find(fin);

        if (a == string::npos || b == string::npos) {
            return "";
        }

        a += inicio.length();

        return texto.substr(a, b - a);
    }

    void leer() {
        ifstream archivo(nombreArchivo);
        string contenido, linea;

        if (!archivo) {
            cout << "No se pudo abrir el archivo.\n";
            return;
        }

        while (getline(archivo, linea)) {
            contenido += linea;
        }

        alumnos.clear();
        size_t posicion = 0;

        while ((posicion = contenido.find("<alumno>", posicion))
               != string::npos) {

            size_t fin = contenido.find("</alumno>", posicion);

            if (fin == string::npos) {
                break;
            }

            string bloque = contenido.substr(posicion, fin - posicion);

            string id = extraer(bloque, "id");
            string nombre = extraer(bloque, "nombre");
            string edad = extraer(bloque, "edad");
            string promedio = extraer(bloque, "promedio");

            if (!id.empty() && !nombre.empty() &&
                !edad.empty() && !promedio.empty()) {

                Alumno a(stoi(id), nombre, stoi(edad), stof(promedio));
                alumnos.push_back(a);
            }

            posicion = fin + 9;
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
    ArchivoXML archivo;

    archivo.cargarDatos();

    do {
        cout << "\n1. Escribir / Guardar XML\n";
        cout << "2. Leer XML\n";
        cout << "3. Mostrar lista\n";
        cout << "4. Agregar alumno (Create)\n";
        cout << "5. Buscar alumno por ID (Read)\n";
        cout << "6. Modificar alumno (Update)\n";
        cout << "7. Eliminar alumno (Delete)\n";
        cout << "8. Crear nuevo archivo XML\n";
        cout << "9. Eliminar archivo XML\n";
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
                cout << "Nombre del nuevo archivo (ej. datos.xml): ";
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