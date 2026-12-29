#pragma once
#include "PxPhysicsAPI.h"
#include "../core.hpp"
#include "../Vector3D.h"

enum Distribution { UNIFORM, GAUSSIAN };


struct UniformConfig {
	Vector3D minDir;
	Vector3D maxDir;

	float minVel;
	float maxVel;

	float minLife;
	float maxLife;

	float minSize;
	float maxSize;

	float minColorR;
	float maxColorR;

	float minColorG;
	float maxColorG;

	float minColorB;
	float maxColorB;
};

struct GaussianConfig {
	Vector3D meanDir;
	Vector3D stddevDir;

	float meanVel;
	float stddevVel;

	float meanLife;
	float stddevLife;

	float meanSize;
	float stddevSize;

	float meanColorR;
	float stddevColorR;

	float meanColorG;
	float stddevColorG;

	float meanColorB;
	float stddevColorB;

	int meanHealth = 0;
	float stddevHealth = 0.0;
	int meanAttack = 0;
	float stddevAttack = 0.0;
};

struct ParticleConfig {
	Vector3D pos;
	float mass;
	Vector3D vel;
	float life;
	float size;
	Vector3D color;
	int health;
	int attack;
};

struct GeneratorConfig {
	Distribution distribType;
	UniformConfig uniform;
	GaussianConfig gaussian;

	float partMass;
	float genTime;
	int meanParts;
	int varParts;
	float emitRadius;

	physx::PxTransform emitTrans;
};