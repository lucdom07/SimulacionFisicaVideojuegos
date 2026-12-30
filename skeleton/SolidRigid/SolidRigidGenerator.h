#pragma once
#include <random>
#include "../Practica5/SolidoRigido.h"
#include "SRGenConfig.h"

class SolidRigidGenerator
{
public:
	SolidRigidGenerator(PxPhysics* physics, PxScene* scene, SRGenConfig& config);
	~SolidRigidGenerator() {};

	bool isActive() { return _active; };
	void setActive(bool state) { _active = state; };
	void setDensidad(float densidad);
	inline float getDensidad() const { return _densidad; }

	SolidoRigido* updateGenerator(float t);
protected:
	// Genera un nuevo solido en una posicion con dispersion uniforme y con una velocidad que sigue una
	// distribucion gaussiana (media y desviacion tipica definidas como constantes dentro de la funcion).
	SolidoRigido* gaussianGenSR();
	static SolidoRigido* crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax = -1.0f);

	PxPhysics* _physics;
	PxScene* _scene;

	bool _active;

	float _frecuencia; // segundos entre generaciones
	float _tiempoDesdeUltimo;
	float _densidad;
	float _massSR;
	int _meanSR;
	int _varSR;
	float _emitRadius;

	Vector3 _origen;
	Vector3 _dimSR;

	SRDistribution _distribType;
	SRUniformConfig _uniform;
	SRGaussianConfig _gaussian;

	std::mt19937 _rng;
	std::uniform_real_distribution<float> _u;
};

