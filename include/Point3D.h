/** @author Francesco Duluta */
#ifndef POINT3D_H
#define POINT3D_H

#include "Point2D.h"

struct Point3D {
    Point2D xy;
    double z;
    bool valid;

    Point3D() = default;
    Point3D(const Point2D& p, double z_val, bool is_valid = true);

    Point3D operator+(const Point3D& other) const;
    Point3D operator-(const Point3D& other) const;
    Point3D operator*(double scalar) const;
    Point3D& operator=(const Point3D& other);
    bool operator>(const Point3D& other) const;
    bool operator<(const Point3D& other) const;
    bool operator==(const Point3D& other) const;
    
    double norm() const;
};

#endif