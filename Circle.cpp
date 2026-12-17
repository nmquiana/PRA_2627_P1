#include "Circle.h"
#include <cmath>
#include <stdexcept>

// * Constructor por defecto: llama implícitamente a Shape() (color = "red"), centro y radio
Circle::Circle() : Shape(), center(0,0), radius(1){}

// *Constructor con parametros delega la validacion de color
Circle::Circle(std::string color, Point2D center, double radius) : Shape (color), center(center){
    set_radius(radius);
}

Point2D Circle::get_center()const{
    return center;
}

void Circle::set_center(Point2D p){
    center = p;
}

double Circle::get_radius() const{
    return radius;
}

void Circle::set_radius(double r){
    if(r<0){
        throw std::invalid_argument("El radio no puede ser negativo");
    }
    radius = r;
}

double Circle::area() const{
    return 3.141592 * std::pow(radius,2);
}

double Circle::perimeter() const {
    return 2 * 3.141592 * radius;
}


void Circle::translate(double incX, double incY){
    center.x += incX;
    center.y += incY;
}

void Circle::print(){
    std::cout << *this;
}

std::ostream& operator<<(std::ostream &out, const Circle &c){
    out<< "Circulo: color" << c.color
        <<", centro es " << c.center
        <<", radio es" << c.radius ;
    return out;
}
