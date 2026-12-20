/*! @file sphere_physics.cpp
Исходный файл модели. */

#include "model/sphere_physics.hpp"


// Конструктор.
SpherePhysics::SpherePhysics(SpherePhysics::SphereParameters p) : _mass(p.mass),
                                                                  _radius(p.radius),
                                                                  _velocity(p.velocity),
                                                                  _left(p.left),
                                                                  _right(p.right),
                                                                  _mu(p.mu),
                                                                  _restitution(p.restitution) {
  if (_mass <= 0. || _radius <= 0.) {
    throw std::invalid_argument("SpherePhysics: Mass and radius must be positive.");
  }
  if (_left >= _right) {
    throw std::invalid_argument("SpherePhysics: Left border must be less than right.");
  }
  if (_mu < 0. || _mu > 1.) {
    throw std::invalid_argument("SpherePhysics: Mu must be in [0, 1].");
  }
  if (_restitution < 0. || _restitution > 1.) {
    throw std::invalid_argument("SpherePhysics: Restitution must be in [0, 1].");
  }
  if (_right - _left < 2. * _radius) {
    throw std::invalid_argument("SpherePhysics: Border width must be at least 2 * radius.");
  }
  _position = (_right - _left) / 2.;
}

// Расчёт нового положения шара.
SpherePosition SpherePhysics::calculate(double dt, double f) {
  double sign = 0.;
  /// @todo Расчёт по математической модели.
  double sum_force = f - _mu * _mass * g * sign;
  double acceleration = sum_force / _mass;
  _velocity += acceleration * dt;
  _position += _velocity * dt;
  if (_position - _radius <= _left) {
    _position = _left + _radius;
    _velocity = -_velocity;
  } else if (_position + _radius >= _right) {
    _position = _right - _radius;
    _velocity = -_velocity;
  }
  return SpherePosition{ _position, _radius, _left, _right };
}
