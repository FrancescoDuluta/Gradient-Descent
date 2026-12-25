/** @author Francesco Duluta */

#include "../include/Types.h"

Domain2D::Domain2D() : x_min(0.0), x_max(0.0), y_min(0.0), y_max(0.0) {}

Domain2D::Domain2D(double xmin, double xmax, double ymin, double ymax) 
    : x_min(xmin), x_max(xmax), y_min(ymin), y_max(ymax) {}

bool Domain2D::contains(const Point2D& p) const {
    if(p.x >= x_min && p.x <= x_max && p.y >= y_min && p.y <= y_max)
        return true;
    return false;
}
    /*
    bool Domain2D::isValid() const {
        // controlli su finitezza e x_min < x_max, y_min < y_max
    }
        */