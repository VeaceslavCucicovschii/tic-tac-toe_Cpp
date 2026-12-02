/**
 * @file test_Move.cpp
 * @brief Teste pentru structura Move.
 */
#include <algorithm>
#include <sstream>
#include <vector>
#include "../Move.hpp"
#include "test_utils.hpp"

static Move make(char p, int r, int c)
{
    Move m;
    m.player = p;
    m.row = r;
    m.col = c;
    return m;
}

static void testDefaults()
{
    Move m;
    CHECK(m.player == ' ');
    CHECK(m.row == 0);
    CHECK(m.col == 0);
}

static void testLessThan()
{
    CHECK(make('X', 0, 2) < make('X', 1, 0));  // rand mai mic
    CHECK(make('X', 1, 0) < make('X', 1, 1));  // acelasi rand, coloana mai mica
    CHECK(!(make('X', 1, 1) < make('X', 1, 1)));
    CHECK(!(make('X', 2, 0) < make('X', 1, 2)));
    // jucatorul nu conteaza
    CHECK(!(make('X', 1, 1) < make('O', 1, 1)));
    CHECK(!(make('O', 1, 1) < make('X', 1, 1)));
}

static void testSort()
{
    std::vector<Move> v = {make('X', 2, 2), make('O', 0, 1), make('X', 0, 0), make('O', 1, 2)};
    std::sort(v.begin(), v.end());
    CHECK(v[0].row == 0 && v[0].col == 0);
    CHECK(v[1].row == 0 && v[1].col == 1);
    CHECK(v[2].row == 1 && v[2].col == 2);
    CHECK(v[3].row == 2 && v[3].col == 2);
}

static void testOutput()
{
    std::ostringstream out;
    out << make('X', 0, 1);
    CHECK(out.str() == "X (1,2)");

    std::ostringstream out2;
    out2 << make('O', 2, 2);
    CHECK(out2.str() == "O (3,3)");
}

void runMoveTests()
{
    std::cout << "[Move]\n";
    testDefaults();
    testLessThan();
    testSort();
    testOutput();
}
