/** @author Francesco Duluta */

#include "Point3D.h"
#include <cmath>

// Costruttore vuoto di default
Point3D::Point3D() : xy(), z(0.0), valid(false) {}

// Costruttore parametrico con member initializer list
Point3D::Point3D(const Point2D& p, double z_val, bool is_valid) : xy(p), z(z_val), 
    valid(is_valid && std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(z_val)) {}