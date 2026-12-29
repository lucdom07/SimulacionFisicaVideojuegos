#include "Organism.h"
#include "ParticleGenConfigs.h"
#include "Pollutant.h"

void Organism::onCollision(Particle* other) {
	if (mCanEat) {
		Pollutant* p = static_cast<Pollutant*>(other);
		p->receiveDamage(mAttack);
	}
}

void Organism::configParticle(ParticleConfig& config) {
	GameParticle::configParticle(config);
}