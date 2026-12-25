# Piano Operativo Procedurale — Progetto Finale (Discesa del Gradiente)

**Gruppo:** Tu, Lorenzo, Denis  
**Standard obbligatori del corso:**
* Compilatore `g++`, standard **C++11** puro (`-std=c++11`), ottimizzazione **`-O2`**, build via **CMake** su Ubuntu 24.04.
* **Estensioni header:** tutti i vostri header **senza template** devono essere **`.h`** (con include guard `#ifndef ... / #define ... / #endif`). L'unico `.hpp` è `extern/include/exprtk.hpp` (libreria esterna a header singolo).
* **Intestazione obbligatoria:** in cima a **ogni file** `.h` e `.cpp` scrivere in un commento il **nome dell'autore**.
* **Memoria e stile:** nessuna allocazione dinamica manuale (`new`/`delete`), niente ereditarietà non necessaria, usare `std::vector` e controlli rigorosi sugli indici e sull'input.

---

## Fase 0: Setup Iniziale (30 min — Tu come Lead, tutti sincronizzati)

1. **Crea un nuovo repository GitHub** (es. `SpadellataAllaNorma-Final`).
2. **Test preliminare VM:** ognuno compila ed esegue `EsempioOpenGL.zip` sulla VM Ubuntu 24.04 (`Esc` per chiudere la finestra).
3. **Inserisci `extern/include/exprtk.hpp`** scaricato da `https://github.com/ArashPartow/exprtk`.
4. **Inserisci `CMakeLists.txt` e `.gitignore`** nella root del repo (già pronti).
5. **Crea i branch Git:**
   * `main` (sempre compilabile)
   * `feature/math-exprtk` (**Lorenzo**)
   * `feature/opengl-ui` (**Denis**)
   * `feature/cli-integration` (**Tu**)

---

## Struttura Esatta dei File

```text
progetto_finale/
├── CMakeLists.txt
├── .gitignore
├── README.txt
├── extern/
│   └── include/
│       └── exprtk.hpp              # Libreria esterna (NON rinominare)
├── include/
│   ├── Point2D.h                   # struct Point2D (invariata dal progetto intermedio)
│   ├── Point3D.h                   # struct Point3D (composizione con Point2D)
│   ├── Types.h                     # struct Domain2D, GDConfig, GDResult
│   ├── ExprFunction.h              # class ExprFunction (wrapper ExprTk + gradiente)
│   ├── GradientDescent.h           # class GradientDescent (algoritmo discesa)
│   └── Renderer.h                  # class Renderer (finestra OpenGL/GLFW + mesh + traiettoria)
├── src/
│   ├── main.cpp                    # Parsing input, orchestrazione, gestione eccezioni
│   ├── Point2D.cpp                 # Implementazione operatori Point2D (se non inline)
│   ├── ExprFunction.cpp            # UNICO file che fa #include "exprtk.hpp"
│   ├── GradientDescent.cpp         # Loop di ottimizzazione e stampa output su terminale
│   └── Renderer.cpp                # Campionamento griglia, mesh GL_TRIANGLES, GL_LINE_STRIP, GL_POINTS
└── esempi/
    ├── esempio1_output.txt
    ├── esempio1_grafico.png
    ├── esempio2_output.txt
    └── esempio2_grafico.png
```

---

## Mappa Completa di `struct` e `class` (Contratto tra i Moduli)

**Regola d'oro:** usate `struct` per contenitori di dati semplici, `class` quando c'è stato interno/logica da proteggere. **Niente ereditarietà** (non serve per una sola funzione dinamica e evita penalizzazioni in griglia).

### `struct` (dati puri)

1. **`Point2D`** (`include/Point2D.h`) — *identica al progetto intermedio*
   * Campi: `double x; double y;`
   * Operatori/metodi: costruttori, `+`, `-`, `*` (scalare), `norm()`.
2. **`Point3D`** (`include/Point3D.h`) — *composizione con `Point2D`*
   * Campi: `Point2D xy; double z; bool valid;`
   * Costruttore di default (`valid = false`) e `Point3D(const Point2D& p, double z_val, bool is_valid = true)`.
3. **`Domain2D`** (`include/Types.h`)
   * Campi: `double x_min, x_max, y_min, y_max;`
   * Metodo helper inline: `bool contains(const Point2D& p) const`.
4. **`GDConfig`** (`include/Types.h`)
   * Campi:
     * `std::string expression;`
     * `Point2D start;`
     * `double step_size;`
     * `double grad_tol;`
     * `int max_iters;`
     * `Domain2D domain;`
5. **`GDResult`** (`include/Types.h`)
   * Campi:
     * `std::vector<Point3D> trajectory;` (tutti i punti visitati, inclusi partenza e arrivo)
     * `bool converged;` (`true` se norma gradiente `< grad_tol`)
     * `bool stopped_invalid;` (`true` se durante la discesa `f` o il gradiente è diventato `NaN`/`Inf`)
     * `int iterations;`

