/**
 * @file Renderer.hpp
 * @brief Clasa Renderer - afisarea jocului in consola.
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "IRenderer.hpp"

/**
 * @brief Implementarea IRenderer care scrie in consola (std::cout).
 */
class Renderer : public IRenderer
{
public:
    /** @brief Deseneaza tabla 3x3 cu separatori. @param engine Jocul de afisat. */
    void drawBoard(const GameEngine &engine);

    /** @brief Afiseaza titlul si formatul mutarilor ("rand coloana"). */
    void drawWelcome();

    /** @brief Afiseaza "Joaca X: " fara trecere la rand nou. @param player Jucatorul curent. */
    void drawTurn(char player);

    /** @brief Afiseaza "Mutare invalida!". */
    void drawInvalidMove();

    /**
     * @brief Afiseaza castigatorul sau egalitatea.
     * @param winner 'X' sau 'O'; ' ' inseamna egalitate.
     */
    void drawResult(char winner);

    /** @brief Afiseaza mutarile, in ordinea primita. @param moves Lista de mutari. */
    void drawMoves(const std::vector<Move> &moves);
};

#endif
