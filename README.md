# Tic Tac Toe (C++)

## Descriere

Joc Tic Tac Toe (X și 0) în consolă, pentru doi jucători care mută pe rând de la
aceeași tastatură. Programul afișează tabla, anunță al cui este rândul, verifică
mutările și, la final, afișează rezultatul și lista mutărilor sortate după rând și coloană.

Arhitectura separă responsabilitățile:

- `GameEngine` – logica jocului (tabla, regulile, istoricul);
- `IRenderer` / `Renderer` – afișarea (interfață abstractă și implementarea pentru consolă);
- `Listener` – citirea mutărilor;
- `Move` – o mutare jucată (jucător, rând, coloană).

## Regulile jocului

1. Tabla are 3×3 celule, inițial goale.
2. Jucătorii sunt `X` și `O`; începe întotdeauna `X`, apoi mută alternativ.
3. La fiecare tură, jucătorul curent marchează o celulă **liberă**.
4. Câștigă primul jucător care completează o linie de trei simboluri proprii:
   pe **rând**, pe **coloană** sau pe una dintre cele două **diagonale**.
5. Dacă toate cele 9 celule sunt ocupate și nimeni nu a câștigat, jocul se termină la **egalitate**.
6. O mutare în afara tablei, într-o celulă ocupată sau scrisă greșit este **invalidă**:
   se afișează un mesaj, iar același jucător mută din nou.

### Introducerea mutărilor

O mutare se scrie ca două numere separate prin spațiu: `rând coloană`, numerotate de la 1 la 3.
Exemplu: `2 2` marchează celula din centru.

## Dependențe

| Componentă | Cerință |
|---|---|
| Mediu de dezvoltare | Windows (scriptul de build este `build.cmd`); orice editor, de ex. Visual Studio Code |
| Compilator | `g++` (MinGW-w64 / GCC) cu suport pentru **C++17** |
| Biblioteci terțe | Niciuna – se folosește doar biblioteca standard C++ (`<array>`, `<vector>`, `<algorithm>`, `<memory>`, `<iostream>`, `<sstream>`) |
| Documentație (opțional) | [Doxygen](https://www.doxygen.nl/) |
| Teste | Niciun framework extern; testele folosesc un mini-framework propriu (`tests/test_utils.hpp`) |

## Construirea aplicației

Din folderul proiectului, rulați:

```
.\build.cmd
```

Scriptul compilează fiecare fișier `.cpp` într-un fișier obiect (`.o`), apoi le leagă în
executabilul `tictactoe.exe`. Dacă o compilare eșuează, scriptul se oprește.

### Compilare manuală

```
g++ -Wall -std=c++17 -c GameEngine.cpp -o GameEngine.o
g++ -Wall -std=c++17 -c Renderer.cpp -o Renderer.o
g++ -Wall -std=c++17 -c Listener.cpp -o Listener.o
g++ -Wall -std=c++17 -c main.cpp -o main.o
g++ GameEngine.o Renderer.o Listener.o main.o -o tictactoe.exe
```

## Rulare

```
.\tictactoe.exe
```

## Teste

Testele se află în directorul `tests/` și acoperă clasele care reprezintă date: `Move` și `GameEngine`.

```
.\build.cmd test
```

Comanda construiește jocul, compilează testele în `tests\run_tests.exe` și le rulează.
La final se afișează numărul de verificări efectuate și câte au eșuat; codul de ieșire este `0`
dacă toate au trecut.

| Fișier | Conținut |
|---|---|
| `tests/test_utils.hpp` | Macroul `CHECK` și contoare de rezultate |
| `tests/test_Move.cpp` | Valori implicite, `operator<`, sortare, afișare |
| `tests/test_GameEngine.cpp` | Mutări, victorii (rând, coloană, diagonale), egalitate, copiere, `==`, `print`/`read` |
| `tests/test_main.cpp` | Rulează toate testele |

## Documentația codului

Fișierele antet sunt documentate cu comentarii Doxygen (metainformații, descrierea claselor și a metodelor).
Pentru a genera documentația HTML (în `docs/`, deschideți `docs/html/index.html`):

```
.\build.cmd docs
```

## Fișiere ignorate

Fișierele obiect (`*.o`, `*.obj`), executabilele (`*.exe`) și documentația generată (`docs/`)
sunt create la build și sunt ignorate de git prin `.gitignore`.
