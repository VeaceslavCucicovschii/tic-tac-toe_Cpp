/**
 * @file GameEngine.hpp
 * @brief Clasa GameEngine - logica jocului Tic Tac Toe.
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef GAME_ENGINE_HPP
#define GAME_ENGINE_HPP

#include <array>
#include <vector>
#include <iostream>
#include "Move.hpp"

/**
 * @brief Logica jocului: tabla 3x3, jucatorul curent si istoricul mutarilor.
 *
 * Clasa nu afiseaza si nu citeste nimic de la utilizator (in afara de
 * print/read); afisarea este in Renderer, iar citirea in Listener.
 * Celulele goale sunt reprezentate prin caracterul ' ' (spatiu).
 */
class GameEngine
{
private:
    std::array<char, 9> board; ///< Tabla 3x3 ca un singur sir de 9 celule.
    char currentPlayer;        ///< Jucatorul care urmeaza ('X' sau 'O').
    std::vector<Move> history; ///< Mutarile jucate, in ordine cronologica.

    /**
     * @brief Copiaza tot continutul lui @p other in acest obiect.
     * @param other Obiectul sursa.
     */
    void copyFrom(const GameEngine &other);

public:
    /** @brief Creeaza un joc nou: tabla goala, incepe 'X'. */
    GameEngine();

    /**
     * @brief Creeaza un joc nou cu primul jucator ales.
     * @param player Jucatorul care incepe ('X' sau 'O').
     */
    GameEngine(char player);

    /**
     * @brief Constructor de copiere.
     * @param other Jocul de copiat (tabla, jucator, istoric).
     */
    GameEngine(const GameEngine &other);

    /**
     * @brief Operator de atribuire (copiaza tabla, jucatorul si istoricul).
     * @param other Jocul de copiat.
     * @return Referinta la acest obiect.
     */
    GameEngine &operator=(const GameEngine &other);

    /**
     * @brief Compara doua jocuri.
     *
     * Sunt egale daca au aceeasi tabla si acelasi jucator curent.
     * Istoricul mutarilor nu se compara.
     *
     * @param other Jocul cu care se compara.
     * @return true daca jocurile sunt egale.
     */
    bool operator==(const GameEngine &other) const;

    /** @brief Readuce jocul la starea initiala (tabla goala, incepe 'X'). */
    void reset();

    /**
     * @brief Intoarce continutul unei celule.
     * @param row Randul (0-2).
     * @param col Coloana (0-2).
     * @return 'X', 'O' sau ' ' daca celula este libera.
     * @warning Nu verifica limitele; @p row si @p col trebuie sa fie in 0-2.
     */
    char getCell(int row, int col) const;

    /** @brief Intoarce jucatorul care urmeaza sa mute ('X' sau 'O'). */
    char getCurrentPlayer() const;

    /**
     * @brief Verifica daca o mutare este permisa.
     * @param row Randul (0-2).
     * @param col Coloana (0-2).
     * @return true daca pozitia este pe tabla si celula este libera.
     */
    bool isValidMove(int row, int col) const;

    /**
     * @brief Jucatorul curent muta la pozitia data.
     *
     * Daca mutarea reuseste, este adaugata in istoric, iar randul trece la
     * celalalt jucator (doar daca jocul nu s-a terminat).
     *
     * @param row Randul (0-2).
     * @param col Coloana (0-2).
     * @return true daca mutarea a fost facuta; false daca jocul e terminat
     *         sau mutarea este invalida.
     */
    bool makeMove(int row, int col);

    /**
     * @brief Cauta un castigator.
     * @return 'X' sau 'O' daca exista o linie completa, altfel ' '.
     */
    char checkWinner() const;

    /** @brief Verifica daca toate cele 9 celule sunt ocupate. */
    bool isBoardFull() const;

    /** @brief Verifica daca jocul s-a terminat (castigator sau tabla plina). */
    bool isGameOver() const;

    /**
     * @brief Intoarce istoricul mutarilor.
     * @return Referinta constanta la vector, in ordinea in care s-au jucat.
     */
    const std::vector<Move> &getHistory() const;

    /**
     * @brief Scrie jocul in flux: 9 celule (X, O sau '.') si jucatorul curent.
     * @param out Fluxul de iesire.
     */
    void print(std::ostream &out) const;

    /**
     * @brief Citeste jocul din formatul scris de print().
     *
     * Istoricul mutarilor se goleste (el nu face parte din format).
     *
     * @param in Fluxul de intrare.
     */
    void read(std::istream &in);
};

/**
 * @brief Scrie un joc intr-un flux de iesire (apeleaza GameEngine::print).
 * @param out  Fluxul de iesire.
 * @param game Jocul de scris.
 * @return Fluxul @p out.
 */
inline std::ostream &operator<<(std::ostream &out, const GameEngine &game)
{
    game.print(out);
    return out;
}

/**
 * @brief Citeste un joc dintr-un flux de intrare (apeleaza GameEngine::read).
 * @param in   Fluxul de intrare.
 * @param game Jocul in care se citeste.
 * @return Fluxul @p in.
 */
inline std::istream &operator>>(std::istream &in, GameEngine &game)
{
    game.read(in);
    return in;
}

#endif
