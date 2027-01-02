#include "ParticleSystem.h"
#include <iostream>
#include "ParticleGenerator.h"
#include "Particle.h"
#include "Organism.h"
#include "Pollutant.h"
#include "../ForceRegistry.h"

ParticleSystem::ParticleSystem(ParticleType type, GameParticle::PollutantType polType, GameParticle::OrganismType orgType) : fReg(new ForceRegistry())
{
	if (type == ORGANISM) {
		for (int i = 0; i < N_PARTS; i++) {
			particles.push_back(new Organism(orgType, polType));
		}
	}
	else if (type == POLLUTANT) {
		for (int i = 0; i < N_PARTS; i++) {
			particles.push_back(new Pollutant(polType));
		}
	}
	else {
		for (int i = 0; i < N_PARTS; i++) {
			particles.push_back(new Particle());
		}
	}
	firstInactive = particles.begin();
}

ParticleSystem::~ParticleSystem() {
	for (ParticleGenerator* g : partGens) {
		delete g;
	}
	partGens.clear();
	for (Particle* p : particles) {
		delete p;
	}
	particles.clear();
	delete fReg;
}

void ParticleSystem::update(double dt) {
	generateParticles(dt);
	fReg->applyForce(dt);
	for (Particle* p : particles) {
		if (p->isActive()) p->update(dt);
	}
}

void ParticleSystem::addParticleGen(ParticleGenerator* g) {
	partGens.push_back(g);
}

void ParticleSystem::addForce(ForceGenerator* f) {
	for (Particle* p : particles) {
		fReg->registerPair(p, f);
	}
}

void ParticleSystem::setParticleGenState(ParticleGenerator* g, bool active) {
	g->setActive(active);
}

bool ParticleSystem::getForceGenState(ForceGenerator* f) {
	return fReg->getForceState(f);
}

void ParticleSystem::setForceGenState(ForceGenerator* f, bool active) {
	fReg->setForceState(f, active);
}

void ParticleSystem::generateParticles(double dt) {
	std::vector<ParticleConfig> newParticles;
	for (ParticleGenerator* g : partGens) {
		if (g->isActive()) g->update(dt, newParticles);
	}
	for (ParticleConfig& config : newParticles) {
		activateParticle(config);
	}
}

void ParticleSystem::generateParticles(ParticleGenerator* g, int nParts) {
	std::vector<ParticleConfig> newParticles;
	for (int i = 0; i < nParts; i++) {
		g->generateNewPartConfigs(newParticles);
	}
	for (ParticleConfig& config : newParticles) {
		activateParticle(config);
	}
}
void ParticleSystem::activateParticle(ParticleConfig config) {
	int i = 0;
	while ((*firstInactive)->isActive() && i < N_PARTS) {
		++firstInactive;
		if (firstInactive == particles.end()) firstInactive = particles.begin();
		i++;
	}
	if (!(*firstInactive)->isActive()) (*firstInactive)->configParticle(config);
}