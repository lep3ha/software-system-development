/*! @file process_main.cpp
Главный файл приложения моделирования движения шара (лабораторная работа №3 по курсу "РПС"). */

#include "controller/sphere_motion.hpp"
#include "view/simulator_network_io.hpp"


/*! Главная функция приложения. */
int main(int, char**) {
  SpherePhysics::SphereParameters parameters{}; // инициализация с параметрами по умолчанию
  /// @todo Добавить разбор аргументов командной строки для задания коэффициентов.
  parameters.mu = 0.;
  parameters.restitution = 1.;

  auto io = new SimulatorNetworkIO;
  SphereMotion controller(parameters, io);
  controller.run();

  delete io;
  return 0;
}
