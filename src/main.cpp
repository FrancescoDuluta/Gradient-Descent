/** @author Francesco Duluta */

#include "../include/ExprFunction.h"
#include "../include/GradientDescent.h"
#include "../include/Point2D.h"
#include "../include/Point3D.h"
#include "../include/Types.h"
#include "../include/Renderer.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

try {
    // parsing, compile, run, show
} catch (const std::exception& e) {
    std::cerr << "Errore: " << e.what() << std::endl;
    return 1;
} catch (...) {
    std::cerr << "Errore imprevisto durante l'esecuzione." << std::endl;
    return 1;
}

std::string expr;
Point2D start;
double step_size, grad_tol;
int max_iters;
double x_min, x_max, y_min, y_max;

vector<Point3D> trajectory;
bool converged;

