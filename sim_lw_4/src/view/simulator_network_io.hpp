/*! @file simulator_network_io.hpp
Заголовочный файл представления с использованием пакетных сокетов. */

#ifndef SIMULATOR_NETWORK_IO_HPP
#define SIMULATOR_NETWORK_IO_HPP

#include <cstring>
#include <netdb.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "abstract_io.hpp"
#include "model/sphere_physics.hpp"

class SimulatorNetworkIO : public AbstractIO {
public:

  /*! Создаёт объект представления с использованием пакетных сокетов.
  @param p Порт для ожидания запросов. */
  SimulatorNetworkIO(unsigned short p = 4040u);

  /*! Уничтожает объект представления.
  @details Деструктор закрывает сокет. */
  virtual ~SimulatorNetworkIO();

  /*! Выполняет обработку команд пользователя по сети.
  @return Команда пользователя. */
  virtual Command getCommand() override;

  /*! Выполняет отправку информации для визуализации по сети.
  @param p Положение шара на направляющей. */
  virtual void draw(SpherePosition p) override;

protected:

  unsigned _request;   ///< Номер запроса.
  int _socket;         ///< Сокет для работы по сети.
  sockaddr_in _client; ///< Адрес клиента.
};


#endif // SIMULATOR_NETWORK_IO_HPP
