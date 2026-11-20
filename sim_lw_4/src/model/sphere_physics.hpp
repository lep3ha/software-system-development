/*! @file sphere_physics.hpp
Заголовочный файл модели. */

#ifndef SPHERE_PHYSICS_HPP
#define SPHERE_PHYSICS_HPP

#include <stdexcept>


/// Ускорение свободного падения.
const double g = 10.;

/// Структура результатов расчёта.
struct SpherePosition {
  double position; ///< Положение шара.
  double radius;   ///< Радиус шара.
  double left;     ///< Положение левого ограничителя.
  double right;    ///< Положение правого ограничителя.
};

/// Класс физики шара ("модель").
class SpherePhysics {
public:

  /// Вспомогательная структура параметров моделирования.
  struct SphereParameters {
    double mass = 1.;        ///< Масса шара.
    double radius = 0.1;     ///< Радиус шара.
    double velocity = 0.;    ///< Начальная скорость шара.
    double left = 0.;        ///< Положения левого ограничителя.
    double right = 1.;       ///< Положения правого ограничителя.
    double mu = 0.;          ///< Коэффициент трения.
    double restitution = 1.; ///< Коэффициент восстановления энергии.
  };

  /*! Создаёт объект модели по заданным параметрам моделирования.
  @param p Параметры моделирования.
  @throw std::invalid_argument При ошибочных параметрах. */
  SpherePhysics(SphereParameters p);

  /*! Рассчитывает новое положение шара.
  @param dt Шаг по времени.
  @param f Внешняя сила.
  @return Результат расчёта. */
  SpherePosition calculate(double dt, double f);

protected:

  double _mass;        ///< Масса шара.
  double _radius;      ///< Радиус шара.
  double _position;    ///< Положение шара.
  double _velocity;    ///< Скорость шара.
  double _left;        ///< Положения левого ограничителя.
  double _right;       ///< Положения правого ограничителя.
  double _mu;          ///< Коэффициент трения.
  double _restitution; ///< Коэффициент восстановления энергии.
};


#endif // SPHERE_PHYSICS_HPP
