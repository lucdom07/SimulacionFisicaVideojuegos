#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include "GameConfigs.h"
/// <summary>
/// Clase que maneja la interfaz de ImGUI
/// </summary>
class LevelScene;
class ParticleSystem;
class ParticleGenerator;
class UI
{
public:
	UI(LevelScene* scene) : mScene(scene) {};
	~UI() {};
	struct OrganismButton {
		std::string text;
		ParticleSystem* system;
		ParticleGenerator* generator;
	};
	void draw();
	void addOrganism(std::string t, ParticleSystem* s, ParticleGenerator* g);
private:
	void addOrganismButton(std::string t, ParticleSystem* s, ParticleGenerator* g);

	LevelScene* mScene;

	std::unordered_map<std::string, std::pair<ParticleSystem*, ParticleGenerator*>> orgSys;
	std::vector<OrganismButton> organismsButtons;
};

