/*! @file network_io.cpp
Исходный код класса представления с использованием пакетных сокетов. */

#include "view/simulator_network_io.hpp"


// Конструктор.
SimulatorNetworkIO::SimulatorNetworkIO(unsigned short p) {
  _socket = socket(AF_INET, SOCK_DGRAM, 0); // Создание пакетного сокета.
  if (_socket < 0) {
    /// @todo Обработка ошибки.

  }
  // Подготовка сетевого адреса для связывания.
  sockaddr_in address;
  memset(reinterpret_cast<char*>(&address), '\0', sizeof(address));
  address.sin_family = AF_INET;
  // Название хоста по умолчанию.
  address.sin_port = htons(p);
  // Связывание сокета с заданным сетевым адресом.
  if (bind(_socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0) {
    throw std::runtime_error("SimulatorNetworkIO: bind(2) call error");
  }
  _request = 0u;
}

// Деструктор.
SimulatorNetworkIO::~SimulatorNetworkIO() {
  close(_socket);
}

// Ожидание запросов пользователя.
// Формат запроса:
//
Command SimulatorNetworkIO::getCommand() {
  // Чтение запроса-команды по сети.
  char buffer[1024];
  socklen_t client_size = sizeof(_client);
  int size = recvfrom(_socket, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&_client), &client_size);
  if (size > 0) {
  /// @todo Разбор запроса.

  }
  return Command::none;
}


// Отправка положения шара на направляющей.
// Формат ответа:
//
void SimulatorNetworkIO::draw(SpherePosition p) {
  char package[1024];
  /// @todo Формирование пакета с результатами расчётов.

  // Отправка пакета.
  sendto(_socket, package, sizeof(package), 0, reinterpret_cast<const sockaddr*>(&_client), sizeof(_client));
}