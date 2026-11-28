/*
 * Actividad: Tabla hash con direccionamiento abierto (prueba lineal)
 * Autor: Jaime Hugo Islas Trujillo , Francisco Xavier Olivos Barranco
 * Matricula: A01821293 ,A01820288 
 *
 * Tabla de tamano 97 que almacena autos (placa, marca, modelo, anio).
 * Llave: placa. Funcion hash: suma de codigos ASCII de la placa % 97.
 * Las colisiones se resuelven con prueba lineal (siguiente casilla, circular).
 * La eliminacion usa marcas de "borrado" para no romper las cadenas de busqueda.
 *
 
 */

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

const int TABLE_SIZE = 97;

// Datos de un auto
struct Car {
    string placa;
    string marca;
    string modelo;
    int anio;
};

// Estado de cada casilla de la tabla
enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Slot {
    Car car;
    SlotState state;
    Slot() : state(EMPTY) {}
};

class HashTable {
private:
    Slot table[TABLE_SIZE];
    int count;  // casillas ocupadas

    /*
     * hash
     * Descripcion: calcula la posicion inicial de una placa.
     * Entrada: la placa. Salida: indice en [0, 96].
     * Complejidad: O(k), k = longitud de la placa (7), es decir O(1).
     */
    int hash(const string &placa) const {
        int sum = 0;
        for (size_t i = 0; i < placa.size(); i++) {
            sum += (unsigned char)placa[i];
        }
        return sum % TABLE_SIZE;
    }

    /*
     * findIndex
     * Descripcion: localiza la casilla que contiene la placa dada.
     * Entrada: la placa. Salida: indice de la casilla o -1 si no existe.
     * Complejidad: mejor/promedio O(1), peor caso O(n) (n = 97).
     */
    int findIndex(const string &placa) const {
        int start = hash(placa);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int pos = (start + i) % TABLE_SIZE;
            if (table[pos].state == EMPTY) {
                return -1;  // fin de la cadena: no existe
            }
            if (table[pos].state == OCCUPIED && table[pos].car.placa == placa) {
                return pos;
            }
        }
        return -1;
    }

public:
    HashTable() : count(0) {}

    /*
     * ins
     * Descripcion: inserta un auto en la tabla.
     * Entrada: el objeto a insertar. Salida: nada (imprime mensaje si falla).
     * Precondicion: tabla hash valida.
     * Postcondicion: tabla hash debidamente actualizada.
     * Complejidad: mejor/promedio O(1), peor caso O(n).
     */
    void ins(const Car &car) {
        if (count == TABLE_SIZE) {
            cout << "tabla llena, imposible insertar" << endl;
            return;
        }
        if (findIndex(car.placa) != -1) {
            cout << "imposible insertar, placa duplicada" << endl;
            return;
        }
        int start = hash(car.placa);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int pos = (start + i) % TABLE_SIZE;
            if (table[pos].state != OCCUPIED) {  // libre o borrada
                table[pos].car = car;
                table[pos].state = OCCUPIED;
                count++;
                return;
            }
        }
    }

    /*
     * del
     * Descripcion: elimina el auto con la placa dada.
     * Entrada: la placa. Salida: nada (imprime mensaje si no existe).
     * Precondicion: tabla hash valida.
     * Postcondicion: tabla hash debidamente actualizada.
     * Complejidad: mejor/promedio O(1), peor caso O(n).
     */
    void del(const string &placa) {
        int pos = findIndex(placa);
        if (pos == -1) {
            cout << "dato no encontrado" << endl;
            return;
        }
        table[pos].state = DELETED;
        count--;
    }

    /*
     * search
     * Descripcion: busca un auto por su placa.
     * Entrada: la llave (placa). Salida: apuntador al auto o NULL.
     * Precondicion: tabla hash valida.
     * Postcondicion: tabla hash valida (sin cambios).
     * Complejidad: mejor/promedio O(1), peor caso O(n).
     */
    const Car *search(const string &placa) const {
        int pos = findIndex(placa);
        if (pos == -1) {
            return NULL;
        }
        return &table[pos].car;
    }

    /*
     * print
     * Descripcion: imprime el indice y el dato de cada casilla, uno por linea.
     * Entrada: nada. Salida: nada (imprime directamente).
     * Precondicion: tabla hash valida.
     * Postcondicion: tabla hash valida (sin cambios).
     * Complejidad: O(n), n = 97 (tamano de la tabla).
     */
    void print() const {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << i;
            if (table[i].state == OCCUPIED) {
                cout << " " << table[i].car.placa << " " << table[i].car.marca
                     << " " << table[i].car.modelo << " " << table[i].car.anio;
            }
            cout << endl;
        }
    }
};

// Lee una linea completa; regresa false si se acabo la entrada.
bool readLine(string &line) {
    return (bool)getline(cin, line);
}

int main() {
    HashTable hashTable;
    string line;

    while (readLine(line)) {
        int option = atoi(line.c_str());

        if (option == 0) {
            break;
        } else if (option == 1) {
            Car car;
            string anio;
            readLine(car.placa);
            readLine(car.marca);
            readLine(car.modelo);
            readLine(anio);
            car.anio = atoi(anio.c_str());
            hashTable.ins(car);
        } else if (option == 2) {
            string placa;
            readLine(placa);
            hashTable.del(placa);
        } else if (option == 3) {
            hashTable.print();
        } else if (option == 4) {
            string placa;
            readLine(placa);
            const Car *car = hashTable.search(placa);
            if (car == NULL) {
                cout << "dato no encontrado" << endl;
            } else {
                cout << car->placa << " " << car->marca << " " << car->modelo
                     << " " << car->anio << endl;
            }
        }
        cout << endl;  // separador visual de cada operacion
    }
    return 0;
}