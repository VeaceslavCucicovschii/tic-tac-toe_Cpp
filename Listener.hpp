/**
 * @file Listener.hpp
 * @brief Clasa Listener - citirea mutarilor de la jucator.
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef LISTENER_HPP
#define LISTENER_HPP

/**
 * @brief Citeste mutarile jucatorilor de la intrarea standard (std::cin).
 */
class Listener
{
public:
    /**
     * @brief Citeste o linie de forma "rand coloana" (numerotare de la 1).
     *
     * Valorile returnate sunt convertite la numerotarea de la 0 folosita de
     * GameEngine. Daca linia nu contine doua numere, row si col devin -1
     * (mutare invalida), iar functia tot returneaza true.
     *
     * @param[out] row Randul citit (de la 0).
     * @param[out] col Coloana citita (de la 0).
     * @return false daca nu mai exista date de citit, altfel true.
     */
    static bool getMove(int &row, int &col);
};

#endif
