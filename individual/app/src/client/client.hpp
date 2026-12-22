/*! @file client.hpp
Точка запуска консольного клиента игры. */

#ifndef RPS_CLIENT_HPP
#define RPS_CLIENT_HPP

#include <string>


namespace rps {

/*! Подключается к серверу и запускает игру или замер производительности.
@param requests Число тестовых запросов. Ноль включает консольную игру. */
void runClient(const std::string& host, unsigned short port, unsigned requests);

} // namespace rps


#endif // RPS_CLIENT_HPP
