#ifndef SHAPE_H
#define SHAPE_H

#include <string>
#include "Point2D.h"

class Shape {
    protected:
        // *Si permite acceder a shape y a sus hijas
        std::string color;
    
    public:
        // *Constructor y destructor virtual
        Shape();
        Shape(std::string color);
        virtual ~Shape()=default;
        
        // *DEvuelve el color de relleno y modifica el color de relleno
        std::string get_color() const;
        void set_color(std::string c);

        // ** Métodos virtuales puros (= 0): hacen que Shape sea una clase abstracta
        virtual double area() const = 0;
        virtual double perimeter() const = 0;
        virtual void translate(double incX, double incY) = 0;
        virtual void print() = 0;
};

#endif