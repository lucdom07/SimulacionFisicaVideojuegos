#pragma once
#include <random>
#include "../Practica5/SolidoRigido.h"

class SolidRigidGenerator
{
public:
	SolidRigidGenerator(PxPhysics* physics, PxScene* scene, 
						Vector3 origin = Vector3(), Vector3 meanVel = Vector3(), float freq = 1.f, float dens = 1.f);
	~SolidRigidGenerator() {};

	bool isActive() { return _active; };
	void setActive(bool state) { _active = state; };
	void setDensidad(float densidad);
	inline float getDensidad() const { return _densidad; }

	SolidoRigido* updateGenerator(float t);
protected:
	// Genera un nuevo solido en una posicion con dispersion uniforme y con una velocidad que sigue una
	// distribucion gaussiana (media y desviacion tipica definidas como constantes dentro de la funcion).
	SolidoRigido* generadorSR();
	static SolidoRigido* crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax = -1.0f);

	PxPhysics* _physics;
	PxScene* _scene;

	bool _active;

	float _frecuencia; // segundos entre generaciones
	float _tiempoDesdeUltimo;
	float _densidad;

	Vector3 _origen;
	Vector3 _velocidadMedia;

	std::mt19937 _rng;
	std::uniform_real_distribution<float> _u;

};

