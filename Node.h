#ifndef NODE_H
#define NODE_H

#include <ostream>

template <typename T>
class Node {
    public:
        // * Atributos del nodo
        T data;
        Node<T>* next;

        // * Constructor, donde next apunta a nullptr por defecto
        Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}

        // * Sobrecarga global de << para imprimir el dato del nodo
        friend std::ostream& operator<<(std::ostream &out, const Node<T> &node) {
            out << node.data;
            return out;
        }
};

#endif
