/** @author Lorenzo Logori */
#include "ExprFunction.h"
#include "exprtk.hpp"
#include <cmath> 
#include <string>

struct ExprFunction::Impl {
    double x;
    double y;
    exprtk::symbol_table<double> symbol_table;
    exprtk::expression<double> expression;
    bool compiled;

    Impl() : x(0.0), y(0.0), compiled(false) {
        symbol_table.add_variable("x", x);
        symbol_table.add_variable("y", y);
        symbol_table.add_constants();
        expression.register_symbol_table(symbol_table);
    }
};

ExprFunction::ExprFunction() : impl_(new Impl()) {}
ExprFunction::~ExprFunction() {}

bool ExprFunction::compile(const std::string& expr, std::string& error_msg) {
    impl_->compiled = false; 
    error_msg.clear();
    if(expr.find_first_not_of(" \t\r\n") == std::string::npos) {
        error_msg = "L'espressione e' vuota.";
        return false;
    }
    exprtk::parser<double> parser;
    if (!parser.compile(expr, impl_->expression)) {
        error_msg = parser.error();
        if(error_msg.empty())
            error_msg = "Errore di sintassi nell'espressione.";
        return false;
    }
    impl_->compiled = true;
    return true;
}

bool ExprFunction::evaluate(double x, double y, double& out_z) const {
    if (!impl_ || !impl_->compiled || !std::isfinite(x) || !std::isfinite(y)) 
        return false;
    impl_->x = x;
    impl_->y = y;
    double val = impl_->expression.value();
    if(!std::isfinite(val))
        return false;
    out_z = val;
    return true;
}

bool ExprFunction::gradient(const Point2D& p, Point2D& out_grad) const {
    if (!impl_ || !impl_->compiled || !std::isfinite(p.x) || !std::isfinite(p.y)) 
        return false;
    const double h = 1e-5;
    double fx_plus = 0.0, fx_minus = 0.0, fy_plus = 0.0, fy_minus = 0.0;
    if(!evaluate(p.x + h, p.y, fx_plus) 
        || !evaluate(p.x - h, p.y, fx_minus) 
        || !evaluate(p.x, p.y + h, fy_plus)
        || !evaluate(p.x, p.y - h, fy_minus)
    )
        return false;
    double dfdx = (fx_plus - fx_minus) / (2.0 * h);
    double dfdy = (fy_plus - fy_minus) / (2.0 * h);
    if (!std::isfinite(dfdx) || !std::isfinite(dfdy))
        return false;
    out_grad = Point2D(dfdx, dfdy);
    return true;  
}