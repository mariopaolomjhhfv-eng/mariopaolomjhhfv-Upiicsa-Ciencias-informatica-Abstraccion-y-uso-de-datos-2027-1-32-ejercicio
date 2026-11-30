#include <iostream>

using namespace std;

#define MAX 5

class PilaEstatica {
private:
    int datos[MAX];
    int tope;

public:
    PilaEstatica() {
        tope = -1;
    }

    void push(int val) {
        if (tope >= MAX - 1) {
            cout << "Pila llena (Overflow).\n";
            return;
        }
        datos[++tope] = val;
        cout << "Elemento apilado correctamente.\n";
    }

    void pop() {
        if (tope < 0) {
            cout << "Pila vacia (Underflow).\n";
            return;
        }
        cout << "Elemento desapilado: " << datos[tope--] << endl;
    }

    void mostrar() {
        if (tope < 0) {
            cout << "Pila vacia.\n";
            return;
        }
        cout << "Pila [tope -> base]: ";
        for (int i = tope; i >= 0; i--) {
            cout << datos[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    PilaEstatica pila;
    int opcion, val;

    for (;;) {
        cout << "\n--- PILA ESTATICA (ARREGLO) ---\n";
        cout << "1. Push (Apilar)\n";
        cout << "2. Pop (Desapilar)\n";
        cout << "3. Mostrar pila\n";
        cout << "4. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 4) break;

        switch (opcion) {
            case 1:
                cout << "Ingresa valor: ";
                cin >> val;
                pila.push(val);
                break;
            case 2:
                pila.pop();
                break;
            case 3:
                pila.mostrar();
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }
    }
    return 0;
}