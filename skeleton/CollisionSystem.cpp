#include "CollisionSystem.h"
#include "./Particles/Particle.h"

void CollisionSystem::registerPair(Particle* a, Particle* b) {
	registry.push_back({ a, b });
}

void CollisionSystem::checkCollision() {
	for (std::pair<Particle*, Particle*>& pair : registry) {
		if (pair.first->checkCollision(pair.second)) {
			pair.first->onCollision(pair.second);
			pair.second->onCollision(pair.first);
		}
	}
}
