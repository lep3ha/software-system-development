/*! @file console_io.cpp
Исходный файл представления с использование неблокирующего ввода Unix. */

#include "view/console_io.hpp"


// Конструктор.
ConsoleIO::ConsoleIO() {
  /// @todo Установка неблокирующего ввода-вывода и неканонического режима.
  
  _old_flags = fcntl(0, F_GETFL, 0);
  fcntl(0, F_SETFL, _old_flags | O_NONBLOCK);

  tcgetattr(0, &_old_settings);

  termios new_settings = _old_settings;
  new_settings.c_lflag &= ~ICANON;
  new_settings.c_lflag &= ~ECHO;
  new_settings.c_cc[VMIN] = 0;
  new_settings.c_cc[VTIME] = 0;
  tcsetattr(0, TCSANOW, &new_settings);

  std::cout << "> Labor 3. Sphere motion modelling.\n> Press 'q' to exit.\n" << std::endl;
}

// Деструктор.
ConsoleIO::~ConsoleIO() {
  std::cout << std::endl;
  
  tcsetattr(0, TCSANOW, &_old_settings);
  fcntl(0, F_SETFL, _old_flags);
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
  // Два символа для стенок и один запасной, чтобы избежать переноса.
  const int width = terminal_size.ws_col - 3;
  
  int ball_size = width * 2 * p.radius / (p.right - p.left);
  if (ball_size < 3) ball_size = 3;
  if (ball_size > width) ball_size = width;

  const double distance = p.right - p.left - 2.0*p.radius;

  int left_size = distance > 0.
      ? (width - ball_size) * (p.position - p.left - p.radius) / distance + 0.5
      : 0;

  if (left_size < 0) left_size = 0;
  if (left_size > (width - ball_size)) left_size = width - ball_size;

  const int right_size = width - left_size - ball_size;

  const std::string left(left_size, '=');
  const std::string right(right_size, '=');

  std::cout << "\r\033[2K|" << left << "(" << std::string(ball_size - 2, ' ') << ")" << right << "|" << std::flush;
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
