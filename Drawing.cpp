#include "Drawing.h"
#include <iostream> 

// * Constructor reserva memoria dinámica 
Drawing::Drawing() {
    shapes = new ListArray<Shape*>();
}

// * Destructor libera la memoria de la lista shapes
Drawing::~Drawing() {
    delete shapes;
}

// * Añade al frente inicio de la lista -> prepend
void Drawing::add_front(Shape* shape) {
    shapes->prepend(shape);
}

// * Añade al fondo final de la lista -> append
void Drawing::add_back(Shape* shape) {
    shapes->append(shape);
}

// * Recorre todas las figuras y llama a su metodo polimorfico print()
void Drawing::print_all() {
    for (int i = 0; i < shapes->size(); i++) {
        shapes->get(i)->print();
        std::cout << std::endl;
    }
}

// * Suma el area solo de las figuras que sean Circle
double Drawing::get_area_all_circles() {
    double total_area = 0.0;
    for (int i = 0; i < shapes->size(); i++) {
        // * dynamic_cast devuelve nullptr si shapes->get(i) no es un Circle
        Circle* c = dynamic_cast<Circle*>(shapes->get(i));
        if (c != nullptr) {
            total_area += c->area();
        }
    }
    return total_area;
}

// * Traslada solo las figuras que sean Square
void Drawing::move_squares(double incX, double incY) {
    for (int i = 0; i < shapes->size(); i++) {
        // * dynamic_cast devuelve nullptr si shapes->get(i) no es un Square
        Square* s = dynamic_cast<Square*>(shapes->get(i));
        if (s != nullptr) {
            s->translate(incX, incY);
        }
    }
}
