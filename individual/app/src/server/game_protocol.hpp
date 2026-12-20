/*! @file game_protocol.hpp
Обработка запросов прикладного протокола игры. */

#ifndef RPS_GAME_PROTOCOL_HPP
#define RPS_GAME_PROTOCOL_HPP

#include <cstddef>
#include <string>
#include <string_view>

#include "server/statistics_storage.hpp"


namespace rps {

/// Максимальный размер сообщения до перевода строки.
constexpr std::size_t maxMessageSize = 256;

/// Состояние игры одного клиента.
struct GameSession {
    enum class State { waiting, active, finished, benchmark };

    State state = State::waiting;
    std::string player;
    Score score;
};

/// Выполняет команды, используя общую статистику для всех соединений.
class GameProtocol {
public:
    explicit GameProtocol(const std::string& statisticsPath);

    /// Обрабатывает одну полную строку и возвращает ответ без перевода строки.
    std::string request(GameSession& session, std::string_view line);

private:
    std::string respond(GameSession& session, std::string_view line);
    std::string play(GameSession& session, Move playerMove);

    StatisticsStorage _statistics;
    std::mt19937 _generator;
};

} // namespace rps


#endif // RPS_GAME_PROTOCOL_HPP