### `class` (logica e incapsulamento)

1. **`ExprFunction`** (`include/ExprFunction.h` + `src/ExprFunction.cpp`)
   * **Membri privati:** usa il pattern **Pimpl** (oppure un puntatore `struct Impl;` / include `exprtk.hpp` solo nel `.cpp`) *oppure* include `exprtk.hpp` direttamente se preferite semplicità — **consiglio:** in questo progetto va benissimo dichiarare i membri ExprTk usando solo un forward-declare o includere `exprtk.hpp` solo in `ExprFunction.cpp` con `std::unique_ptr<Impl>` se siete comodi con C++11, **altrimenti** includere `exprtk.hpp` in `ExprFunction.h` e includere `ExprFunction.h` solo in `ExprFunction.cpp`, `GradientDescent.cpp`, `Renderer.cpp` e `main.cpp` (evitate di metterlo in `Types.h`).
   * **Metodi pubblici:**
     * `bool compile(const std::string& expr_str, std::string& error_msg);`
     * `bool evaluate(double x, double y, double& out_z) const;` *(nota: usare `mutable double x_, y_;` per tenere `evaluate` `const`)*
     * `bool gradient(const Point2D& p, Point2D& out_grad, double h = 1e-5) const;` *(rapporto incrementale centrato)*
2. **`GradientDescent`** (`include/GradientDescent.h` + `src/GradientDescent.cpp`)
   * **Metodi pubblici:**
     * `GDResult run(const ExprFunction& func, const GDConfig& cfg) const;`
     * Stampa su `std::cout` nel formato esatto del progetto intermedio (cap. 3).
3. **`Renderer`** (`include/Renderer.h` + `src/Renderer.cpp`)
   * **Metodi pubblici:**
     * `bool show(const ExprFunction& func, const Domain2D& domain, const GDResult& result, int nx = 60, int ny = 60);`
   * **Metodi privati:**
     * Campionamento griglia in `std::vector<Point3D>` **lineare** di dimensione `nx * ny` (accesso `grid[i * nx + j]`).
     * `drawSurface(...)` con `GL_TRIANGLES` (triangoli `A-B-C` e `B-D-C`).
     * `drawTrajectory(...)` con `GL_LINE_STRIP` + `GL_POINTS` per partenza e arrivo.
     * `drawAxes(...)` (opzionale, con `GL_LINES`).

---

## Tutte le Eccezioni, Errori e Casi Limite da Controllare

Controllate ogni voce della griglia di valutazione:

### 1. Input da terminale (`src/main.cpp`)
* [ ] Espressione matematica vuota o composta solo da spazi.
* [ ] Input numerico non valido (`std::cin.fail()`, caratteri al posto di numeri, `NaN` o `Inf` passati come parametri).
* [ ] `step_size <= 0.0` (non valido).
* [ ] `grad_tol < 0.0` (non valido).
* [ ] `max_iters <= 0` (non valido).
* [ ] `x_min >= x_max` oppure `y_min >= y_max` (dominio degenere o invertito).
* [ ] Numero di argomenti errato se leggete da `argv`.

### 2. Parsing e valutazione ExprTk (`ExprFunction`)
* [ ] Espressione sintatticamente errata (es. `x^2 + * y`, parentesi non chiuse, variabili sconosciute diverse da `x` e `y`): `parser_.compile(...)` ritorna `false` → stampare `parser_.error()` ed uscire con `return 1` senza crash.
* [ ] Divisione per zero (`1/(x^2 + y^2)` in `(0, 0)`), logaritmo di numero negativo (`log(x)` per `x <= 0`), radice di numero negativo (`sqrt(x)` per `x < 0`), overflow esponenziale (`exp(1000)`): verificare **sempre** `std::isfinite(val)` dopo `expression_.value()`.
* [ ] Nel calcolo del gradiente centrato (`h = 1e-5`), se **anche solo una** delle 4 valutazioni `(x±h, y)` e `(x, y±h)` non è finita, `gradient(...)` deve restituire `false` e fermare l'algoritmo in sicurezza.

### 3. Algoritmo (`GradientDescent`)
* [ ] Punto iniziale già stazionario (es. `(0, 0)` su `x^2 + y^2`): `trajectory` ha comunque il punto iniziale (size >= 1) e l'algoritmo si ferma subito a 0 iterazioni.
* [ ] Raggiungimento di `max_iters` senza convergenza: non è un errore, va segnalato chiaramente su terminale.
* [ ] Punto iniziale fuori dal dominio `[x_min, x_max] × [y_min, y_max]`: l'algoritmo può partire lo stesso, ma `Renderer` deve avvisare che il percorso è visibile solo in parte (o per nulla).

