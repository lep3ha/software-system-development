/*! @file console_io.cpp
Исходный файл представления с использование неблокирующего ввода Unix. */

#include "view/console_io.hpp"
#include <algorithm>


// Конструктор.
ConsoleIO::ConsoleIO() {
  _old_flags = fcntl(STDIN_FILENO, F_GETFL);
  tcgetattr(STDIN_FILENO, &_old_settings);

  termios settings = _old_settings;
  settings.c_lflag &= ~(ICANON | ECHO);
  settings.c_cc[VMIN] = 0;
  settings.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &settings);
  fcntl(STDIN_FILENO, F_SETFL, _old_flags | O_NONBLOCK);
  std::cout << "> Labor 3. Sphere motion modelling.\n> a: left, d: right, q: quit.\n" << std::endl;
}

// Деструктор.
ConsoleIO::~ConsoleIO() {
  fcntl(STDIN_FILENO, F_SETFL, _old_flags);
  tcsetattr(STDIN_FILENO, TCSANOW, &_old_settings);
  std::cout << std::endl;
}

// Визуализация.
void ConsoleIO::draw(SpherePosition p) {
  // Определение размера терминала.
  struct winsize terminal_size{};
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal_size);
  const int width = terminal_size.ws_col - 3;
  const double scale = width / (p.right - p.left);
  const int diameter = std::max(2, static_cast<int>(2. * p.radius * scale));
  const int left_width = std::max(0, std::min(width - diameter,
      static_cast<int>((p.position - p.radius - p.left) * scale)));
  const int right_width = width - diameter - left_width;

  std::cout << "\r|" << std::string(left_width, '=')
            << '(' << std::string(diameter - 2, ' ') << ')'
            << std::string(right_width, '=') << '|' << std::flush;
}

// Чтение команды.
Command ConsoleIO::getCommand() {
  Command command = Command::none;
  const unsigned buffer_size = 1024u; // Буфер, чтобы не "накапливать" очередь ввода.
  char buffer[buffer_size];
  const ssize_t read_symbols = read(STDIN_FILENO, buffer, buffer_size);
  for (ssize_t i = 0; i < read_symbols; i++) {
    if (buffer[i] == 'a') {
      command = Command::left;
    } else if (buffer[i] == 'd') {
      command = Command::right;
    } else if (buffer[i] == 'q') {
      return Command::quit;
    }
  }
  return command;
}
