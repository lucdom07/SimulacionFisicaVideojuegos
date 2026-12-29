#include "GameParticle.h"
#include "ParticleGenConfigs.h"
#include "../RenderUtils.hpp"

void GameParticle::configParticle(ParticleConfig& config) {
	Particle::configParticle(config);
	mHealth = config.health;
	mAttack = config.attack;
}

void GameParticle::receiveDamage(int damage) {
	mHealth -= damage;
	if (mHealth <= 0) {
		mHealth = 0;
		deactivate();
	}
}