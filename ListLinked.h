#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
    private:
        Node<T>* first; // * Puntero al primer nodo de la lista
        int n;          // * Numero total de elementos

    public:
        // * Constructor y destructor
        ListLinked() {
            first = nullptr;
            n = 0;
        }

        ~ListLinked() {
            Node<T>* aux;
            while (first != nullptr) {
                aux = first->next;
                delete first; // ! Liberar memoria nodo a nodo
                first = aux;
            }
        }

        // * Insercion de elementos
        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posicion invalida!");
            }

            if (pos == 0) {
                first = new Node<T>(e, first);
                n++;
                return;
            }

            Node<T>* current = first;
            for (int i = 0; i < pos - 1; i++) {
                current = current->next;
            }

            current->next = new Node<T>(e, current->next);
            n++;
        }

        // * Eliminacion de elementos
        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida!");
            }

            Node<T>* aux;
            if (pos == 0) {
                aux = first;
                T value = aux->data;
                first = first->next;
                delete aux;
                n--;
                return value;
            }

            Node<T>* current = first;
            for (int i = 0; i < pos - 1; i++) {
                current = current->next;
            }

            aux = current->next;
            current->next = aux->next;
            T value = aux->data;
            delete aux;
            n--;
            return value;
        }

        // * Consultas sin const para coincidir con List.h
        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posicion invalida!");
            }

            Node<T>* current = first;
            for (int i = 0; i < pos; i++) {
                current = current->next;
            }
            return current->data;
        }

        int search(T e) override {
            Node<T>* current = first;
            int pos = 0;

            while (current != nullptr) {
                if (current->data == e) {
                    return pos;
                }
                current = current->next;
                pos++;
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            insert(0, e);
        }

        // * Operadores sobrecargados
        T operator[](int pos) {
            return get(pos); // * Reutiliza la logica de get
        }

        template <typename W>
        friend std::ostream& operator<<(std::ostream& out, const ListLinked<W>& list);
};

// * Implementacion externa de operador <<
template <typename T>
std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
    out << "List => ";
    if (list.n == 0) {
        out << "[]";
        return out;
    }

    Node<T>* current = list.first;
    out << "[" << std::endl;
    while (current != nullptr) {
        out << "  " << current->data;
        if (current->next != nullptr) {
            out << std::endl;
        }
        current = current->next;
    }
    out << std::endl << "]";
    return out;
}

#endif
