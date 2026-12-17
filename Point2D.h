#ifndef POINT2D_H
#define POINT2D_H

#include <ostream>

class Point2D{
    public:
        // *Atributos Publicos
        double x;
        double y;

        // *Metodo Constructor con valores x defecto
        Point2D(double x = 0.0, double y= 0.0);

        // *Metodo estatico sin necesitar un objeto
        static double distance(const Point2D &a, const Point2D &b);

        bool operator == (const Point2D &other);
        bool operator != (const Point2D &other);

        friend std::ostream& operator <<(std::ostream &out, const Point2D &p);
};

#endif