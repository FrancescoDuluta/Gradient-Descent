/** @author Francesco Duluta */

#ifndef POINT2D_H
#define POINT2D_H

#include <ostream>

struct Point2D {
    double x = 0.0; // Coordinata orizzontale x.
    double y = 0.0; // Coordinata verticale y.

    Point2D() = default;
    Point2D(double x_val, double y_val);
    Point2D(const Point2D& p);

    Point2D operator+(const Point2D& other) const;
    Point2D operator-(const Point2D& other) const;
    Point2D operator*(double scalar) const;
    Point2D& operator=(const Point2D& other);
    bool operator>(const Point2D& other) const;
    bool operator<(const Point2D& other) const;
    bool operator==(const Point2D& other) const;
    
    double norm() const;
};

Point2D operator*(double scalar, const Point2D& p);
std::ostream& operator<<(std::ostream& os, const Point2D& p);

#endif