# Guida Operativa Personale — Passo per Passo

**Ruolo:** Lead / Integrazione / Struttura Base (`main` + `feature/cli-integration`)  
**Regola d'oro:** Scrivi sempre in cima a ogni file `.h` e `.cpp` il commento con il tuo nome (es. `// Autore: <Tuo Nome>`). Usa include guard `#ifndef ... / #define ... / #endif` e estensione `.h` per tutti i tuoi header (C++11 stretto).

---

## Step 1 — Setup Repository e Struttura Base (15 min)

1. Crea il nuovo repository su GitHub (es. `SpadellataAllaNorma-Final`) e clonalo in locale:
   ```bash
   git clone <URL_DEL_REPO>
   cd SpadellataAllaNorma-Final
   ```
2. Crea le directory richieste dalla consegna:
   ```bash
   mkdir -p include src extern/include esempi
   ```
3. Scarica `exprtk.hpp` dal repository ufficiale e mettilo in `extern/include/exprtk.hpp`. *(Non rinominarlo in `.h`.)*
4. Crea nella root:
   - `CMakeLists.txt` (quello con `CMAKE_CXX_STANDARD 11`, `-O2 -DNDEBUG`, `include_directories` per `include` e `extern/include`, `find_package` per OpenGL e glfw3).
   - `.gitignore` (esclude `build/`, eseguibili, `*.o`, `*.zip`, file editor).

---

## Step 2 — Scrivi i Contratti Base (`include/`) e Pusha su `main` (20 min)

*Questo step sblocca subito Lorenzo e Denis. Non scrivere logica qui, solo tipi di dato e interfacce.*

### 2.1 `include/Point2D.h` (e `src/Point2D.cpp` se serve)
- Copia `Point2D` **invariata** dal progetto intermedio.
- Assicurati che:
  - abbia l'include guard `POINT2D_H`;
  - non usi feature C++14/17;
  - esponga `double x; double y;`, costruttori, `+`, `-`, `*` (scalare) e `norm()`.

### 2.2 `include/Point3D.h`
Scrivi la `struct Point3D` usando composizione con `Point2D`:
- Include guard `POINT3D_H`.
- `#include "Point2D.h"`.
- Campi:
  - `Point2D xy;`
  - `double z;`
  - `bool valid;`
- Costruttori:
  - Default: inizializza `xy()`, `z(0.0)`, `valid(false)`.
  - Parametrico: `(const Point2D& p, double z_val, bool is_valid = true)` che assegna `xy(p)`, `z(z_val)`, `valid(is_valid)`.

### 2.3 `include/Types.h`
Scrivi le tre `struct` condivise da tutti i moduli:
- Include guard `TYPES_H`.
- Include: `<string>`, `<vector>`, `"Point2D.h"`, `"Point3D.h"`.
- **`struct Domain2D`:**
  - Campi: `double x_min; double x_max; double y_min; double y_max;`
  - Metodo inline `bool contains(const Point2D& p) const`: restituisce `true` se `p.x >= x_min && p.x <= x_max && p.y >= y_min && p.y <= y_max`.
- **`struct GDConfig`:**
  - Campi:
    - `std::string expression;`
    - `Point2D start;`
    - `double step_size;`
    - `double grad_tol;`
    - `int max_iters;`
    - `Domain2D domain;`
- **`struct GDResult`:**
  - Campi:
    - `std::vector<Point3D> trajectory;`
    - `bool converged;`
    - `bool stopped_invalid;`
    - `int iterations;`

### 2.4 Commit e creazione branch per il team
```bash
git add .
git commit -m "chore: setup CMake C++11 -O2, ExprTk e contratti base"
git push -u origin main

# Crea e pusha i branch per il team
git branch feature/math-exprtk
git branch feature/opengl-ui
git branch feature/cli-integration
git push -u origin feature/math-exprtk feature/opengl-ui feature/cli-integration
```
**Avvisa Lorenzo e Denis:** ora possono fare `git pull` e lavorare nei loro branch senza conflitti.

---

## Step 3 — Scrivi `src/main.cpp` sul tuo branch `feature/cli-integration` (30 min)

Passa al tuo branch:
```bash
git checkout feature/cli-integration
```

Apri `src/main.cpp` e strutturalo esattamente in quest'ordine:

1. **Header da includere:**
   - `<iostream>`, `<string>`, `<limits>`, `<cmath>`, `<stdexcept>`
   - `"Types.h"`, `"ExprFunction.h"`, `"GradientDescent.h"`, `"Renderer.h"`

