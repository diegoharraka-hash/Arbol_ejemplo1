#include <iostream>
#include <vector>
#include <string>

struct Nodo {
    int dato;
    int id;
    Nodo* derecho;
    Nodo* izquierdo;

    Nodo(int dato, int id) : dato(dato), id(id) {
        derecho = nullptr;
        izquierdo = nullptr;
    }
};

class Arbol {
private:
    Nodo* raiz;

    void Recursiva(Nodo*& nodo, int dato, int id) {
        if (nodo == nullptr) {
            nodo = new Nodo(dato, id);
            return;
        }

        // CORREGIDO: Ahora comparamos id contra nodo->id
        if (id < nodo->id) {
            Recursiva(nodo->izquierdo, dato, id);
        }
        else if (id > nodo->id) {
            Recursiva(nodo->derecho, dato, id);
        }
    }

    void destruirNodo(Nodo* nodo) {
        if (nodo != nullptr) {
            destruirNodo(nodo->izquierdo);
            destruirNodo(nodo->derecho);
            delete nodo;
        }
    }

    void inorden(Nodo* nodo) {
        if (nodo == nullptr) {
            return;
        }

        // CORREGIDO: Restauradas las llamadas recursivas para el recorrido
        inorden(nodo->izquierdo);

        // Imprimimos de forma clara el ID y su Dato asociado
        std::cout << "ID: " << nodo->id << " -> Dato: " << nodo->dato << "\n";

        inorden(nodo->derecho);
    }

public:
    Arbol() : raiz(nullptr) {}

    void insertar(int dato, int id) {
        Recursiva(raiz, dato, id);
    }

    // Cambiado a destructor automático para evitar fugas de memoria sin llamarlo a mano
    ~Arbol() {
        destruirNodo(raiz);
        raiz = nullptr;
    }

    void print() {
        inorden(raiz);
    }
}; // <-- CORREGIDO: Aquí termina la clase Arbol

// CORREGIDO: El main ahora está fuera de la clase
int main() {
    Arbol miarbol;

    // Insertamos pares de (Dato, ID)
    // El árbol los ordenará de menor a mayor según el ID de forma automática
    miarbol.insertar(10, 20);   // Raíz (ID: 20)
    miarbol.insertar(40, 30);   // Va a la derecha (ID: 30 > 20)
    miarbol.insertar(100, 10);  // Va a la izquierda (ID: 10 < 20)

    std::cout << "--- Contenido del Arbol (Ordenado por ID) ---\n";
    miarbol.print();

    return 0;
}