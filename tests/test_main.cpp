/**
 * @file test_main.cpp
 * @brief Punctul de intrare pentru teste: ruleaza toate si raporteaza rezultatul.
 */
#include <iostream>
#include "test_utils.hpp"

void runMoveTests();
void runGameEngineTests();

int main()
{
    runMoveTests();
    runGameEngineTests();

    std::cout << "\nVerificari: " << testsRun() << ", esuate: " << testsFailed() << "\n";
    if (testsFailed() == 0)
    {
        std::cout << "TOATE TESTELE AU TRECUT.\n";
        return 0;
    }
    return 1;
}
