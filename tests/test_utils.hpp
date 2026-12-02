/**
 * @file test_utils.hpp
 * @brief Mini-framework de testare (fara biblioteci externe).
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef TEST_UTILS_HPP
#define TEST_UTILS_HPP

#include <iostream>

/// Numarul total de verificari efectuate.
inline int &testsRun() { static int n = 0; return n; }
/// Numarul de verificari esuate.
inline int &testsFailed() { static int n = 0; return n; }

/// Verifica o conditie; daca e falsa, afiseaza fisierul si linia.
#define CHECK(cond)                                                         \
    do                                                                      \
    {                                                                       \
        testsRun()++;                                                       \
        if (!(cond))                                                        \
        {                                                                   \
            testsFailed()++;                                                \
            std::cout << "  ESUAT: " << #cond << "  (" << __FILE__ << ":"   \
                      << __LINE__ << ")\n";                                 \
        }                                                                   \
    } while (0)

#endif
