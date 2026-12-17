#include "Rectangle.h"
#include <stdexcept>

// * Comprueba que los lados opuestos midan lo mismo: d(v0,v1) == d(v2,v3) y d(v1,v2) == d(v3,v0)
bool Rectangle::check(Point2D* vertices) {
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    return (d01 == d23 && d12 == d30);
}

// * Constructor por defecto color rojo y vertices 
Rectangle::Rectangle() : Shape() {
    vs = new Point2D[N_VERTICES];
    vs[0] = Point2D(-1, 0.5);
    vs[1] = Point2D(1, 0.5);
    vs[2] = Point2D(1, -0.5);
    vs[3] = Point2D(-1, -0.5);
}

// * Constructor para valida los vertices antes de copiarlos
Rectangle::Rectangle(std::string color, Point2D* vertices) : Shape(color) {
    if (!check(vertices)) {
        throw std::invalid_argument("Los vertices no construyen un rectangulo valido");
    }
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

// * Constructor de copia reserva memoria nueva (copia profunda) para que no compartan puntero
Rectangle::Rectangle(const Rectangle &r) : Shape(r.color) {
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = r.vs[i];
    }
}

// * Destructor libera el array dinamico con delete[]
Rectangle::~Rectangle() {
    delete[] vs;
}

Point2D Rectangle::get_vertex(int ind) const {
    if (ind < 0 || ind >= N_VERTICES) {
        throw std::out_of_range("Índice de vértice inválido!");
    }
    return vs[ind];
}

// * Reutiliza get_vertex() para no duplicar la comprobacion de rango
Point2D Rectangle::operator[](int ind) const {
    return get_vertex(ind);
}

void Rectangle::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("No estas contruyendo bien el rectangulo");
    }
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

// * Operador de asignacion de copia (=)
Rectangle& Rectangle::operator=(const Rectangle &r) {
    if (this != &r) { // * Evita auto-asignación (r1 = r1)
        this->color = r.color;
        for (int i = 0; i < N_VERTICES; i++) {
            this->vs[i] = r.vs[i];
        }
    }
    return *this;
}

// * Area = base * altura = d(v0, v1) * d(v1, v2)
double Rectangle::area() const {
    return Point2D::distance(vs[0], vs[1]) * Point2D::distance(vs[1], vs[2]);
}

// * Perimetro = 2 * (base + altura)
double Rectangle::perimeter() const {
    return 2 * (Point2D::distance(vs[0], vs[1]) + Point2D::distance(vs[1], vs[2]));
}

// * Traslada todos los vertices sumando incX e incY
void Rectangle::translate(double incX, double incY) {
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i].x += incX;
        vs[i].y += incY;
    }
}

void Rectangle::print() {
    std::cout << *this;
}

std::ostream& operator<<(std::ostream &out, const Rectangle &r) {
    out << "[Rectangulo: color = " << r.color;
    for (int i = 0; i < Rectangle::N_VERTICES; i++) {
        out << "; v" << i << " = " << r.vs[i];
    }
    out << "]";
    return out;
}
