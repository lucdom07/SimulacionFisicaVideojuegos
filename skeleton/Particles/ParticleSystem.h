#pragma once
#include <vector>
#include "GameParticle.h"

class ParticleGenerator;
class Particle;
class ForceRegistry;
class ForceGenerator;
class CollisionSystem;
struct ParticleConfig;
struct GeneratorConfig;
class ParticleSystem
{
public:
	enum ParticleType { DEFAULT, ORGANISM, POLLUTANT };
	ParticleSystem(ParticleType type = DEFAULT, GameParticle::PollutantType polType = GameParticle::DIESEL, GameParticle::OrganismType orgType = GameParticle::PSEUDOMONAS);
	~ParticleSystem();

	std::vector<Particle*>& getParticles() { return particles; };

	void update(double dt);
	void addParticleGen(ParticleGenerator* g);
	void addForce(ForceGenerator* f);
	void setParticleGenState(ParticleGenerator* g, bool active);
	bool getForceGenState(ForceGenerator* f);
	void setForceGenState(ForceGenerator* f, bool active);
	// Genera partículas de forma manual. Necesario para crear contaminantes como los charcos de petróleo al principio del juego
	void generateParticles(ParticleGenerator* g, int nParts);
private:
	void generateParticles(double dt);
	void activateParticle(ParticleConfig config);

	const int N_PARTS = 500;
	std::vector<Particle*> particles;
	using particle_it = std::vector<Particle*>::iterator;
	particle_it firstInactive;
	std::vector<ParticleGenerator*> partGens;
	ForceRegistry* fReg;
};