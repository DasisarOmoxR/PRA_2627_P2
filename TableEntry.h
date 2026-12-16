#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    /* ATRIBUTOS */
    public:
        std::string key;
        V value;

    /* MÉTODOS */
    public:
        /* CONSTRUCTORES */
        TableEntry() : key(""), value() {}
        TableEntry(std::string key) : key(key), value() {}
        TableEntry(std::string key, V value) : key(key), value(value) {}

        /* SOBRECARGA DE OPERADORES */
        template <typename U>
        friend bool operator ==(const TableEntry<U> &t1, const TableEntry<U> &t2);
        template <typename U>
        friend bool operator !=(const TableEntry<U> &t1, const TableEntry<U> &t2);
        template <typename U>
        friend std::ostream& operator <<(std::ostream &out, const TableEntry<U> &t);
        /* PARTE 2 SOBRECARGA DE OPERADORES */
        template <typename U>
        friend bool operator <(const TableEntry<U> &t1, const TableEntry<U> &t2);
        template <typename U>
        friend bool operator >(const TableEntry<U> &t1, const TableEntry<U> &t2);
};

/* IMPLEMENTACIÓN SOBRECARGA DE OPERADORES */
template <typename V>
bool operator ==(const TableEntry<V> &t1, const TableEntry<V> &t2) { return (t1.key == t2.key); }
template <typename V>
bool operator !=(const TableEntry<V> &t1, const TableEntry<V> &t2) { return (t1.key != t2.key); }
template <typename V>
std::ostream& operator <<(std::ostream &out, const TableEntry<V> &t) {
    out << std::endl;
    out << "=======================" << std::endl;
    out << "    " << "Clave: " << t.key << std::endl;
    out << "    " << "Valor: " << t.value << std::endl;
    out << "=======================" << std::endl;
    return out;
}
/* IMPLEMENTACIÓN PARTE 2 SOBRECARGA DE OPERADORES */
template <typename V>
bool operator <(const TableEntry<V> &t1, const TableEntry<V> &t2) { return (t1.value < t2.value); }
template <typename V>
bool operator >(const TableEntry<V> &t1, const TableEntry<V> &t2) { return (t1.value > t2.value); }

#endif
