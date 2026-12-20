/*! @file console_io.hpp
Заголовочный файл представления с использование неблокирующего ввода Unix. */

#ifndef CONSOLE_IO_HPP
#define CONSOLE_IO_HPP

#include <fcntl.h>
#include <iostream>
#include <math.h>
#include <string>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include "view/abstract_io.hpp"


/// Класс представления с использование неблокирующего ввода Unix.
class ConsoleIO : public AbstractIO {
public:

  /*! Создаёт объект представления использование неблокирующего ввода Unix.
  @details Конструктор сохраняет текущие флаги и режим  потока ввода, после чего устанавливает флаги неблокирующего
  чтения и неканонического режима, после чего выводит приветствие. */
  ConsoleIO();
  ConsoleIO(const ConsoleIO&) = delete;
  ConsoleIO& operator=(const ConsoleIO&) = delete;

  /*! Уничтожает объект представления.
  @details Деструктор восстанавливает сохранённые флаги и режим  потока ввода. */
  virtual ~ConsoleIO();

  /*! Выводит визуализацию на стандартный поток вывода Unix.
  @param p Положение шара на направляющей. */
  virtual void draw(SpherePosition p) override;

  /*! Считывает команду пользователя через стандартный потоки ввода Unix.
  @return Команда пользователя. */
  virtual Command getCommand() override;

private:

  int _old_flags;        //!< Сохранённые флаги потока ввода.
  termios _old_settings{}; //!< Сохранённые настройки терминала.
};


#endif // CONSOLE_IO_HPP
