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
        ListLinked<TableEntry<V>>* table; // Tabla de cubetas, representada por un array de punteros a listas enlazadas (tipo ListLinked<T>) que almacenan pares clave→valor (tipo TableEntry<V>).

    /* MÉTODOS */
    public:
        /* CONSTRUCTORES Y DESTRUCTORES */
        HashTable(int size) : n(), max(size) { table = new ListLinked<TableEntry<V>>[size]; }
        ~HashTable() { delete[] table; }

        /* GETTERS */
        int capacity() { return max; }
        int entries() override { return n; }

        /* INSERCIÓN, BÚSQUEDA Y ELIMINACIÓN */
        void insert(std::string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);

            if (table[pos].search(entry) != -1)
                throw std::runtime_error("¡La llave ya existe!");
            table[pos].prepend(entry);
            n++;
        }
        V search(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int id = table[pos].search(entry);

            if (id != -1)
                return table[pos].get(id).value;

            else throw std::runtime_error("¡Llave no encontrada!");
        }
        V remove(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int id = table[pos].search(entry);

            if (id == -1)
                throw std::runtime_error("¡No se ha encontrado la llave a eliminiar!");

            V value = table[pos].remove(id).value;
            n--;
            return value;
        }

        /* SOBRECARGA DE OPERADORES */
        template <typename U>
        friend std::ostream& operator <<(std::ostream& out, const HashTable<U> &h);
        V operator [](std::string key) { return search(key); }

    /* MÉTODOS PRIVADOS */
    private:
        /* OBTENER POSICIÓN EN TABLA DE UNA KEY */
        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < key.size(); i++) sum += int(key.at(i));
            return (sum % max);
        }
};
/* IMPLEMENTACIÓN SOBRECARGA DE OPERADORES */
template <typename V>
std::ostream& operator <<(std::ostream& out, const HashTable<V> &h) {
    out << std::endl;
    out << "=======================" << std::endl;
    out << "    " << "Número de elementos: " << h.n << std::endl;
    out << "    " << "Máximo de elementos: " << h.max << std::endl;
    for (int i = 0; i < h.max; i++)
        out << "    " << "Cubeta: " << i << "= " << h.table[i] << std::endl;
    out << "=======================" << std::endl;
    return out;
}

#endif
