#ifndef SQUARE_H
#define SQUARE_H

#include <iostream>
#include "Rectangle.h"

class Square : public Rectangle {
    private:
        // * Comprueba que los 4 lados midan exactamente lo mismo
        static bool check(Point2D* vertices);

    public:
        // * Constructores
        Square();
        Square(std::string color, Point2D* vertices);

        // * Metodos sobreescritos de Rectangle
        void set_vertices(Point2D* vertices) override;
        void print() override;

        friend std::ostream& operator<<(std::ostream &out, const Square &square);
};

#endif

