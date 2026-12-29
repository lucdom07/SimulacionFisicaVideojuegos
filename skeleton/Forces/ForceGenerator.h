#pragma once
#include "../Particles/Particle.h"
class ForceGenerator
{
public:
	ForceGenerator() {};
	virtual ~ForceGenerator() {};
	virtual void updateForce(Particle* particle, float dt) = 0;
	virtual void updateAttribs(float dt) {};
};