/**
 * @file Move.hpp
 * @brief Structura Move - o mutare jucata in Tic Tac Toe.
 *
 * @project Tic Tac Toe (C++)
 * @author  Nume Prenume
 * @date    2026
 */
#ifndef MOVE_HPP
#define MOVE_HPP

#include <iostream>

/**
 * @brief O mutare jucata: cine a jucat si unde.
 *
 * Coordonatele sunt interne, numerotate de la 0. La afisare
 * (operator<<) se folosesc valori de la 1, ca la jucator.
 */
struct Move
{
    char player = ' '; ///< Jucatorul care a facut mutarea ('X' sau 'O').
    int row = 0;       ///< Randul (0-2).
    int col = 0;       ///< Coloana (0-2).

    /**
     * @brief Comparatie folosita de std::sort.
     *
     * Mutarile se compara dupa rand, apoi dupa coloana.
     * Jucatorul nu este luat in considerare.
     *
     * @param other Mutarea cu care se compara.
     * @return true daca aceasta mutare este inaintea lui @p other.
     */
    bool operator<(const Move &other) const
    {
        if (row != other.row)
        {
            return row < other.row;
        }
        return col < other.col;
    }
};

/**
 * @brief Afiseaza o mutare in format "X (1,2)" (numerotare de la 1).
 *
 * @param out Fluxul de iesire.
 * @param m   Mutarea de afisat.
 * @return Fluxul @p out, pentru inlantuire.
 */
inline std::ostream &operator<<(std::ostream &out, const Move &m)
{
    out << m.player << " (" << m.row + 1 << "," << m.col + 1 << ")";
    return out;
}

#endif
