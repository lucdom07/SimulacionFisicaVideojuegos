#include "GameParticle.h"
#include "ParticleGenConfigs.h"

void GameParticle::update(double dt) {
	Particle::update(dt);
	if (mHealth <= 0) {
		active = false;
		lTimer = 0;
	}
}

void GameParticle::configParticle(ParticleConfig& config) {
	Particle::configParticle(config);
	mAttack = config.attack;
	mHealth = config.health;
}