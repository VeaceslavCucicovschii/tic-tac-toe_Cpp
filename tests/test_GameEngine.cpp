/**
 * @file test_GameEngine.cpp
 * @brief Teste pentru clasa GameEngine.
 */
#include <sstream>
#include "../GameEngine.hpp"
#include "test_utils.hpp"

static void testInitialState()
{
    GameEngine g;
    CHECK(g.getCurrentPlayer() == 'X');
    CHECK(g.checkWinner() == ' ');
    CHECK(!g.isBoardFull());
    CHECK(!g.isGameOver());
    CHECK(g.getHistory().empty());
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            CHECK(g.getCell(r, c) == ' ');
}

static void testConstructorWithPlayer()
{
    GameEngine g('O');
    CHECK(g.getCurrentPlayer() == 'O');
    CHECK(g.makeMove(1, 1));
    CHECK(g.getCell(1, 1) == 'O');
    CHECK(g.getCurrentPlayer() == 'X');
}

static void testIsValidMove()
{
    GameEngine g;
    CHECK(g.isValidMove(0, 0));
    CHECK(g.isValidMove(2, 2));
    CHECK(!g.isValidMove(-1, 0));
    CHECK(!g.isValidMove(0, -1));
    CHECK(!g.isValidMove(3, 0));
    CHECK(!g.isValidMove(0, 3));
    g.makeMove(1, 1);
    CHECK(!g.isValidMove(1, 1)); // ocupata
}

static void testMakeMove()
{
    GameEngine g;
    CHECK(g.makeMove(0, 0));
    CHECK(g.getCell(0, 0) == 'X');
    CHECK(g.getCurrentPlayer() == 'O');
    CHECK(g.makeMove(1, 1));
    CHECK(g.getCell(1, 1) == 'O');
    CHECK(g.getCurrentPlayer() == 'X');

    // mutari invalide: nu schimba nimic
    CHECK(!g.makeMove(0, 0));
    CHECK(!g.makeMove(5, 5));
    CHECK(g.getCurrentPlayer() == 'X');
    CHECK(g.getHistory().size() == 2);
}

static void testHistory()
{
    GameEngine g;
    g.makeMove(0, 2);
    g.makeMove(2, 1);
    const std::vector<Move> &h = g.getHistory();
    CHECK(h.size() == 2);
    CHECK(h[0].player == 'X' && h[0].row == 0 && h[0].col == 2);
    CHECK(h[1].player == 'O' && h[1].row == 2 && h[1].col == 1);
}

static void testWinRow()
{
    GameEngine g;
    g.makeMove(0, 0); // X
    g.makeMove(1, 0); // O
    g.makeMove(0, 1); // X
    g.makeMove(1, 1); // O
    CHECK(g.checkWinner() == ' ');
    g.makeMove(0, 2); // X castiga
    CHECK(g.checkWinner() == 'X');
    CHECK(g.isGameOver());
    CHECK(!g.isBoardFull());
}

static void testWinColumn()
{
    GameEngine g;
    g.makeMove(0, 0); // X
    g.makeMove(0, 1); // O
    g.makeMove(1, 0); // X
    g.makeMove(1, 1); // O
    g.makeMove(2, 2); // X
    g.makeMove(2, 1); // O castiga pe coloana 1
    CHECK(g.checkWinner() == 'O');
    CHECK(g.isGameOver());
}

static void testWinDiagonals()
{
    GameEngine g;
    g.makeMove(0, 0); // X
    g.makeMove(0, 1); // O
    g.makeMove(1, 1); // X
    g.makeMove(0, 2); // O
    g.makeMove(2, 2); // X castiga pe diagonala principala
    CHECK(g.checkWinner() == 'X');

    GameEngine h;
    h.makeMove(0, 2); // X
    h.makeMove(0, 0); // O
    h.makeMove(1, 1); // X
    h.makeMove(0, 1); // O
    h.makeMove(2, 0); // X castiga pe diagonala secundara
    CHECK(h.checkWinner() == 'X');
}

static void testDraw()
{
    GameEngine g;
    // X O X
    // X O O
    // O X X
    int moves[9][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 0}, {2, 2}};
    for (int i = 0; i < 9; i++)
        CHECK(g.makeMove(moves[i][0], moves[i][1]));
    CHECK(g.isBoardFull());
    CHECK(g.checkWinner() == ' ');
    CHECK(g.isGameOver());
    CHECK(g.getHistory().size() == 9);
}

static void testNoMovesAfterGameOver()
{
    GameEngine g;
    g.makeMove(0, 0);
    g.makeMove(1, 0);
    g.makeMove(0, 1);
    g.makeMove(1, 1);
    g.makeMove(0, 2); // X castiga
    CHECK(g.isGameOver());
    CHECK(!g.makeMove(2, 2));
    CHECK(g.getCell(2, 2) == ' ');
    CHECK(g.getHistory().size() == 5);
    CHECK(g.getCurrentPlayer() == 'X'); // jucatorul nu se schimba dupa final
}

static void testReset()
{
    GameEngine g;
    g.makeMove(0, 0);
    g.makeMove(1, 1);
    g.reset();
    CHECK(g == GameEngine());
    CHECK(g.getHistory().empty());
    CHECK(g.getCurrentPlayer() == 'X');
    CHECK(g.getCell(0, 0) == ' ');
}

static void testCopy()
{
    GameEngine a;
    a.makeMove(0, 0);
    a.makeMove(2, 2);

    GameEngine b(a); // constructor de copiere
    CHECK(a == b);
    CHECK(b.getHistory().size() == 2);

    GameEngine c;
    c = a; // atribuire
    CHECK(a == c);
    CHECK(c.getHistory().size() == 2);

    // copiile sunt independente
    b.makeMove(1, 1);
    CHECK(!(a == b));
    CHECK(a.getCell(1, 1) == ' ');
    CHECK(a.getHistory().size() == 2);
}

static void testEquality()
{
    GameEngine a, b;
    CHECK(a == b);
    a.makeMove(0, 0);
    CHECK(!(a == b));
    b.makeMove(0, 0);
    CHECK(a == b);
    GameEngine x('X'), o('O');
    CHECK(!(x == o)); // alt jucator curent
}

static void testPrintRead()
{
    GameEngine g;
    g.makeMove(0, 0);
    g.makeMove(1, 1);

    std::ostringstream out;
    out << g;
    CHECK(out.str() == "X . . . O . . . . X");

    std::istringstream in(out.str());
    GameEngine copy;
    in >> copy;
    CHECK(copy == g);
    CHECK(copy.getCell(0, 0) == 'X');
    CHECK(copy.getCell(1, 1) == 'O');
    CHECK(copy.getCell(2, 2) == ' ');
    CHECK(copy.getHistory().empty()); // istoricul nu face parte din format
}

void runGameEngineTests()
{
    std::cout << "[GameEngine]\n";
    testInitialState();
    testConstructorWithPlayer();
    testIsValidMove();
    testMakeMove();
    testHistory();
    testWinRow();
    testWinColumn();
    testWinDiagonals();
    testDraw();
    testNoMovesAfterGameOver();
    testReset();
    testCopy();
    testEquality();
    testPrintRead();
}
