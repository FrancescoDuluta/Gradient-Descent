/** @author Denis Ghimici */

#include "Renderer.h" 
#include <GLFW/glfw3.h>
#include <cmath> 
#include <cstddef> 
#include <iostream>

Renderer::Renderer() : nx_(60), ny_(60), width_(1024), height_(768) {}

// Campionamento della griglia
std::vector<Point3D> Renderer::sampleGrid(const ExprFunction& func, const Domain2D& domain) const {
    if(nx_ < 2 || ny_ < 2) {
        std::cerr << "Errore: Divisione per zero!" << std::endl;
        return std::vector<Point3D>();
    }
    std::vector<Point3D> grid(static_cast<std::size_t>(nx_) * static_cast<std::size_t>(ny_));
    double dx = (domain.x_max - domain.x_min) / (nx_ - 1);
    double dy = (domain.y_max - domain.y_min) / (ny_ - 1);
    // Due cicli annidati (i per y da 0 a ny_ - 1, j per x da 0 a nx_ - 1
    for(int i = 0; i < ny_; i++) {
        for(int j = 0; j < nx_; j++) {
            double z = 0.0;
            double x = domain.x_min + j * dx;
            double y = domain.y_min + i * dy;
            bool ok = func.evaluate(x, y, z);
            grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)] = Point3D(Point2D(x, y), z, ok);
        }
    }
    return grid;
}

// Prefisso visibile della traiettoria
std::size_t Renderer::countVisibleTrajectory(const GDResult& result, const Domain2D& domain) const {
    std::size_t visible_count = 0;
    
    for(std::size_t i = 0; i < result.trajectory.size(); i++) {
        const Point3D& p = result.trajectory[i];
        if(!p.valid || !domain.contains(p.xy))
            break;
        visible_count++;
    }
    return visible_count;
}

// Quota z
bool Renderer::computeZBounds(const std::vector<Point3D>& grid,
                              const GDResult& result,
                              std::size_t visible_count,
                              double& z_min,
                              double& z_max) const {
    bool found = false;
    auto updateBounds = [&](const Point3D& p) {
        if (!p.valid)
            return;
        if (!found) {
            z_min = p.z;
            z_max = p.z;
            found = true;
        } else {
            if (p.z < z_min) z_min = p.z;
            if (p.z > z_max) z_max = p.z;
        }
    };

    for (std::size_t i = 0; i < grid.size(); ++i) {
        updateBounds(grid[i]);
    }

    std::size_t limit = (visible_count < result.trajectory.size())
                            ? visible_count
                            : result.trajectory.size();
    for (std::size_t k = 0; k < limit; ++k) {
        updateBounds(result.trajectory[k]);
    }

    return found;
}

// Mormalizzazione nel cubo [-1, 1]^3
Point3D Renderer::normalizePoint(const Point3D& p,
                                 const Domain2D& domain,
                                 double z_min,
                                 double z_max) const {
    Point3D out = p;
    double dx = domain.x_max - domain.x_min;
    double dy = domain.y_max - domain.y_min;
    double dz = z_max - z_min;

    out.xy.x = (dx < 1e-12) ? 0.0 : (2.0 * (p.xy.x - domain.x_min) / dx - 1.0);
    out.xy.y = (dy < 1e-12) ? 0.0 : (2.0 * (p.xy.y - domain.y_min) / dy - 1.0);
    out.z    = (dz < 1e-12) ? 0.0 : (2.0 * (p.z - z_min) / dz - 1.0);
    return out;
}

