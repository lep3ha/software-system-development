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
  while (true) {
    // учитывать время в частоте обновления
    const auto start = std::chrono::high_resolution_clock::now();
    double outer_force = 0.;
    auto command = _io->getCommand();
    if (command == Command::quit) {
      break; // выход из цикла и завершение моделирования
    } else if (command == Command::left) {
      outer_force = -1.;
    } else if (command == Command::right) {
      outer_force = 1.;
    }
    const double delta_time = 1. / _frame_rate;

    _io->draw(_model.calculate(delta_time, outer_force));

    const auto end = std::chrono::high_resolution_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    // "Сон" для обеспечения заданной частоты перерисовки с учётом времени расчётов и отображения.
    usleep(10000000u * delta_time - duration.count());
  }
}
