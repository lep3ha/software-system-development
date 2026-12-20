/*! @file game_protocol.cpp
Разбор команд, переходы между состояниями игры и формирование ответов. */

#include "server/game_protocol.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>


namespace rps {
namespace {

std::string scoreFields(const Score& score) {
    return std::to_string(score.wins) + " " + std::to_string(score.losses) + " " +
        std::to_string(score.draws);
}

// Порядок соответствует значениям Move и Outcome в модели.
constexpr const char* moveNames[] = {"rock", "paper", "scissors"};
constexpr const char* outcomeNames[] = {"win", "loss", "draw"};

} // namespace

GameProtocol::GameProtocol(const std::string& statisticsPath)
    : _statistics(statisticsPath), _generator(std::random_device{}()) {}

std::string GameProtocol::request(GameSession& session, std::string_view line) {
    try {
        return respond(session, line);
    } catch (const std::runtime_error& error) {
        std::cerr << "Statistics error: " << error.what() << '\n';
        return "ERROR storage_error";
    }
}

std::string GameProtocol::respond(GameSession& session, std::string_view line) {
    using State = GameSession::State;

    if (line == "name") {
        return "ERROR invalid_name";
    }
    if (line.substr(0, 5) == "name ") {
        const auto name = line.substr(5);
        if (!validPlayerName(name)) {
            return "ERROR invalid_name";
        }
        if (session.state != State::waiting) {
            return "ERROR invalid_state";
        }
        std::string player(name);
        const std::string reply = "READY " + scoreFields(_statistics.get(player));
        session.player = std::move(player);
        session.state = State::active;
        return reply;
    }
    if (line == "benchmark") {
        if (session.state != State::waiting) {
            return "ERROR invalid_state";
        }
        session.state = State::benchmark;
        return "BENCHMARK";
    }
    if (line == "ping") {
        return session.state == State::benchmark ? "PONG" : "ERROR invalid_state";
    }

    for (int move = 0; move < 3; ++move) {
        if (line == moveNames[move]) {
            return session.state == State::active
                ? play(session, static_cast<Move>(move))
                : "ERROR invalid_state";
        }
    }
    if (line != "stats" && line != "start" && line != "surrender") {
        return "ERROR bad_request";
    }
    if (session.state != State::active && session.state != State::finished) {
        return "ERROR invalid_state";
    }
    if (line == "stats") {
        return "STATS " + scoreFields(_statistics.get(session.player));
    }
    if (line == "start") {
        session.score = Score{};
        session.state = State::active;
        return "STARTED 0 0 0";
    }
    if (session.state != State::active) {
        return "ERROR invalid_state";
    }
    session.state = State::finished;
    return "SUMMARY " + scoreFields(session.score);
}

std::string GameProtocol::play(GameSession& session, Move playerMove) {
    const Move computerMove = chooseComputerMove(_generator);
    const Outcome outcome = decideRound(playerMove, computerMove);
    Score updated = session.score;
    updated.record(outcome);

    std::string reply = "ROUND ";
    reply += moveNames[static_cast<int>(playerMove)];
    reply += ' ';
    reply += moveNames[static_cast<int>(computerMove)];
    reply += ' ';
    reply += outcomeNames[static_cast<int>(outcome)];
    reply += ' ';
    reply += scoreFields(updated);

    _statistics.record(session.player, outcome);
    session.score = updated;
    return reply;
}

} // namespace rps