// Finestra GLFW e contesto OpenGL
bool Renderer::show(const ExprFunction& func, const Domain2D& domain, const GDResult& result) {
    std::vector<Point3D> grid = sampleGrid(func, domain);
    if(grid.empty()) {
        std::cerr << "Errore: Griglia vuota!" << std::endl;
        return false;
    }

    std::size_t visible_count = countVisibleTrajectory(result, domain);
    if (result.trajectory.empty()) {
        std::cout << "Avviso: nessuna traiettoria da visualizzare." << std::endl;
    } else if (visible_count == 0) {
        std::cout << "Avviso: punto di partenza fuori dal dominio o non valido; percorso non visibile." << std::endl;
    } else if (visible_count < result.trajectory.size()) {
        std::cout << "Avviso: il percorso esce dal dominio (o incontra un valore non valido); traiettoria visibile solo in parte." << std::endl;
    }

    double z_min = 0.0, z_max = 0.0;
    if (!computeZBounds(grid, result, visible_count, z_min, z_max)) {
        std::cerr << "Errore: nessun punto valido trovato per calcolare la quota z." << std::endl;
        return false;
    }

    if(!glfwInit()) {
        std::cerr << "Errore su glfwInit()" << std::endl;
        return false;
    }
    GLFWwindow* window = glfwCreateWindow(width_, height_, "Gradient Descent 3D", nullptr, nullptr);
    if(window == nullptr) {
        glfwTerminate();
        std::cerr << "Errore: impossibile creare la finestra GLFW/OpenGL." << std::endl;
        return false;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.96f, 0.96f, 0.97f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        int fb_w = 0, fb_h = 0;
        glfwGetFramebufferSize(window, &fb_w, &fb_h);
        if(fb_w == 0 || fb_h == 0) {
            glfwPollEvents(); 
            continue;
        }
        glViewport(0, 0, fb_w, fb_h);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Matrice di proiezione
        double aspect = static_cast<double>(fb_w) / static_cast<double>(fb_h);
        double view = 1.9;
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        if (aspect >= 1.0)
            glOrtho(-view * aspect, view * aspect, -view, view, -5.0, 5.0);
        else
            glOrtho(-view, view, -view / aspect, view / aspect, -5.0, 5.0);

        // Matrice ModelView (ruota il piano $xy$ e porta l'asse $z$ matematico verso l'alto, con l'angolo (x_max, y_min) davanti
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotatef(-65.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(-45.0f, 0.0f, 0.0f, 1.0f);
        drawSurface(grid, domain, z_min, z_max);
        drawAxes();
        drawTrajectory(result, visible_count, domain, z_min, z_max);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window); 
    glfwTerminate(); 
    return true;
}

// Superficie
void Renderer::drawSurface(const std::vector<Point3D>& grid, const Domain2D& domain, double z_min, double z_max) const {
    glEnable(GL_POLYGON_OFFSET_FILL); 
    glPolygonOffset(1.0f, 1.0f);
    auto emitVertex = [&](const Point3D& p) {
        Point3D v = normalizePoint(p, domain, z_min, z_max);

        float t = static_cast<float>((v.z + 1.0) * 0.5);
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float r = 0.15f + t * (0.65f - 0.15f);
        float g = 0.30f + t * (0.85f - 0.30f);
        float b = 0.65f + t * (0.95f - 0.65f);

        glColor3f(r, g, b);
        glVertex3d(v.xy.x, v.xy.y, v.z);
    };  
    glBegin(GL_TRIANGLES);
    for(int i = 0; i < ny_ -1; i++) {
        for(int j = 0; j < nx_ -1; j++) {
            const Point3D& A = grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)]; 
            const Point3D& B = grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j + 1)]; 
            const Point3D& C = grid[static_cast<std::size_t>(i + 1) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)]; 
            const Point3D& D = grid[static_cast<std::size_t>(i + 1) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j + 1)];
            if(A.valid && B.valid && C.valid) {
                emitVertex(A);
                emitVertex(B);
                emitVertex(C);
            }
            if(B.valid && D.valid && C.valid) {
                emitVertex(B);
                emitVertex(D);
                emitVertex(C);
            } 
        }
    }  
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);
    const int grid_step = 4;
    glLineWidth(1.0f);
    glColor3f(0.25f, 0.35f, 0.50f);
    glBegin(GL_LINES);
    for (int i = 0; i < ny_; i += grid_step) {
        for (int j = 0; j < nx_ - 1; ++j) {
            const Point3D& p1 = grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)];
            const Point3D& p2 = grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j + 1)];
            if (p1.valid && p2.valid) {
                Point3D v1 = normalizePoint(p1, domain, z_min, z_max);
                Point3D v2 = normalizePoint(p2, domain, z_min, z_max);
                glVertex3d(v1.xy.x, v1.xy.y, v1.z);
                glVertex3d(v2.xy.x, v2.xy.y, v2.z);
            }
        }
    }
    for (int j = 0; j < nx_; j += grid_step) {
        for (int i = 0; i < ny_ - 1; ++i) {
            const Point3D& p1 = grid[static_cast<std::size_t>(i) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)];
            const Point3D& p2 = grid[static_cast<std::size_t>(i + 1) * static_cast<std::size_t>(nx_) + static_cast<std::size_t>(j)];
            if (p1.valid && p2.valid) {
                Point3D v1 = normalizePoint(p1, domain, z_min, z_max);
                Point3D v2 = normalizePoint(p2, domain, z_min, z_max);
                glVertex3d(v1.xy.x, v1.xy.y, v1.z);
                glVertex3d(v2.xy.x, v2.xy.y, v2.z);
            }
        }
    }
    glEnd();
}

