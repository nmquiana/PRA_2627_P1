#ifndef LISTARRAY_H
#define LISTARRAY_H

#include "List.h"
#include <stdexcept>
#include <ostream>

template <typename T>
class ListArray : public List<T> {
    private:
        T* arr;                         // * Puntero al array dinámico
        int max;                        // * Capacidad máxima actual
        int n;                          // * Número de elementos reales
        static const int MINSIZE = 2;   // * Tamaño mínimo permitido

        // * Redimensiona el array copiando los datos y liberando memoria vieja
        void resize(int new_size) {
            T* new_arr = new T[new_size];
            for (int i = 0; i < n; i++) {
                new_arr[i] = arr[i];
            }
            delete[] arr; // ! Siempre delete[] (con corchetes) para arrays
            arr = new_arr;
            max = new_size;
        }

    public:
        // * Constructor y destructor
        ListArray() : max(MINSIZE), arr(new T[MINSIZE]), n(0) {}
        ~ListArray() { delete[] arr; }

        // * Acceso e impresión
        T operator[](int pos) {
            if (pos < 0 || pos >= n) throw std::out_of_range("Posición inválida!");
            return arr[pos];
        }

        friend std::ostream& operator<<(std::ostream& out, const ListArray<T>& list) {
            out << "List => ";
            if (list.n == 0) return out << "[]";

            out << "[" << std::endl;
            for (int i = 0; i < list.n; i++) {
                out << "  " << list.arr[i] << (i < list.n - 1 ? "\n" : "");
            }
            return out << std::endl << "]";
        }

        // * Inserción (desplaza elementos a la derecha)
        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) throw std::out_of_range("Posición inválida!"); // ! Permite pos == n
            if (n == max) resize(max * 2);

            for (int i = n; i > pos; i--) {
                arr[i] = arr[i - 1];
            }
            arr[pos] = e;
            n++;
        }

        // * Borrado (desplaza elementos a la izquierda)
        T remove(int pos) override {
            if (pos < 0 || pos >= n) throw std::out_of_range("Posición inválida!");
            T removed = arr[pos];

            for (int i = pos; i < n - 1; i++) {
                arr[i] = arr[i + 1];
            }
            n--;

            // * Reduce capacidad a la mitad si sobra mucho espacio
            if (n < max / 4 && max > MINSIZE) resize(max / 2);
            return removed;
        }

        // * Consultas basicas sin const debe coincidir con List.h
        T get(int pos) override {
            if (pos < 0 || pos >= n) throw std::out_of_range("Posicion invalida!");
            return arr[pos];
        }

        int search(T e)  override {
            for (int i = 0; i < n; i++) {
                if (arr[i] == e) return i;
            }
            return -1;
        }

        bool empty()  override { return n == 0; }
        int size()  override { return n; }
        void append(T e) override { insert(n, e); }
        void prepend(T e) override { insert(0, e); }
};

#endif
