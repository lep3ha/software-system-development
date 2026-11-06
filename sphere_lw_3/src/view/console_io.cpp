/*! @file console_io.cpp
Исходный файл представления с использование неблокирующего ввода Unix. */

#include "view/console_io.hpp"


// Конструктор.
ConsoleIO::ConsoleIO() {
  /// @todo Установка неблокирующего ввода-вывода и неканонического режима через termios.
  std::cout << "> Labor 3. Sphere motion modelling.\n> Press 'q' to exit.\n" << std::endl;
}

// Деструктор.
ConsoleIO::~ConsoleIO() {
  std::cout << std::endl;
  /// @todo Возврат настроек ввода-вывода терминала по умолчанию
}

// Визуализация.
void ConsoleIO::draw(SpherePosition p) {
  // Определение размера терминала.
  struct winsize terminal_size;
  ioctl(0, TIOCGWINSZ, &terminal_size);
  if (terminal_size.ws_col <= 4u) {
    throw std::runtime_error("ConsoleIO::draw: Terminal is too narrow.");
  }
  /// @todo Расчёт размеров с учётом размера терминала и шара.
  const std::string left(10. * (p.position - p.left), '=');
  const std::string right(10. * (p.right - p.position), '=');
  std::cout << "\r|" << left << "(  )" << right << "|" << std::flush;
}

// Чтение команды.
Command ConsoleIO::getCommand() {
  Command command = Command::none;
  const unsigned buffer_size = 1024u; // Буфер, чтобы не "накапливать" очередь ввода.
  char buffer[buffer_size];
  int read_symbols = read(0, buffer, buffer_size);
  for (int i = 0; i < read_symbols; i++) {
    if (buffer[i] == 'a') {
      command = Command::left;
    } else if (buffer[i] == 'd') {
      command = Command::right;
    } else if (buffer[i] == 'q') {
      command = Command::quit;
    }
  }
  return command;
}
