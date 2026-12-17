/*! @file client.cpp
Исходный файл клиента эхо-сервера на базе сокетов Беркли.
@author Козов А.В.
@date 2024.01.03 */

#include "client.hpp"


//using namespace std; // Вызывает неопределённость при работе с системными вызовами `bind(2)`, `open(2)`!
using namespace ssd;

// Конструктор.
Client::Client() {
  // Создание сокета.
  _socket = socket(AF_INET, SOCK_STREAM, 0);
  if (_socket < 0) {
    throw std::runtime_error("[Client::Client] socket(2) call error");
  }
  // Подготовка сетевого адреса для связывания.
  sockaddr_in address;
  memset(reinterpret_cast<char*>(&address), '\0', sizeof(address));
  //address.sin_family = AF_INET;
  //address.sin_addr.s_addr = INADDR_ANY;
  //address.sin_port = INADDR_ANY;
  // Связывание сокета с сетевым адресом, предоставленным операционной системой.
  if (bind(_socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0) {
    throw std::runtime_error("[Client::Client] bind(2) call error");
  }
  std::cout << "[Client::Client] Ready" << std::endl;
}

// Деструктор.
Client::~Client() {
  // Закрытие сокета.
  shutdown(_socket, 0);
  close(_socket);
}

void Client::request(const std::string& h, const unsigned short p, const unsigned n) {
  // Подготовка сетевого адреса для подключения.
  sockaddr_in server_address;
  memset(reinterpret_cast<char*>(&server_address), '\0', sizeof(server_address));
  server_address.sin_family = AF_INET;
  hostent* host_name;
  host_name = gethostbyname(h.c_str()); // Преобразование названия хоста в IP-адрес.
  if (host_name == nullptr) {
    throw std::runtime_error("[Client::request] gethostbyname(3) call error");
  }
  server_address.sin_port = htons(p);
  memcpy(&server_address.sin_addr.s_addr, host_name->h_addr, host_name->h_length);
  // Запрос на подключение (установку соединения) к серверу.
  if (connect(_socket, reinterpret_cast<const sockaddr*>(&server_address), sizeof(server_address)) != 0) {
    throw std::runtime_error("[Client::request] connect(2) call error");
  }
  char* buffer = new char[BUFFER_SIZE];
  for (int i = 0; i < n; i++) {
    // Чтение данных с потока стандартного ввода.
    std::cin.read(buffer, BUFFER_SIZE);
    unsigned length = std::cin.gcount();
    if (length == 0) {
      // Больше нет данных в потоке стандартного ввода.
      std::cout << "[Client::request] No input data" << std::endl;
      break;
    }
    // Отправка данных через сокет серверу.
    int data_size = write(_socket, buffer, length); //int data_size = send(_socket, buffer, length, 0);
    if (data_size < 0) {
      delete[] buffer;
      throw std::runtime_error("[Client::request] send(2) call error");
    }
    std::cout << "[Client::request] Sent " << data_size << " b" << std::endl;
    // Получение ответа сервера.
    data_size = read(_socket, buffer, BUFFER_SIZE); // data_size = recv(_socket, buffer, BUFFER_SIZE, 0);
    if (data_size < 0) {
      delete[] buffer;
      throw std::runtime_error("[Client::request] send(2) call error");
    }
    std::cout << "[Client::request] Got " << data_size << " b" << std::endl;
    std::cout.write(buffer, data_size);
  }
  delete[] buffer;
}