### 4. Rendering OpenGL (`Renderer`)
* [ ] **Celle/triangoli invalidi:** omettere ogni triangolo `(A, B, C)` o `(B, D, C)` se **almeno uno** dei 3 vertici ha `valid == false` (o `!std::isfinite(v.z)`).
* [ ] **Traiettoria vuota o di 1 solo punto:** non fare accessi fuori indice (`trajectory.front()` / `trajectory.back()` solo se `!trajectory.empty()`).
* [ ] **Traiettoria che esce dal dominio:** interrompere la `GL_LINE_STRIP` appena un punto esce da `[x_min, x_max] × [y_min, y_max]` e **stampare su terminale** che *"il percorso è visibile solo in parte"*.
* [ ] **Superficie piatta (`z_max == z_min`):** evitare divisioni per zero quando si normalizza il colore in base a `z` (es. se `z_max - z_min < 1e-12`, usare un colore costante).
* [ ] **Fallimento inizializzazione GLFW / creazione finestra:** controllare il valore di ritorno di `glfwInit()` e `window == nullptr`; chiamare sempre `glfwTerminate()` prima di uscire.
* [ ] **Bounds della griglia:** con `nx` colonne e `ny` righe, cicli `i` da `0` a `ny - 2` e `j` da `0` a `nx - 2`; controllare che `nx >= 2` e `ny >= 2`.

### 5. Gestione eccezioni globale in `main.cpp`
Avvolgere il corpo principale del `main` in un blocco:
```cpp
try {
    // parsing, compile, run, show
} catch (const std::exception& e) {
    std::cerr << "Errore: " << e.what() << std::endl;
    return 1;
} catch (...) {
    std::cerr << "Errore imprevisto durante l'esecuzione." << std::endl;
    return 1;
}
```
Questo garantisce che nessun errore imprevisto termini con un abort/core dump non gestito.

---

## Suddivisione del Lavoro in Parallelo

### 1. **LORENZO** — Branch `feature/math-exprtk`
**File:** `include/ExprFunction.h`, `src/ExprFunction.cpp`, `include/GradientDescent.h`, `src/GradientDescent.cpp`
1. Implementa `ExprFunction` con `symbol_table_`, `expression_`, `parser_`, `evaluate()` con `std::isfinite`, e `gradient()` centrato (`h = 1e-5`).
2. Implementa `GradientDescent::run()` salvando ogni punto in `GDResult::trajectory` e stampando l'output come nel progetto intermedio.
3. Verifica tutti i casi matematici limite (divisione per zero, `log(-1)`, espressione invalida, punto stazionario, `max_iters`).

### 2. **DENIS** — Branch `feature/opengl-ui`
**File:** `include/Renderer.h`, `src/Renderer.cpp`
1. Inizializza finestra GLFW + contesto OpenGL (`glEnable(GL_DEPTH_TEST)`, chiusura con `Esc`), partendo da `triangolo.cpp`.
2. Campiona la superficie in `std::vector<Point3D>` lineare (`nx * ny`) e disegna i triangoli validi con `GL_TRIANGLES` e colore basato su `z` (gestendo `z_max == z_min`).
3. Disegna traiettoria con `GL_LINE_STRIP` (interrompendola fuori dominio + messaggio su terminale) e marca partenza/arrivo con `GL_POINTS`.
4. Imposta una vista 3D fissa leggibile (stile Figura 3 della consegna). *Solo se avanza tempo:* rotazione/zoom.

### 3. **TU** — Branch `feature/cli-integration` + `main`
**File:** `include/Point2D.h`, `src/Point2D.cpp`, `include/Point3D.h`, `include/Types.h`, `src/main.cpp`, `CMakeLists.txt`, `README.txt`
1. Copiare `Point2D` invariata e creare `Point3D.h` e `Types.h` per primi, pushando su `main` così Lorenzo e Denis partono subito senza conflitti.
2. Implementare `src/main.cpp` con validazione completa degli input, blocco `try/catch` e orchestrazione dei moduli.
3. Eseguire il merge dei branch di Lorenzo e Denis, risolvere eventuali warning (`-Wall -Wextra`) con `-std=c++11 -O2`.
4. Eseguire la checklist di test, generare i **2 esempi** in `esempi/` (input, output terminale, screenshot finestra), scrivere `README.txt` e fare la prova finale riscaricando lo zip da Moodle.

---

## Checklist Finale Pre-Consegna Moodle

* [ ] Test di riferimento consegna: `x^2 + y^2`, `(1.7, -1.45)`, passo `0.18`, dominio `[-2, 2] x [-2, 2]`, soglia `0.01`, max `50`.
* [ ] Test espressione diversa, punto iniziale stazionario, arresto per `max_iters`, espressione non valida, traiettoria fuori dominio.
* [ ] Ogni file `.h` e `.cpp` ha il commento iniziale con il nome dell'autore.
* [ ] Nessun eseguibile o cartella `build/` nell'archivio zip.
* [ ] Tutti gli header vostri senza template sono `.h` (solo `extern/include/exprtk.hpp` è `.hpp`).
* [ ] Verifica finale: scaricare lo zip da Moodle in una cartella nuova, lanciare `cmake`, compilare ed eseguire sulla **VM Ubuntu 24.04**.