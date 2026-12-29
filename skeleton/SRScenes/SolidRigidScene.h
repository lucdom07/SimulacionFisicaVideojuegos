#pragma once
#include "../Practica5/SolidoRigido.h"
#include "../SolidRigid/SolidRigidSystem.h"

/// <summary>
/// Clase base de escena de sólidos rígidos para facilitar el manejo de escenas de este tipo
/// </summary>
class SolidRigidScene
{
public:
	SolidRigidScene();
	virtual ~SolidRigidScene() {};

	void setActive(bool act) { _active = act; };

	virtual void init(PxPhysics* physics, PxScene* scene);

	// Monta la escena con los elementos iniciales
	virtual void start() {};
	virtual void update(float t) {};
	virtual void cleanup() {};
	virtual void keyPress(unsigned char key) {};

protected:
	bool _active;
	PxPhysics* _physics;
	PxScene* _scene;
};

