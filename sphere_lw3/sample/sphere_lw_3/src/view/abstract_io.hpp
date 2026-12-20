/*! @file abstract_io.hpp
Заголовочный файл абстрактного класса представления. */

#ifndef ABSTRACT_IO_HPP
#define ABSTRACT_IO_HPP

#include "model/sphere_physics.hpp"


/// Команды пользователя.
enum class Command {
  left,  ///< Приложить силу, направленную влево.
  right, ///< Приложить силу, направленную вправо.
  quit,  ///< Завершить программу.
  none   ///< Ничего не делать.
};

/// Абстрактный класс визуализации.
class AbstractIO {
public:

  /*! Чисто виртуальный метод перерисовки визуализации.
  @param p Положение шара на направляющей. */
  virtual void draw(SpherePosition p) = 0;

  /*! Чисто виртуальный метод считывания команд.
  @return Команда пользователя. */
  virtual Command getCommand() = 0;

  /*! Виртуальный деструктор. */
  virtual ~AbstractIO() {};
};


#endif // ABSTRACT_IO_HPP
