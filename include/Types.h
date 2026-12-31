/** @author Francesco Duluta */
#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include "Point2D.h" 
#include "Point3D.h"

struct Domain2D {
    double x_min, x_max, y_min, y_max;
    Domain2D();
    Domain2D(double x_min, double x_max, double y_min, double y_max);
    bool contains(const Point2D& p) const;
};

struct GDConfig {
    GDConfig();
    std::string expression;
    Point2D start;
    double step_size;
    double grad_tol;
    int max_iters;
    Domain2D domain;
};

struct GDResult {
    GDResult();
    std::vector<Point3D> trajectory;
    bool converged;
    bool stopped_invalid;
    int iterations;
};

#endif