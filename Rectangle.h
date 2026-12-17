#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <iostream>
#include <stdexcept>
#include "Shape.h"
#include "Point2D.h"

class Rectangle : public Shape {
    protected:
        // * Puntero al array dinamico y SHape puede acceder
        Point2D* vs;

    private:
        // * Comprueba si se forma bien el rectangulo con sus lados iguales
        static bool check(Point2D* vertices);

    public:
        // * Constante publica las vertices
        static int const N_VERTICES = 4;

        // * Constructores, constructor de copia y destructor
        Rectangle();
        Rectangle(std::string color, Point2D* vertices);
        Rectangle(const Rectangle &r);
        ~Rectangle();

        // * Consultores, modificadores y operadores propios
        Point2D get_vertex(int ind) const;
        Point2D operator[](int ind) const;
        virtual void set_vertices(Point2D* vertices); // * virtual porque Square la sobreescribirá
        Rectangle& operator=(const Rectangle &r);

        // * Metodos abstractos heredados de Shape
        double area() const override;
        double perimeter() const override;
        void translate(double incX, double incY) override;
        void print() override;

        friend std::ostream& operator<<(std::ostream &out, const Rectangle &r);
};

#endif
