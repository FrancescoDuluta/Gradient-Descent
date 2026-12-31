/** @author Lorenzo Logori */
#ifndef EXPRFUNCTION_H
#define EXPRFUNCTION_H

#include <memory>
#include <string>
#include "Point2D.h"

class ExprFunction {
    public:
        ExprFunction();
        ~ExprFunction();

        ExprFunction(const ExprFunction&) = delete;
        ExprFunction& operator=(const ExprFunction&) = delete;

        bool compile(const std::string& expr, std::string& error_msg);
        bool evaluate(double x, double y, double& out_z) const;
        bool gradient(const Point2D& p, Point2D& out_grad) const;
    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
};

#endif