#include "GameParticle.h"
#include "ParticleGenConfigs.h"
#include "RenderUtils.hpp"

void GameParticle::update(double dt) {
	Particle::update(dt);
	if (active && mHealth <= 0) {
		deactivate();
	}
}

void GameParticle::configParticle(ParticleConfig& config) {
	Particle::configParticle(config);
	mHealth = config.health;
}

void GameParticle::onCollision() {
	deactivate();
}

void GameParticle::deactivate() {
	active = false;
	lTimer = 0.f;
	mHealth = 0;
	if (renderItem) renderItem->release();
	physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(0.0001f));
	renderItem = new RenderItem(shape, &pose, Vector4(0.f, 0.f, 0.f, 0.f));
}