2. **Helper locali (in un namespace anonimo `namespace { ... }`):**
   - `bool readDouble(const std::string& prompt, double& out)`:
     - Stampa `prompt`, legge con `std::cin >> out`.
     - Se `std::cin.fail()` oppure `!std::isfinite(out)`, restituisce `false`.
   - `bool readInt(const std::string& prompt, int& out)`:
     - Stampa `prompt`, legge con `std::cin >> out`.
     - Se `std::cin.fail()`, restituisce `false`.
   - `bool readConfig(GDConfig& cfg)`:
     - Legge l'espressione con `std::getline(std::cin, cfg.expression)`.
     - Controlla che non sia vuota o solo spazi (es. `find_first_not_of(" \t\r\n") == std::string::npos`).
     - Legge `cfg.start.x`, `cfg.start.y` con `readDouble`.
     - Legge `cfg.step_size` e controlla `cfg.step_size > 0.0`.
     - Legge `cfg.grad_tol` e controlla `cfg.grad_tol >= 0.0`.
     - Legge `cfg.max_iters` e controlla `cfg.max_iters > 0`.
     - Legge `cfg.domain.x_min`, `x_max`, `y_min`, `y_max` e controlla `x_min < x_max` e `y_min < y_max`.
     - Se uno qualsiasi fallisce, stampa un messaggio chiaro su `std::cerr` e ritorna `false`.

3. **Funzione `main()`:**
   Avvolgi tutto il corpo in:
   ```cpp
   try {
       // 1. Leggi cfg con readConfig(cfg). Se false -> return 1.
       // 2. Crea ExprFunction func;
       //    Chiama func.compile(cfg.expression, err).
       //    Se false -> stampa err su std::cerr e return 1.
       // 3. Crea GradientDescent gd;
       //    GDResult result = gd.run(func, cfg);
       // 4. Crea Renderer renderer;
       //    Se !renderer.show(func, cfg.domain, result) -> stampa errore e return 1.
       // 5. return 0;
   } catch (const std::exception& e) {
       std::cerr << "Errore: " << e.what() << std::endl;
       return 1;
   } catch (...) {
       std::cerr << "Errore imprevisto durante l'esecuzione." << std::endl;
       return 1;
   }
   ```

4. **Commit del tuo lavoro:**
   ```bash
   git add src/main.cpp
   git commit -m "feat: lettura e validazione input in main.cpp"
   git push origin feature/cli-integration
   ```

---

## Step 4 — Integrazione e Merge dei Branch (20 min)

Quando Lorenzo e Denis hanno pushato i loro file:

1. Torna su `main` e fai il merge nell'ordine:
   ```bash
   git checkout main
   git merge feature/math-exprtk
   git merge feature/opengl-ui
   git merge feature/cli-integration
   ```
2. Controlla che in `CMakeLists.txt` la lista `SOURCES` contenga **tutti** i `.cpp` effettivi (`main.cpp`, `Point2D.cpp`, `ExprFunction.cpp`, `GradientDescent.cpp`, `Renderer.cpp`).
3. Compila da zero sulla **VM Ubuntu 24.04**:
   ```bash
   rm -rf build
   cmake -B build
   cmake --build build
   ```
4. Verifica che non ci siano **errori** e sistema eventuali **warning** di `-Wall -Wextra`.

---

## Step 5 — Test Obbligatori e Generazione dei 2 Esempi (25 min)

Esegui `./build/gradient_descent` e controlla tutti questi casi:

- [ ] **Test riferimento consegna:** `x^2 + y^2`, partenza `(1.7, -1.45)`, passo `0.18`, soglia `0.01`, max iter `50`, dominio `[-2, 2] x [-2, 2]`. Deve scendere verso `(0, 0)`.
- [ ] **Espressione diversa** (es. `sin(x) + cos(y)` o `(x - 1)^2 + 2*(y + 0.5)^2`).
- [ ] **Punto iniziale già stazionario:** `x^2 + y^2` da `(0, 0)` → 0 iterazioni, nessun crash.
- [ ] **Arresto per `max_iters`:** passo molto piccolo o `max_iters = 5`.
- [ ] **Espressione non valida:** `x^2 + * y` → messaggio d'errore pulito, uscita `return 1`.
- [ ] **Traiettoria fuori dominio:** partenza fuori da `[x_min, x_max] x [y_min, y_max]` → stampa che il percorso è visibile solo in parte.

Salva nella cartella `esempi/` i **2 esempi completi** richiesti:
- `esempi/esempio1_output.txt` + `esempi/esempio1_grafico.png`
- `esempi/esempio2_output.txt` + `esempi/esempio2_grafico.png`

---

## Step 6 — `README.txt` e Consegna Finale su Moodle (15 min)

1. Scrivi **`README.txt`** nella root con queste 4 sezioni brevi e chiare:
   - **Contributi del gruppo** (chi ha scritto quali file: Tu, Lorenzo, Denis).
   - **Scelte di progettazione** (composizione `Point2D` dentro `Point3D`, niente ereditarietà non necessaria, griglia lineare `std::vector<Point3D>`, gradiente centrato con `h = 1e-5`, standard C++11 e `-O2`).
   - **Dipendenze** (come inserire `extern/include/exprtk.hpp` e che OpenGL/GLFW3 sono presenti sulla VM Ubuntu 24.04).
   - **Compilazione ed esecuzione:**
     ```bash
     cmake -B build
     cmake --build build
     ./build/gradient_descent
     ```
2. **Pulizia prima di zippare:** assicurati che nella cartella da consegnare **non ci siano** `build/`, eseguibili o `.git/`.
3. Crea l'archivio `.zip`, caricalo su Moodle, **riscaricalo in una cartella nuova**, lancia `cmake -B build && cmake --build build` ed eseguilo un'ultima volta sulla VM.