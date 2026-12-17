/*! @file network_io.cpp
Исходный код класса представления с использованием пакетных сокетов. */

#include "view/simulator_network_io.hpp"
#include <cstdio>


// Конструктор.
SimulatorNetworkIO::SimulatorNetworkIO(unsigned short p) {
  _socket = socket(AF_INET, SOCK_DGRAM, 0); // Создание пакетного сокета.
  if (_socket < 0) {
    /// @todo Обработка ошибки.
    throw std::runtime_error("");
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
// N;[a,n,d]|\0
Command SimulatorNetworkIO::getCommand() {
  // Чтение запроса-команды по сети.
  char buffer[1024];
  socklen_t client_size = sizeof(_client);
  int size = recvfrom(_socket, buffer, sizeof(buffer), 0, reinterpret_cast<sockaddr*>(&_client), &client_size);
  if (size > 0) {
    buffer[size] = '\0';
    unsigned request;
    char cmd, end;
    if (std::sscanf(buffer, "%u;%c%c", &request, &cmd, &end) == 3 && end == '|') {
      if (cmd == 'a' || cmd == 'n' || cmd == 'd') {
        _request = request;
        if (cmd == 'a') return Command::left;
        if (cmd == 'd') return Command::right;
      }
    }
  }
  return Command::none;
}


// Отправка положения шара на направляющей.
// Формат ответа:
// N;x@r|L@R\0
void SimulatorNetworkIO::draw(SpherePosition p) {
  char package[1024];
  std::snprintf(package, sizeof(package), "%u;%.3f@%.3f|%.3f@%.3f\0",
                _request, p.position, p.radius, p.left, p.right);

  // Отправка пакета.
  sendto(_socket, package, std::strlen(package) + 1, 0, reinterpret_cast<const sockaddr*>(&_client), sizeof(_client));
}