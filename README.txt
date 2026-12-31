================================================================================
PROGETTO FINALE - LABORATORIO DI PROGRAMMAZIONE
Discesa del gradiente con parsing dinamico (ExprTk) e grafica 3D (OpenGL/GLFW)
================================================================================

1. GRUPPO E SUDDIVISIONE DEI COMPITI
--------------------------------------------------------------------------------
- Francesco Duluta
  * include/Point2D.h, src/Point2D.cpp
  * include/Point3D.h, src/Point3D.cpp
  * include/Types.h, src/Types.cpp
  * src/main.cpp
  * Strutture dati geometriche e di configurazione (Point2D, Point3D, Domain2D,
    GDConfig, GDResult), lettura e validazione dell'input da terminale, gestione
    delle eccezioni e coordinamento generale del programma.

- Lorenzo Logori
  * include/ExprFunction.h, src/ExprFunction.cpp
  * include/GradientDescent.h, src/GradientDescent.cpp
  * Integrazione della libreria ExprTk tramite pattern Pimpl, valutazione della
    funzione f(x, y), calcolo numerico del gradiente con differenze finite
    centrate (h = 1e-5) e implementazione dell'algoritmo di discesa del
    gradiente con controlli su convergenza, numero massimo di iterazioni e
    valori non finiti (NaN/Inf).

- Denis Ghimici
  * include/Renderer.h, src/Renderer.cpp
  * Campionamento della griglia 3D nel dominio di visualizzazione, normalizzazione
    nel cubo [-1, 1]^3, rendering OpenGL 2.1/GLFW della superficie con sfumatura
    cromatica e reticolato, disegno degli assi XYZ e della traiettoria con
    troncamento automatico al bordo del dominio e marker di partenza/arrivo.


2. STRUTTURA DEL PROGETTO
--------------------------------------------------------------------------------
.
|-- CMakeLists.txt
|-- README.txt
|-- extern/
|   `-- include/
|       `-- exprtk.hpp
|-- include/
|   |-- ExprFunction.h
|   |-- GradientDescent.h
|   |-- Point2D.h
|   |-- Point3D.h
|   |-- Renderer.h
|   `-- Types.h
|-- src/
|   |-- ExprFunction.cpp
|   |-- GradientDescent.cpp
|   |-- Point2D.cpp
|   |-- Point3D.cpp
|   |-- Renderer.cpp
|   |-- Types.cpp
|   `-- main.cpp
`-- esempi/
    |-- esempio1_output.txt
    |-- esempio1_grafico.png
    |-- esempio2_output.txt
    `-- esempio2_grafico.png


3. SCELTE DI PROGETTAZIONE
--------------------------------------------------------------------------------
- Standard C++11 puro (CMAKE_CXX_EXTENSIONS OFF) e ottimizzazione -O2 di
  default tramite CMakeLists.txt, con warning -Wall -Wextra attivi solo sul
  codice del progetto (extern/include e' inclusa come directory SYSTEM).
- Pattern Pimpl in ExprFunction: l'header pesante exprtk.hpp e' incluso
  unicamente in src/ExprFunction.cpp, riducendo i tempi di compilazione degli
  altri moduli ed evitando copie accidentali di symbol_table/expression
  (costruttore di copia e assegnamento disabilitati).
- Gradiente numerico centrato con passo h = 1e-5; se uno qualsiasi dei 4
  campioni attorno al punto corrente non e' valido o produce NaN/Inf, il
  calcolo si arresta in modo sicuro.
- Separazione tra calcolo e visualizzazione: l'algoritmo di discesa del
  gradiente continua anche se la traiettoria esce dal dominio di
  visualizzazione; e' il modulo Renderer a troncare il disegno sul bordo e a
  stampare l'avviso su terminale una sola volta prima del ciclo grafico.
- Gestione sicura della memoria: nessuna allocazione manuale scoperta (uso di
  std::vector e std::unique_ptr), ciclo di vita della finestra GLFW confinato
  interamente dentro Renderer::show().
- OpenGL 2.1 puro senza dipendenza da GLU (proiezione ortografica con glOrtho
  e vista 3D preimpostata tramite glRotatef).


4. DIPENDENZE, COMPILAZIONE ED ESECUZIONE (VM UBUNTU 24.04)
--------------------------------------------------------------------------------
Dipendenze richieste (gia' presenti nella VM Ubuntu 24.04 del corso):
- g++ con supporto C++11
- CMake (>= 3.16)
- OpenGL (OpenGL::GL) e GLFW3 (>= 3.3)
- ExprTk (gia' incluso in extern/include/exprtk.hpp)

Compilazione dalla directory principale del progetto:
    cmake -B build
    cmake --build build

(Nota: la prima compilazione di src/ExprFunction.cpp puo' richiedere alcuni
secondi a causa dei template di exprtk.hpp con ottimizzazione -O2.)

Esecuzione:
    ./build/gradient_descent

Il programma chiede in ordine da standard input:
  1. Espressione f(x,y) (sintassi ExprTk, variabili x e y)
  2. Coordinata iniziale x
  3. Coordinata iniziale y
  4. Larghezza del passo (step size > 0)
  5. Tolleranza del gradiente (grad_tol >= 0)
  6. Numero massimo di aggiornamenti (max_iters > 0)
  7. Estremi del dominio di visualizzazione: x_min, x_max, y_min, y_max
     (con x_min < x_max e y_min < y_max)

Per chiudere la finestra grafica premere ESC oppure il pulsante di chiusura.


5. LEGENDA DEL GRAFICO 3D
--------------------------------------------------------------------------------
- Superficie: gradiente cromatico da blu scuro (z_min) ad azzurro chiaro (z_max)
  con reticolato di riferimento.
- Assi cartesiani (da (-1,-1,-1) nello spazio normalizzato):
  * Rosso : asse X
  * Verde : asse Y
  * Blu   : asse Z
- Traiettoria: linea spezzata arancione-rossa (GL_LINE_STRIP).
- Marker (GL_POINTS):
  * Verde     : punto di partenza
  * Rosso     : punto di arrivo (entro il dominio)
  * Arancione : ultimo punto visibile (quando la traiettoria esce dal dominio)


6. ESEMPI DI ESECUZIONE INCLUSI
--------------------------------------------------------------------------------
- Esempio 1 (esempi/esempio1_output.txt, esempi/esempio1_grafico.png)
  Caso di riferimento della consegna: f(x,y) = x^2 + y^2, partenza (1.7, -1.45),
  passo 0.18, soglia 0.01, max 50 iterazioni, dominio [-2, 2] x [-2, 2].
  Converge in 14 iterazioni verso l'origine (0, 0).

- Esempio 2 (esempi/esempio2_output.txt, esempi/esempio2_grafico.png)
  Funzione trigonometrica: f(x,y) = sin(x) + cos(x), partenza (1.2, 0.6),
  passo 0.35, soglia 0.01, max 50 iterazioni, dominio [-3.5, 3.5] x [-3.5, 3.5].
  Converge in 13 iterazioni al minimo x = 5*pi/4 (~3.922, f = -1.4142),
  mostrando l'avviso di uscita dal dominio e il marker arancione sul bordo.