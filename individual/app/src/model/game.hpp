/*! @file game.hpp
Правила игры «Камень, ножницы, бумага» и счёт раундов. */

#ifndef RPS_GAME_HPP
#define RPS_GAME_HPP

#include <cstdint>
#include <random>


namespace rps {

/// Допустимый ход игрока или компьютера.
enum class Move { rock = 0, paper = 1, scissors = 2 };

/// Исход раунда с точки зрения игрока.
enum class Outcome { win, loss, draw };

/// Счёт игровой сессии или общая статистика игрока.
struct Score {
    std::uint64_t wins = 0;   ///< Число побед.
    std::uint64_t losses = 0; ///< Число поражений.
    std::uint64_t draws = 0;  ///< Число ничьих.

    /// Увеличивает счётчик для указанного исхода.
    /// @throw std::overflow_error При переполнении счётчика.
    void record(Outcome outcome);
};

/// Определяет исход раунда по ходам игрока и компьютера.
Outcome decideRound(Move player, Move computer);

/// Выбирает случайный ход компьютера.
Move chooseComputerMove(std::mt19937& generator);

} // namespace rps


#endif // RPS_GAME_HPP
