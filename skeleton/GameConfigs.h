#pragma once
#include "ParticleGenConfigs.h"
/// <summary>
/// Struct de las configuraciones iniciales del juego
/// </summary>
namespace gameConfigs
{
	const GeneratorConfig BACTERIA_GEN_1{
		GAUSSIAN, //Tipo de distribución
		UniformConfig{ // Configuración distribución uniforme
		},
		GaussianConfig{ // Configuración distribución gaussiana
			Vector3(-1, 0, 0), // dirección de velocidad media
			Vector3(0.1, 0.0001, 0.1), //desviación dirección velocidad
			10.f, // magnitud velocidad media
			0.1f, // desviación magnitud velocidad
			10.f, // media tiempo de vida
			1.f, // desviación tiempo de vida
			1.f, // media tamaño
			0.1f, // desviación tamaño
			0.1f, // media color rojo
			0.1f, // desviación color rojo
			0.8f, // media color verde
			0.1f, // desviación color verde
			0.2f, // media color azul
			0.1f, // desviación color azul
			7, // media salud
			1, // desviación salud
			2, // media ataque
			1, // desviación ataque
		},
		0.1f, // masa
		0.3f, // tiempo de generación
		5, // media de partículas
		2, // varianza de partículas
		1.f, //radio de emisión
		physx::PxTransform(Vector3(0,0,0)) //transform del emisor
	};

	const GeneratorConfig PETROL_GEN_1{
	GAUSSIAN, //Tipo de distribución
	UniformConfig{ // Configuración distribución uniforme
	},
	GaussianConfig{ // Configuración distribución gaussiana
		Vector3(0, 0, 0), // dirección de velocidad media
		Vector3(0.1, 0.0001, 0.1), //desviación dirección velocidad
		0.5f, // magnitud velocidad media
		0.1f, // desviación magnitud velocidad
		100000.f, // media tiempo de vida
		1.f, // desviación tiempo de vida
		1.f, // media tamaño
		0.1f, // desviación tamaño
		0.01f, // media color rojo
		0.01f, // desviación color rojo
		0.01f, // media color verde
		0.01f, // desviación color verde
		0.01f, // media color azul
		0.01f, // desviación color azul
		7, // media salud
		1, // desviación salud
		2, // media ataque
		1, // desviación ataque
	},
	0.1f, // masa
	0.3f, // tiempo de generación
	10, // media de partículas
	2, // varianza de partículas
	10.f, //radio de emisión
	physx::PxTransform(Vector3(-50,0,0)) //transform del emisor
	};
};

