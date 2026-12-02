@echo off
rem Utilizare:
rem   build.cmd         - construieste jocul (tictactoe.exe)
rem   build.cmd test    - construieste si ruleaza testele (tests\run_tests.exe)
rem   build.cmd docs    - genereaza documentatia cu Doxygen (folderul docs\)

if /i "%1"=="docs" goto docs

g++ -Wall -std=c++17 -c GameEngine.cpp -o GameEngine.o
if errorlevel 1 exit /b 1
g++ -Wall -std=c++17 -c Renderer.cpp -o Renderer.o
if errorlevel 1 exit /b 1
g++ -Wall -std=c++17 -c Listener.cpp -o Listener.o
if errorlevel 1 exit /b 1
g++ -Wall -std=c++17 -c main.cpp -o main.o
if errorlevel 1 exit /b 1
g++ GameEngine.o Renderer.o Listener.o main.o -o tictactoe.exe
if errorlevel 1 exit /b 1
echo Build terminat.

if /i "%1"=="test" goto test
exit /b 0

:test
g++ -Wall -std=c++17 tests\test_main.cpp tests\test_Move.cpp tests\test_GameEngine.cpp GameEngine.o -o tests\run_tests.exe
if errorlevel 1 exit /b 1
echo Compilare teste terminata.
tests\run_tests.exe
exit /b %errorlevel%

:docs
doxygen Doxyfile
exit /b %errorlevel%
