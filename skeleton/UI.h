#pragma once
#include <vector>
#include <string>

/// <summary>
/// Clase que maneja la interfaz de ImGUI
/// </summary>

class ParticleSystem;
class ParticleGenerator;
class UI
{
public:
	struct OrganismButton {
		std::string text;
		ParticleSystem* system;
		ParticleGenerator* generator;
	};
	void draw();
	void addOrganismButton(std::string t, ParticleSystem* s, ParticleGenerator* g);
	std::vector<OrganismButton> organismsButtons;
};

