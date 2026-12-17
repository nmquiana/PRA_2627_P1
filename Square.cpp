#include "Square.h"
#include <stdexcept>

// * Comprueba que las 4 aristas tengan exactamente la misma longitud
bool Square::check(Point2D* vertices) {
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    return (d01 == d12 && d12 == d23 && d23 == d30);
}

// * Constructor por defecto: Rectangle() ya crea el array  y pone color 
Square::Square() : Rectangle() {
    vs[0] = Point2D(-1, 1);
    vs[1] = Point2D(1, 1);
    vs[2] = Point2D(1, -1);
    vs[3] = Point2D(-1, -1);
}

// * Constructor para valida que sea un cuadrado antes de copiar vertices
Square::Square(std::string color, Point2D* vertices) : Rectangle() {
    if (!check(vertices)) {
        throw std::invalid_argument("los vertices no san validos para el cuadrado");
    }
    set_color(color);
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

void Square::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Los vertices no conforman un cuadrado cavalido");
    }
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

void Square::print() {
    std::cout << *this;
}

std::ostream& operator<<(std::ostream &out, const Square &square) {
    out << "[Cuadrado: color = " << square.color;
    for (int i = 0; i < Rectangle::N_VERTICES; i++) {
        out << "; v" << i << " = " << square.vs[i];
    }
    out << "]";
    return out;
}

