/*! @file client.hpp
Точка запуска консольного клиента игры. */

#ifndef RPS_CLIENT_HPP
#define RPS_CLIENT_HPP

#include <string>


namespace rps {

/// Подключается к серверу и ведёт игру через консоль.
void runClient(const std::string& host, unsigned short port);

} // namespace rps


#endif // RPS_CLIENT_HPP
