/*! @file sphere_motion.cpp
Исходный код контроллера. */

#include "sphere_motion.hpp"
#include <chrono>
#include <thread>
#include <utility>


// Конструктор.
SphereMotion::SphereMotion(SpherePhysics::SphereParameters p, std::unique_ptr<AbstractIO> v, double f)
    : _io(std::move(v)), _model(p), _frame_rate(f) {}

// Основной метод для запуска моделирования.
void SphereMotion::run() {
  while (true) {
    // Время на отображение и на расчёты.
    const auto start = std::chrono::steady_clock::now();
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

    // "Сон" для обеспечения заданной частоты перерисовки с учётом времени расчётов и отображения.
    std::this_thread::sleep_until(start + std::chrono::duration<double>(delta_time));
  }
}
