#include "Pollutant.h"
#include "ParticleGenConfigs.h"
#include "RenderUtils.hpp"

void Pollutant::update(double dt) {
	Particle::update(dt);
}

void Pollutant::onCollision() {
	deactivate();
}
