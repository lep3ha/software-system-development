/*! @file sphere_motion.cpp
Заголовочный файл контроллера. */

#ifndef SPHERE_MOTION_HPP
#define SPHERE_MOTION_HPP

#include <chrono>
#include <memory>

#include "model/sphere_physics.hpp"
#include "view/abstract_io.hpp"


/// Класс контроллера, объединяющего модель и представление.
class SphereMotion {
public:

  /*! Создаёт объект контроллера.
  @param p Параметры моделирования.
  @param v Указатель на объект представления.
  @param f Частота перерисовки визуализации. */
  SphereMotion(SpherePhysics::SphereParameters p, std::unique_ptr<AbstractIO> v, double f = 60.);

  /*! Запускает моделирование. */
  void run();

protected:

  std::unique_ptr<AbstractIO> _io; ///< Представление.
  SpherePhysics _model; ///< Модель.
  double _frame_rate;   ///< Частота перерисовки отображения.
};


#endif // SPHERE_MOTION_HPP
