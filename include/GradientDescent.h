/** @author Lorenzo Logori */
#ifndef GRADIENTDESCENT_H
#define GRADIENTDESCENT_H

#include "ExprFunction.h"
#include "Types.h"

class GradientDescent {
    public:
        GDResult run(const ExprFunction& func, const GDConfig& cfg) const;
    private:
        void printStatus(int iter, const Point2D& p, double f_val, double grad_norm) const;
};  

#endif