#include "GameParticle.h"
#include "ParticleGenConfigs.h"
#include "RenderUtils.hpp"

void GameParticle::update(double dt) {
	Particle::update(dt);
	if (active && mHealth <= 0) {
		deactivate();
		mHealth = 0;
	}
}

void GameParticle::configParticle(ParticleConfig& config) {
	Particle::configParticle(config);
	mHealth = config.health;
	mAttack = config.attack;
}