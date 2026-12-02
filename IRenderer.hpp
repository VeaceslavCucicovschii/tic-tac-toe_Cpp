/**
 * @file IRenderer.hpp
 * @brief Interfata IRenderer - contractul pentru afisarea jocului.
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef IRENDERER_HPP
#define IRENDERER_HPP

#include <vector>
#include "GameEngine.hpp"

/**
 * @brief Clasa abstracta care descrie tot ce poate afisa jocul.
 *
 * Permite inlocuirea modului de afisare (consola, grafic etc.) fara
 * modificarea restului programului.
 */
class IRenderer
{
public:
    /** @brief Destructor virtual, pentru stergerea corecta prin pointer la baza. */
    virtual ~IRenderer() {}

    /**
     * @brief Afiseaza tabla de joc.
     * @param engine Jocul a carui tabla se afiseaza.
     */
    virtual void drawBoard(const GameEngine &engine) = 0;

    /** @brief Afiseaza mesajul de bun venit si instructiunile. */
    virtual void drawWelcome() = 0;

    /**
     * @brief Anunta al cui este randul.
     * @param player Jucatorul curent ('X' sau 'O').
     */
    virtual void drawTurn(char player) = 0;

    /** @brief Afiseaza mesajul pentru o mutare invalida. */
    virtual void drawInvalidMove() = 0;

    /**
     * @brief Afiseaza rezultatul final.
     * @param winner 'X' sau 'O' pentru castigator, ' ' pentru egalitate.
     */
    virtual void drawResult(char winner) = 0;

    /**
     * @brief Afiseaza lista de mutari.
     * @param moves Mutarile de afisat.
     */
    virtual void drawMoves(const std::vector<Move> &moves) = 0;
};

#endif
