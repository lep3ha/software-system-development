/*! @file multiprocess_echo_server.cpp
Исходный файл многопроцессного эхо-сервера на базе сокетов Беркли.
@author Козов А.В.
@date 2024.01.03 */

#include "multiprocess_echo_server.hpp"


//using namespace std; // Вызывает неопределённость при работе с системными вызовами `bind(2)`, `open(2)`!
using namespace ssd;

// Конструктор.
MultiprocessEchoServer::MultiprocessEchoServer(const std::string& h, const unsigned short p) {
  // Создание сокета.
  _server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (_server_socket < 0) {
    throw std::runtime_error("[MultiprocessEchoServer::MultiprocessEchoServer] socket(2) call error");
  }
  // Подготовка сетевого адреса для связывания.
  sockaddr_in server_address;
  memset(reinterpret_cast<char*>(&server_address), '\0', sizeof(server_address));
  server_address.sin_family = AF_INET;
  hostent* host_name;
  host_name = gethostbyname(h.c_str()); // Преобразование названия хоста в IP-адрес.
  if (host_name == nullptr) {
    throw std::runtime_error("[MultiprocessEchoServer::MultiprocessEchoServer] gethostbyname(3) call error");
  }
  server_address.sin_port = htons(p);
  memcpy(&server_address.sin_addr.s_addr, host_name->h_addr, host_name->h_length);
  // Связывание сокета с заданным сетевым адресом.
  if (bind(_server_socket, reinterpret_cast<const sockaddr*>(&server_address), sizeof(server_address)) != 0) {
    throw std::runtime_error("[MultiprocessEchoServer::MultiprocessEchoServer] bind(2) call error");
  }
  std::cout << "[MultiprocessEchoServer::MultiprocessEchoServer] Ready on " << h << ":" << p << std::endl;
}

// Деструктор.
MultiprocessEchoServer::~MultiprocessEchoServer() {
  // ?
}

// Основной метод.
void MultiprocessEchoServer::run() {
  if (listen(_server_socket, CONNECTION_QUEUE_SIZE) != 0) {
    throw std::runtime_error("[MultiprocessEchoServer::run] listen(2) call error");
  }
  while (1) {
    sockaddr client_address;
    socklen_t address_size = sizeof(client_address);
    // Ожидание запроса подключения клиента для обработки.
    int client_socket = accept(_server_socket, &client_address, &address_size);
    if (client_socket < 0) {
      throw std::runtime_error("[MultiprocessEchoServer::run] accept(2) call error");
    }
    char* client_host = inet_ntoa(reinterpret_cast<sockaddr_in*>(&client_address)->sin_addr);
    unsigned short client_port = ntohs(reinterpret_cast<sockaddr_in*>(&client_address)->sin_port);
    std::cout << "[MultiprocessEchoServer::run] New connection from " << client_host
              << ":" << client_port << std::endl;
    int child_pid = fork();
    if (child_pid < 0) {
      throw std::runtime_error("[MultiprocessEchoServer::run] fork(2) call error");
    } else if (child_pid == 0) {
      // Процесс-потомок работает с клиентом через новый сокет, серверный сокет ему не нужен.
      close(_server_socket);
      handleConnection(client_socket);
      shutdown(client_socket, 0);
      close(client_socket);
      break;
    }
    // Процесс-родитель продолжает принимать подключения, клиентский сокет ему не нужен.
    close(client_socket);
  }
}

// Обработка подключения клиента.
void MultiprocessEchoServer::handleConnection(const int s) {
  // Создание буфера для приёма и отправки сообщений.
  char* buffer = new char[BUFFER_SIZE];
  while (1) {
    // Приём сообщения через клиентский сокет.
    int length = recv(s, buffer, BUFFER_SIZE, 0);
    if (length < 0) {
      delete[] buffer;
      throw std::runtime_error("[MultiprocessEchoServer::handleConnection] recv(2) call error");
    } else if (length == 0) {
      // Для TCP-соединения получение 0 байт означает разрыв соединения.
      std::cout << "[MultiprocessEchoServer::handleConnection] No connection" << std::endl;
      break;
    }
    std::cout << "[MultiprocessEchoServer::handleConnection] New message from client, got " << length << " b" << std::endl;
    // Отправка полученного сообщения через клиентский сокет.
    length = send(s, buffer, length, 0);
    if (length < 0) {
      delete[] buffer;
      throw std::runtime_error("[MultiprocessEchoServer::handleConnection] send(2) call error");
    }
  }
  delete[] buffer;
}
