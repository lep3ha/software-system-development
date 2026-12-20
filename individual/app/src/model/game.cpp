/*! @file game.cpp
Реализация правил игры «Камень, ножницы, бумага». */

#include "model/game.hpp"

#include <limits>
#include <stdexcept>


namespace rps {
namespace {

void increment(std::uint64_t& count) {
    if (count == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("Score counter overflow");
    }
    ++count;
}

} // namespace

void Score::record(Outcome outcome) {
    switch (outcome) {
    case Outcome::win:
        increment(wins);
        break;
    case Outcome::loss:
        increment(losses);
        break;
    case Outcome::draw:
        increment(draws);
        break;
    }
}

Outcome decideRound(Move player, Move computer) {
    if (player == computer) {
        return Outcome::draw;
    }
    if ((player == Move::rock && computer == Move::scissors) ||
        (player == Move::paper && computer == Move::rock) ||
        (player == Move::scissors && computer == Move::paper)) {
        return Outcome::win;
    }
    return Outcome::loss;
}

Move chooseComputerMove(std::mt19937& generator) {
    return static_cast<Move>(generator() % 3);
}

} // namespace rps
