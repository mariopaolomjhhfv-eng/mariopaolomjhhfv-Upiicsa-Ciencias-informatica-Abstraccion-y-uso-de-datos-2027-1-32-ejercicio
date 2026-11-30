#include <iostream>

using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
};

class ColaDinamica {
private:
    Nodo* frente;
    Nodo* final;

public:
    ColaDinamica() {
        frente = nullptr;
        final = nullptr;
    }

    void encolar(const int& val) {
        Nodo* nuevo = new Nodo();
        nuevo->dato = val;
        nuevo->siguiente = nullptr;

        if (frente == nullptr) {
            frente = nuevo;
            final = nuevo;
        } else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        cout << "Elemento " << val << " encolado con exito.\n";
    }

    bool desencolar(int& datoAtendido) {
        if (frente == nullptr) {
            cout << "Cola vacia (Underflow).\n";
            return false;
        }

        Nodo* aux = frente;
        datoAtendido = aux->dato;  
        frente = frente->siguiente;

        if (frente == nullptr) {
            final = nullptr;
        }

        delete aux;  
        return true;
    }

    void mostrar() const {
        if (frente == nullptr) {
            cout << "Cola vacia.\n";
            return;
        }

        Nodo* actual = frente;
        cout << "Cola [frente -> final]: ";
        while (actual != nullptr) {
            cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        cout << endl;
    }

    ~ColaDinamica() {
        while (frente != nullptr) {
            Nodo* aux = frente;
            frente = frente->siguiente;
            delete aux;
        }
    }
};

int main() {
    ColaDinamica cola;
    int opcion, valor, atendido;

    for (;;) {
        cout << "\n--- COLA DINAMICA (PUNTEROS Y REFERENCIAS) ---\n";
        cout << "1. Encolar (Insertar)\n";
        cout << "2. Desencolar (Atender)\n";
        cout << "3. Mostrar cola\n";
        cout << "4. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 4) break;

        switch (opcion) {
            case 1:
                cout << "Ingresa valor a encolar: ";
                cin >> valor;
                cola.encolar(valor);
                break;
            case 2:
                if (cola.desencolar(atendido)) {
                    cout << "Elemento atendido: " << atendido << endl;
                }
                break;
            case 3:
                cola.mostrar();
                break;
            default:
                cout << "Opcion invalida.\n";
                break;
        }
    }

    return 0;
}