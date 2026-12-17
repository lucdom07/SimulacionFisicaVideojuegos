#include "Organism.h"
#include "ParticleGenConfigs.h"
#include "RenderUtils.hpp"

void Organism::update(double dt) {
	Particle::update(dt);
	if (active && mHealth <= 0) {
		deactivate();
		mHealth = 0;
	}
}

void Organism::configParticle(ParticleConfig& config) {
	Particle::configParticle(config);
	mHealth = config.health;
}
