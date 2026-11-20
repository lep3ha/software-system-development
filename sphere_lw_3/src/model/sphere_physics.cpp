/*! @file sphere_physics.cpp
Исходный файл модели. */

#include "model/sphere_physics.hpp"
#include <algorithm>


// Конструктор.
SpherePhysics::SpherePhysics(SpherePhysics::SphereParameters p) : _mass(p.mass),
                                                                  _radius(p.radius),
                                                                  _velocity(p.velocity),
                                                                  _left(p.left),
                                                                  _right(p.right),
                                                                  _mu(p.mu),
                                                                  _restitution(p.restitution) {
  _position = _left / 2. + _right / 2.;
}

// Расчёт нового положения шара.
SpherePosition SpherePhysics::calculate(double dt, double f) {
  _velocity += f / _mass * dt;
  const double friction_delta = _mu * g * dt;
  if (_velocity > 0.) {
    _velocity = std::max(0., _velocity - friction_delta);
  } else {
    _velocity = std::min(0., _velocity + friction_delta);
  }
  _position += _velocity * dt;

  const double left = _left + _radius;
  const double right = _right - _radius;
  if (left == right) {
    _position = left;
    _velocity = 0.;
  } else if (_position <= left) {
    _position = left;
    if (_velocity < 0.) _velocity = -_velocity * _restitution;
  } else if (_position >= right) {
    _position = right;
    if (_velocity > 0.) _velocity = -_velocity * _restitution;
  }
  return SpherePosition{_position, _radius, _left, _right};
}
