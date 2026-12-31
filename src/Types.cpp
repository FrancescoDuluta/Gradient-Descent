/** @author Francesco Duluta */

#include "Types.h"
#include <cmath>

Domain2D::Domain2D() : x_min(0.0), x_max(0.0), y_min(0.0), y_max(0.0) {}

Domain2D::Domain2D(double xmin, double xmax, double ymin, double ymax) 
    : x_min(xmin), x_max(xmax), y_min(ymin), y_max(ymax) {}

bool Domain2D::contains(const Point2D& p) const {
    return std::isfinite(p.x) && std::isfinite(p.y)
        && p.x >= x_min && p.x <= x_max
        && p.y >= y_min && p.y <= y_max;
}

GDConfig::GDConfig() : expression(), start(), step_size(0.0), grad_tol(0.0), max_iters(0), domain() {}

GDResult::GDResult() : trajectory(), converged(false), stopped_invalid(false), iterations(0) {}