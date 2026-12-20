/*! @file process_main.cpp
Главный файл приложения моделирования движения шара (лабораторная работа №3 по курсу "РПС"). */

#include <cstdlib>
#include <iostream>
#include <unistd.h>

#include "controller/sphere_motion.hpp"
#include "view/console_io.hpp"


/*! Главная функция приложения. */
int main(int argc, char** argv) {
  SpherePhysics::SphereParameters parameters{}; // инициализация с параметрами по умолчанию
  parameters.mu = 0.;
  parameters.radius = 0.1;
  parameters.restitution = 1.;

  int opt;
  while ((opt = getopt(argc, argv, "s:r:")) != -1) {
    switch (opt) {
      case 's':
        parameters.mu = std::atof(optarg);
        break;
      case 'r':
        parameters.restitution = std::atof(optarg);
        break;
      default:
        return 1;
    }
  }

  if (parameters.mu < 0 || parameters.mu > 1 || parameters.restitution < 0 || parameters.restitution > 1) {
    std::cerr << "Invalid mu or restitution value" << std::endl;
    return 1;
  }

  auto io = new ConsoleIO;
  SphereMotion controller(parameters, io);
  controller.run();

  delete io;
  return 0;
}
