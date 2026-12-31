/** @author Denis Ghimici */
#ifndef RENDERER_H
#define RENDERER_H

#include "ExprFunction.h"
#include "Types.h" 
#include <vector>
#include <cstddef>

class Renderer {
    public:
        Renderer();
        bool show(const ExprFunction& func, const Domain2D& domain, const GDResult& result);
    private:
        int nx_, ny_, width_, height_;
        std::vector<Point3D> sampleGrid(const ExprFunction& func, const Domain2D& domain) const;
        bool computeZBounds(const std::vector<Point3D>& grid, const GDResult& result, std::size_t visible_count, double& z_min, double& z_max) const;
        std::size_t countVisibleTrajectory(const GDResult& result, const Domain2D& domain) const;
        Point3D normalizePoint(const Point3D& p, const Domain2D& domain, double z_min, double z_max) const;
        void drawSurface(const std::vector<Point3D>& grid, const Domain2D& domain, double z_min, double z_max) const;
        void drawTrajectory(const GDResult& result, std::size_t visible_count, const Domain2D& domain, double z_min, double z_max) const;
        void drawAxes() const;
};

#endif