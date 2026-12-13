#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/pau-olmos/Escritorio/Pr_PRA/P1/PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    /* ATRIBUTOS */
    private:
        int n; // Número de elementos almacenados actualmente en la tabla hash.
        int max; // Tamaño de la tabla hash (número total de cubetas).
        ListLinked<TableEntry<V>>* table; //Tabla de cubetas, representada por un array de punteros a listas enlazadas (tipo ListLinked<T>) que almacenan pares clave→valor (tipo TableEntry<V>).

    /* MÉTODOS */
    public:
        /* CONSTRUCTORES Y DESTRUCTORES */
        HashTable(int size) : n(), max(size) { table = new ListLinked<TableEntry<V>>[size]; }
        ~HashTable() { delete[] table; }

        /* GETTERS */
        int capacity() { return max; }

        /* SOBRECARGA DE OPERADORES */
        template <typename U>
        friend std::ostream& operator <<(std::ostream& out, const HashTable<U> &h);

    /* MÉTODOS PRIVADOS */
    private:
        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < key.size(); i++) sum += int(key.at(i));
            return (sum % max);
        }
};

#endif
