#ifndef CIRCLE_H
#define CIRCLE_H

#include <iostream>
#include "Shape.h"

class Circle : public Shape {
    private:
        Point2D center;
        double radius;
    
    public:
        // * Cosntructores y destructores
        Circle();
        Circle(std::string color, Point2D center, double radius);

        // *consultor del atributo center
        Point2D get_center() const;
        
        // *modificador del atributo center
        void set_center(Point2D p);

        // *consultor del atributo radius
        double get_radius() const;
        // *modificador del atributo radius
        void set_radius(double r);

        //*Metodos abstractos
        double area() const override;
        double perimeter() const override;
        void translate(double incX, double);
        void print() override;

        friend std::ostream& operator<<(std::ostream &out, const Circle &c);
};
#endif