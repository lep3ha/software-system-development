/*! @file process_main.cpp
Главный файл приложения моделирования движения шара (лабораторная работа №3 по курсу "РПС"). */

#include "controller/sphere_motion.hpp"
#include "view/console_io.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <utility>
#include <unistd.h>

/*! Главная функция приложения. */
int main(int argc, char** argv) {
  try {
    SpherePhysics::SphereParameters parameters{}; // инициализация с параметрами по умолчанию
    double frame_rate = 60.;
    int option;
    while ((option = getopt(argc, argv, "m:r:v:l:b:u:e:f:")) != -1) {
      switch (option) {
        case 'm': parameters.mass = std::atof(optarg); break;
        case 'r': parameters.radius = std::atof(optarg); break;
        case 'v': parameters.velocity = std::atof(optarg); break;
        case 'l': parameters.left = std::atof(optarg); break;
        case 'b': parameters.right = std::atof(optarg); break;
        case 'u': parameters.mu = std::atof(optarg); break;
        case 'e': parameters.restitution = std::atof(optarg); break;
        case 'f': frame_rate = std::atof(optarg); break;
      }
    }
    auto io = std::make_unique<ConsoleIO>();
    SphereMotion controller(parameters, std::move(io), frame_rate);
    controller.run();
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
}
