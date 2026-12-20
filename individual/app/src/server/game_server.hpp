/*! @file game_server.hpp
Точка запуска TCP-сервера игры. */

#ifndef RPS_GAME_SERVER_HPP
#define RPS_GAME_SERVER_HPP

#include <string>


namespace rps {

/*! Запускает однопоточный TCP-сервер с неблокирующими сокетами и poll.
@param host IPv4-адрес или имя хоста для прослушивания.
@param port Порт сервера.
@param statisticsPath Путь к файлу общей статистики. */
void runServer(const std::string& host, unsigned short port, const std::string& statisticsPath);

} // namespace rps


#endif // RPS_GAME_SERVER_HPP
