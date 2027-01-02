#pragma once
#include "./Particles/ParticleGenConfigs.h"
/// <summary>
/// Struct de las configuraciones iniciales del juego
/// </summary>
namespace gameConfigs
{
	// struct de las condiciones ambientales del nivel
	struct Ambience {
		float oxygen;
	};

	// struct de intervalos de condiciones ambientales
	struct AmbienceIntervals {
		std::pair<float, float> oxygenInter;
	};

	// ORGANISMOS
	const GeneratorConfig BACTERIA_GEN_1{
		GAUSSIAN, //Tipo de distribución
		UniformConfig{ // Configuración distribución uniforme
		},
		GaussianConfig{ // Configuración distribución gaussiana
			Vector3(0, 0, 0), // dirección de velocidad media
			Vector3(1, 0.0001, 1), //desviación dirección velocidad
			3.f, // magnitud velocidad media
			0.1f, // desviación magnitud velocidad
			5.f, // media tiempo de vida
			1.f, // desviación tiempo de vida
			0.5f, // media tamaño
			0.1f, // desviación tamaño
			0.1f, // media color rojo
			0.1f, // desviación color rojo
			0.8f, // media color verde
			0.1f, // desviación color verde
			0.2f, // media color azul
			0.1f, // desviación color azul
			2, // media salud
			0.1, // desviación salud
			1, // media ataque
			0.1 // desviación ataque
		},
		0.01f, // masa
		0.3f, // tiempo de generación
		5, // media de partículas
		2, // varianza de partículas
		1.f, //radio de emisión
		physx::PxTransform(Vector3(10,0,0)) //transform del emisor
	};

	const AmbienceIntervals BACTERIA_1_INTER{
		{ 20.f, 30.f } // oxígeno
	};

	// CONTAMINANTES
	const GeneratorConfig PETROL_GEN_1{
		GAUSSIAN, //Tipo de distribución
		UniformConfig{ // Configuración distribución uniforme
		},
		GaussianConfig{ // Configuración distribución gaussiana
			Vector3(0, 0, 0), // dirección de velocidad media
			Vector3(0.1, 0.0001, 0.1), //desviación dirección velocidad
			0.1f, // magnitud velocidad media
			0.1f, // desviación magnitud velocidad
			100000000.f, // media tiempo de vida
			1.f, // desviación tiempo de vida
			1.f, // media tamaño
			0.1f, // desviación tamaño
			0.001f, // media color rojo
			0.001f, // desviación color rojo
			0.001f, // media color verde
			0.001f, // desviación color verde
			0.001f, // media color azul
			0.001f, // desviación color azul
			1, // media salud
			0.1 // desviación salud
		},
		10.f, // masa
		0.3f, // tiempo de generación
		10, // media de partículas
		2, // varianza de partículas
		10.f, //radio de emisión
		physx::PxTransform(Vector3(-60,0,0)) //transform del emisor
	};
};

