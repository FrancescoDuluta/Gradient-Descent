/** @author Francesco Duluta */
#ifndef POINT3D_H
#define POINT3D_H

#include "Point2D.h"

struct Point3D {
    Point2D xy;
    double z;
    bool valid; // serve a saltare i triangoli della mesh dove la valutazione fallisce o produce valori non finiti

    Point3D();
    Point3D(const Point2D &p, double z_val, bool is_valid = true);
};

#endif