// Traiettoria e marker
void Renderer::drawTrajectory(const GDResult& result,
                              std::size_t visible_count,
                              const Domain2D& domain,
                              double z_min,
                              double z_max) const {
    if (visible_count > result.trajectory.size())
        visible_count = result.trajectory.size();
    if (visible_count == 0)
        return;

    const double z_lift = 0.02;

    if (visible_count >= 2) {
        glLineWidth(3.0f);
        glColor3f(0.85f, 0.25f, 0.05f);
        glBegin(GL_LINE_STRIP);
        for (std::size_t k = 0; k < visible_count; ++k) {
            Point3D v = normalizePoint(result.trajectory[k], domain, z_min, z_max);
            glVertex3d(v.xy.x, v.xy.y, v.z + z_lift);
        }
        glEnd();
    }

    glPointSize(10.0f);
    glBegin(GL_POINTS);

    // Partenza (verde)
    Point3D start_v = normalizePoint(result.trajectory[0], domain, z_min, z_max);
    glColor3f(0.0f, 0.65f, 0.2f);
    glVertex3d(start_v.xy.x, start_v.xy.y, start_v.z + z_lift + 0.004);

    // Arrivo (rosso) oppure ultimo punto visibile (arancione) se troncato
    Point3D end_v = normalizePoint(result.trajectory[visible_count - 1], domain, z_min, z_max);
    if (visible_count < result.trajectory.size()) {
        glColor3f(0.95f, 0.65f, 0.0f);
    } else {
        glColor3f(0.85f, 0.1f, 0.1f);
    }
    glVertex3d(end_v.xy.x, end_v.xy.y, end_v.z + z_lift + 0.008);

    glEnd();

    glLineWidth(1.0f);
    glPointSize(1.0f);
}

// Disegna gli assi XYZ
void Renderer::drawAxes() const {
    const double start = -1.0;
    const double end   =  1.15;

    glLineWidth(2.0f);
    glBegin(GL_LINES);

    // Asse X (rosso)
    glColor3f(0.85f, 0.15f, 0.15f);
    glVertex3d(start, start, start);
    glVertex3d(end,   start, start);

    // Asse Y (verde)
    glColor3f(0.15f, 0.65f, 0.15f);
    glVertex3d(start, start, start);
    glVertex3d(start, end,   start);

    // Asse Z (blu)
    glColor3f(0.15f, 0.25f, 0.85f);
    glVertex3d(start, start, start);
    glVertex3d(start, start, end);

    glEnd();
    glLineWidth(1.0f);
}