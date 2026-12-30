#pragma once
#include "PxPhysicsAPI.h"
#include "../core.hpp"
#include "../Vector3D.h"

enum SRDistribution { UNIFORM, GAUSSIAN };


struct SRUniformConfig {
	Vector3D minDir;
	Vector3D maxDir;

	float minVel;
	float maxVel;

	float minLife;
	float maxLife;

	float minColorR;
	float maxColorR;

	float minColorG;
	float maxColorG;

	float minColorB;
	float maxColorB;
};

struct SRGaussianConfig {
	Vector3D meanDir;
	Vector3D stddevDir;

	float meanVel;
	float stddevVel;

	float meanLife;
	float stddevLife;

	float meanColorR;
	float stddevColorR;

	float meanColorG;
	float stddevColorG;

	float meanColorB;
	float stddevColorB;
};

struct SRGenConfig {
	SRDistribution distribType;
	SRUniformConfig uniform;
	SRGaussianConfig gaussian;

	float mass;
	float density;
	float genTime;
	int meanSR;
	int varSR;
	float emitRadius;

	Vector3 origin;
	Vector3 dim;
};