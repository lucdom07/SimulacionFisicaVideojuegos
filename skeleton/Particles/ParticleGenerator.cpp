#include <random>
#include <algorithm>
#include "ParticleGenerator.h"

ParticleGenerator::ParticleGenerator(const GeneratorConfig& config) : 
	active(true), distribType(config.distribType), uniform(config.uniform), gaussian(config.gaussian), partMass(config.partMass),
	timer(0), genTime(config.genTime), meanParts(config.meanParts), varParts(config.varParts), 
	emitRadius(config.emitRadius), emitTrans(config.emitTrans)
{
}

void ParticleGenerator::update(double t, std::vector<ParticleConfig>& configs) {
	timer += t;
	if (timer >= genTime) {
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<> partsDistrib(-varParts, varParts);
		int nParts = (meanParts + partsDistrib(gen));
		for (int i = 0; i < nParts; i++) {
			generateNewPartConfigs(configs);
		}
		timer = 0.f;
	}
}

void ParticleGenerator::generateNewPartConfigs(std::vector<ParticleConfig>& configs) {
	(distribType == GAUSSIAN) ? configs.push_back(gaussianAttribs()) : configs.push_back(uniformAttribs());
}

ParticleConfig ParticleGenerator::uniformAttribs() {
	std::random_device rd;
	std::mt19937 gen(rd());	

	std::uniform_real_distribution<> dirXDistrib(uniform.minDir.x, uniform.maxDir.x);
	std::uniform_real_distribution<> dirYDistrib(uniform.minDir.y, uniform.maxDir.y);
	std::uniform_real_distribution<> dirZDistrib(uniform.minDir.z, uniform.maxDir.z);
	Vector3D dir(dirXDistrib(gen), dirYDistrib(gen), dirZDistrib(gen));

	std::uniform_real_distribution<> velDistrib(uniform.minVel, uniform.maxVel);
	std::uniform_real_distribution<> lifeDistrib(uniform.minLife, uniform.maxLife);
	std::uniform_real_distribution<> sizeDistrib(uniform.minSize, uniform.maxSize);
	std::uniform_real_distribution<> colorRDistrib(uniform.minColorR, uniform.maxColorR);
	std::uniform_real_distribution<> colorGDistrib(uniform.minColorG, uniform.maxColorG);
	std::uniform_real_distribution<> colorBDistrib(uniform.minColorB, uniform.maxColorB);
	std::uniform_real_distribution<> posDistrib(-emitRadius, emitRadius);

	Vector3D pPos(emitTrans.p.x + posDistrib(gen), emitTrans.p.y, emitTrans.p.z + posDistrib(gen));

	return ParticleConfig{ pPos, partMass, dir.normalize() * (float)velDistrib(gen), (float)lifeDistrib(gen), (float)sizeDistrib(gen),
		Vector3D((float)colorRDistrib(gen), (float)colorGDistrib(gen), (float)colorBDistrib(gen)) };
}

ParticleConfig ParticleGenerator::gaussianAttribs() {
	std::random_device rd;
	std::mt19937 gen(rd());

	std::normal_distribution<float> dirXDistrib(gaussian.meanDir.x, gaussian.stddevDir.x);
	std::normal_distribution<float> dirYDistrib(gaussian.meanDir.y, gaussian.stddevDir.y);
	std::normal_distribution<float> dirZDistrib(gaussian.meanDir.z, gaussian.stddevDir.z);
	Vector3D dir(dirXDistrib(gen), dirYDistrib(gen), dirZDistrib(gen));

	std::normal_distribution<float> velDistrib(gaussian.meanVel, gaussian.stddevVel);
	std::normal_distribution<float> lifeDistrib(gaussian.meanLife, gaussian.stddevLife);
	float life = lifeDistrib(gen);
	if (life < 0) life = 0.1f;
	std::normal_distribution<float> sizeDistrib(gaussian.meanSize, gaussian.stddevSize);
	float size = sizeDistrib(gen);
	if (size < 0) size = 0.1f;
	std::normal_distribution<float> colorRDistrib(gaussian.meanColorR, gaussian.stddevColorR);
	float r = colorRDistrib(gen);
	if (r < 0) r = 0.01f;
	std::normal_distribution<float> colorGDistrib(gaussian.meanColorG, gaussian.stddevColorG);
	float g = colorGDistrib(gen);
	if (g < 0) g = 0.01f;
	std::normal_distribution<float> colorBDistrib(gaussian.meanColorB, gaussian.stddevColorB);
	float b = colorBDistrib(gen);
	if (b < 0) b = 0.01f;
	std::normal_distribution<float> posDistrib(0, emitRadius);
	Vector3D pPos(emitTrans.p.x + posDistrib(gen), emitTrans.p.y, emitTrans.p.z + posDistrib(gen));

	int health = 0;
	if (gaussian.stddevHealth > 0) {
		std::normal_distribution<float> healthDistrib(gaussian.meanHealth, gaussian.stddevHealth);
		health = std::roundf(healthDistrib(gen));
	}

	int attack = 0;
	if (gaussian.stddevAttack > 0) {
		std::normal_distribution<float> attackDistrib(gaussian.meanAttack, gaussian.stddevAttack);
		attack = std::roundf(attackDistrib(gen));
	}

	return ParticleConfig{ pPos, partMass, dir.normalize() * velDistrib(gen), life, size,
		Vector3D(r, g, b), health, attack };
}