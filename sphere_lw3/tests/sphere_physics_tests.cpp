#include "model/sphere_physics.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
class Model : public SpherePhysics {
public:
  explicit Model(SphereParameters p) : SpherePhysics(p) {}
  double velocity() const { return _velocity; }
};

void near(double actual, double expected) {
  if (std::abs(actual - expected) > 1e-8 || !std::isfinite(actual)) {
    throw std::runtime_error("Expected " + std::to_string(expected) + ", got " + std::to_string(actual));
  }
}
}

int main() {
  try {
    SpherePhysics::SphereParameters p;
    p.left = 10.;
    p.right = 20.;
    Model motion(p);
    near(motion.calculate(0., 0.).position, 15.);
    near(motion.calculate(0.1, 2.).position, 15.02);
    near(motion.velocity(), 0.2);
    near(motion.calculate(0.1, 2.).position, 15.06);
    near(motion.velocity(), 0.4);

    p.left = 0.;
    p.right = 1.;
    p.velocity = 1.;
    Model elastic(p);
    near(elastic.calculate(0.5, 0.).position, 0.9);
    near(elastic.velocity(), -1.);
    near(elastic.calculate(0.1, 0.).position, 0.8);

    p.restitution = 0.5;
    Model inelastic(p);
    near(inelastic.calculate(0.5, 0.).position, 0.9);
    near(inelastic.velocity(), -0.5);
    near(inelastic.calculate(2., 0.).position, 0.1);
    near(inelastic.velocity(), 0.25);

    p.restitution = 0.;
    Model wall(p);
    near(wall.calculate(1., 1.).position, 0.9);
    near(wall.velocity(), 0.);
    near(wall.calculate(0.2, -1.).position, 0.86);

    p.right = 10.;
    p.mu = 0.1;
    Model friction(p);
    for (int i = 0; i < 20; ++i) friction.calculate(0.1, 0.);
    near(friction.calculate(0., 0.).position, 5.45);
    near(friction.velocity(), 0.);
    near(friction.calculate(1., 0.5).position, 5.45);
    near(friction.calculate(0.1, -2.).position, 5.44);
    near(friction.velocity(), -0.1);

    p.right = 0.2;
    Model tight(p);
    near(tight.calculate(1., 1.).position, 0.1);
    near(tight.velocity(), 0.);

    std::cout << "Physics checks passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
