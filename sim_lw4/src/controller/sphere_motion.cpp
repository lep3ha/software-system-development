/*! @file sphere_motion.cpp
Исходный код контроллера. */

#include "sphere_motion.hpp"


// Конструктор.
SphereMotion::SphereMotion(SpherePhysics::SphereParameters p, AbstractIO* v, double f) : _io(v), _model(p) {
  if (_io == nullptr) {
    throw std::invalid_argument("SphereMotion: AbstractIO isn't set");
  }
  _frame_rate = f;
}

// Основной метод для запуска моделирования.
void SphereMotion::run() {
  const double delta_time = 1. / _frame_rate;
  while (true) {
    double outer_force = 0.;
    auto command = _io->getCommand();
    if (command == Command::left) {
      outer_force = -1.;
    } else if (command == Command::right) {
      outer_force = 1.;
    }
    _io->draw(_model.calculate(delta_time, outer_force));
  }
}
