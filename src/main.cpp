/** @author Francesco Duluta */

#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <cmath>
#include <exception>
#include "ExprFunction.h"
#include "GradientDescent.h"
#include "Types.h"
#include "Renderer.h"

namespace {
    bool readDouble(const std::string& prompt, double& out) {
        std::cout << prompt;
        std::cin >> out;
        if(std::cin.fail() || !std::isfinite(out))
            return false;
        return true;
    }

    bool readInt(const std::string& prompt, int& out) {
        std::cout << prompt;
        std::cin >> out;
        if(std::cin.fail())
            return false;
        return true;
    }

    bool readConfig(GDConfig& cfg) {
        std::cout << "Espressione f(x,y): ";
        std::getline(std::cin, cfg.expression);
        std::string::size_type first = cfg.expression.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cerr << "Errore: l'espressione non puo' essere vuota!" << std::endl;
            return false;
        }
        std::string::size_type last = cfg.expression.find_last_not_of(" \t\r\n");
        cfg.expression = cfg.expression.substr(first, last - first + 1);
        if(!readDouble("Coordinata iniziale x: ", cfg.start.x)) {
            std::cerr << "Errore nella coordinata iniziale x!" << std::endl;
            return false;
        }
        if(!readDouble("Coordinata iniziale y: ", cfg.start.y)) {
            std::cerr << "Errore nella coordinata iniziale y!" << std::endl;
            return false;
        }
        if(!readDouble("Larghezza del passo (step size): ", cfg.step_size) || cfg.step_size <= 0.0) {
            std::cerr << "Errore nella larghezza del passo (step size)!" << std::endl;
            return false;
        }
        if(!readDouble("Tolleranza del gradiente: ", cfg.grad_tol) || cfg.grad_tol < 0.0) {
            std::cerr << "Errore nella tolleranza del gradiente!" << std::endl;
            return false;
        }
        if (!readInt("Numero massimo iterazioni: ", cfg.max_iters) || cfg.max_iters <= 0) {
            std::cerr << "Errore nel numero massimo di iterazioni!" << std::endl;
            return false;
        }
        int c = std::cin.peek();
        if (c != EOF && !std::isspace(static_cast<unsigned char>(c))) {
            std::cerr << "Errore nel numero massimo di iterazioni!" << std::endl;
            return false;
        }
        if(
            !readDouble("x minima del dominio: ", cfg.domain.x_min) 
            || !readDouble("x massima del dominio: ", cfg.domain.x_max)
            || !readDouble("y minima del dominio: ", cfg.domain.y_min) 
            || !readDouble("y massima del dominio: ", cfg.domain.y_max)
            || cfg.domain.x_min >= cfg.domain.x_max 
            || cfg.domain.y_min >= cfg.domain.y_max
        ) {
            std::cerr << "Errore nei valori del dominio!" << std::endl;
            return false;    
        }
        return true;
    }
}

int main() {
    GDConfig cfg;
    std::string err;
    try {
        if(!readConfig(cfg))
            return 1;
        ExprFunction func;
        if(!func.compile(cfg.expression, err)) {
            std::cerr << err << std::endl;
            return 1;
        }
        GradientDescent gd;
        GDResult result = gd.run(func, cfg);
        Renderer renderer;
        if(!renderer.show(func, cfg.domain, result)) {
            std::cerr << "Errore nella visualizzazione!" << std::endl;
            return 1;
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Errore imprevisto durante l'esecuzione." << std::endl;
        return 1;
    }
}





