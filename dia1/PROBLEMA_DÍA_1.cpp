#include <iostream>
#include <climits>
using namespace std;

struct Nodo { // Nodo de lista enlazada para resolver colisiones por encadenamiento
    long long id;
    int freq;
    Nodo* siguiente;

    Nodo(long long _id, int _freq) {
        id = _id;
        freq = _freq;
        siguiente = nullptr;
    }
};

class TablaHash {
public:
    static const int CAPACIDAD = 10007; // Tamaño primo para distribuir mejor las claves y reducir colisiones
    Nodo* cubetas[CAPACIDAD];

    TablaHash() {
        for (int i = 0; i < CAPACIDAD; i++) {
            cubetas[i] = nullptr; // Inicializa todas las cubetas vacías
        }
    }

    ~TablaHash() { // Libera la memoria dinámica de todas las listas al destruir la tabla
        for (int i = 0; i < CAPACIDAD; i++) {
            Nodo* actual = cubetas[i];
            while (actual != nullptr) {
                Nodo* borrar = actual;
                actual = actual->siguiente;
                delete borrar;
            }
        }
    }

    int funcionHash(long long clave) { 
        int indice = clave % CAPACIDAD;
        if (indice < 0) {
            indice += CAPACIDAD; // Corrige el índice si el ID es negativo
        }
        }
        return indice;
    }

    int& operator[](long long clave) { // Devuelve referencia a freq para poder hacer tabla_frecuencias[id]++ directamente
        int indice = funcionHash(clave);
        Nodo* actual = cubetas[indice];

        while (actual != nullptr) { // Si el ID ya está en la cubeta, devuelve su contador existente
            if (actual->id == clave) {
                return actual->freq;
            }
            actual = actual->siguiente;
        }

        Nodo* nuevo = new Nodo(clave, 0); // Si es nuevo, se inserta al principio de la cubeta en O(1)
        nuevo->siguiente = cubetas[indice];
        cubetas[indice] = nuevo;

        return nuevo->freq;
    }
};

int main() {
    TablaHash tabla_frecuencias;

    long long id_actual;

    while (cin >> id_actual) { // Lee e incrementa frecuencias hasta recibir fin de entrada (EOF)
        tabla_frecuencias[id_actual]++;
    }

    long long id1 = 0, id2 = 0, id3 = 0;
    int freq1 = -1, freq2 = -1, freq3 = -1;

    long long min_id1 = 0, min_id2 = 0, min_id3 = 0;
    int min_freq1 = INT_MAX, min_freq2 = INT_MAX, min_freq3 = INT_MAX;

    for (int i = 0; i < tabla_frecuencias.CAPACIDAD; i++) {
        Nodo* actual = tabla_frecuencias.cubetas[i];

        while (actual != nullptr) {
            long long id = actual->id;
            int freq = actual->freq;

            
            if (freq > freq1) { // Actualiza el top 3 de mayor frecuencia desplazando los puestos inferiores
                id3 = id2;   freq3 = freq2;
                id2 = id1;   freq2 = freq1;
                id1 = id;    freq1 = freq;
            } 
            else if (freq > freq2) {
                id3 = id2;   freq3 = freq2;
                id2 = id;    freq2 = freq;
            } 
            else if (freq > freq3) {
                id3 = id;    freq3 = freq;
            }

            
            if (freq < min_freq1) { // Actualiza el top 3 de menor frecuencia desplazando los puestos inferiores
                min_id3 = min_id2;   min_freq3 = min_freq2;
                min_id2 = min_id1;   min_freq2 = min_freq1;
                min_id1 = id;        min_freq1 = freq;
            } 
            else if (freq < min_freq2) {
                min_id3 = min_id2;   min_freq3 = min_freq2;
                min_id2 = id;        min_freq2 = freq;
            } 
            else if (freq < min_freq3) {
                min_id3 = id;        min_freq3 = freq;
            }

            actual = actual->siguiente;
        }
    }

    if (freq3 == -1) { // Verifica que existan al menos 3 IDs distintos
        cout << "Error: Se necesitan al menos 3 IDs distintos en la entrada.\n";
        return 1;
    }

    long long resultado = id1 * id2 * id3;
    long long resultado_min = min_id1 * min_id2 * min_id3;

    cout << "--- PARTE 1 (MAYOR FRECUENCIA) ---\n";
    cout << "Los ID's con la mayor frecuencia son: " << id1 << " con una frecuencia de " << freq1 << " , " << id2 << " con una frecuencia de " << freq2 << " y " << id3 << " con una frecuencia de " << freq3 << "\n"; 
    cout << "Resultado de la multiplicacion de los 3 ID'S son: " << resultado << "\n\n";

    cout << "--- PARTE 2 (MENOR FRECUENCIA) ---\n";
    cout << "Los ID's con la menor frecuencia son: " << min_id1 << " con una frecuencia de " << min_freq1 << " , " << min_id2 << " con una frecuencia de " << min_freq2 << " y " << min_id3 << " con una frecuencia de " << min_freq3 << "\n"; 
    cout << "Resultado de la multiplicacion de los 3 ID'S con menor frecuencia son: " << resultado_min << endl;

    return 0;
}
