/** @author Lorenzo Logori */

#include "GradientDescent.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>

void GradientDescent::printStatus(int iter, const Point2D& p, double f_val, double grad_norm) const {
    std::ios::fmtflags old_flags = std::cout.flags();
    std::streamsize old_prec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(6);

    std::cout << "k: " << iter
            << "\tpunto p_k: " << p
            << "\tvalore f(p_k): " << f_val
            << "\t||grad||: " << grad_norm << std::endl;

    std::cout.flags(old_flags);
    std::cout.precision(old_prec);
}

GDResult GradientDescent::run(const ExprFunction& func, const GDConfig& cfg) const {
    GDResult result;
    result.converged = false;
    result.stopped_invalid = false;
    result.iterations = 0;
    if (!(cfg.step_size > 0.0 && std::isfinite(cfg.step_size)
        && cfg.grad_tol >= 0.0 && std::isfinite(cfg.grad_tol)
        && cfg.max_iters > 0
        && std::isfinite(cfg.start.x) && std::isfinite(cfg.start.y))) {
        result.stopped_invalid = true;
        std::cerr << "Errore: parametri di configurazione non validi." << std::endl;
        return result;
    }
    int reserve_n = std::min(cfg.max_iters, 10000) + 1;
    result.trajectory.reserve(static_cast<std::size_t>(reserve_n));
    Point2D curr = cfg.start;
    int k = 0;
    int last_printed = -1;
    while (true) {
        double f_val = 0.0;
        bool ok_f = func.evaluate(curr.x, curr.y, f_val);
        Point3D current_pt(curr, f_val, ok_f);
        if(!current_pt.valid) {
            result.stopped_invalid = true; result.iterations = k;
            std::cerr << "Errore: la funzione non è definita o produce valori non finiti all'iterazione " << k << "!" << std::endl;
            break;
        }
        result.trajectory.push_back(current_pt);
        Point2D grad;
        bool ok_g = func.gradient(curr, grad);
        if (!ok_g || !std::isfinite(grad.x) || !std::isfinite(grad.y)) {
            result.stopped_invalid = true;
            result.iterations = k;
            if (last_printed != k) {
                printStatus(k, curr, f_val, std::numeric_limits<double>::quiet_NaN());
                last_printed = k;
            }
            std::cerr << "Errore: gradiente non definito o non finito all'iterazione "
                    << k << "." << std::endl;
            break;
        }
        double grad_norm = grad.norm();
        if(!std::isfinite(grad_norm)) {
            result.stopped_invalid = true;
            printStatus(k, curr, f_val, std::numeric_limits<double>::quiet_NaN());
            result.iterations = k;
            std::cerr << "Errore: norma del gradiente non finita (NaN/Inf)!" << std::endl;
            break;
        }
        if (k % 10 == 0) {
            printStatus(k, curr, f_val, grad_norm);
            last_printed = k;
        }
        if(grad_norm <= cfg.grad_tol) {
            if(last_printed != k) {
                printStatus(k, curr, f_val, grad_norm); 
                last_printed = k;
            }
            result.converged = true; result.iterations = k;
            std::cout << "Convergenza raggiunta!"
                << "\nIterazioni eseguite: " << k 
                << "\tPunto finale: " << current_pt.xy
                << "\tValore di f: " << f_val
                << "\tNorma del gradiente: " << grad_norm << std::endl;
            break;
        }
        if(k >= cfg.max_iters) {
            if(last_printed != k) {
                printStatus(k, curr, f_val, grad_norm); 
                last_printed = k;
            }
            result.converged = false; 
            result.iterations = k;
            std::cout << "Arresto per massimo numero di aggiornamenti." << std::endl;
            break;
        }
        Point2D next = curr - cfg.step_size * grad;
        if (!std::isfinite(next.x) || !std::isfinite(next.y)) {
            if (last_printed != k) {
                printStatus(k, curr, f_val, grad_norm);
            }
            result.stopped_invalid = true;
            result.iterations = k;
            std::cerr << "Arresto all'iterazione " << k
                    << ": aggiornamento divergente (NaN/Inf)." << std::endl;
            break;
        }
        curr = next;
        ++k;
    }
    return result;
}