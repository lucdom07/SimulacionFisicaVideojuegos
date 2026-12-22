#pragma once
#include "Practica5/SolidoRigido.h"
#include "RigidSolidSystem.h"

class SolidRigidScene
{
public:
	SolidRigidScene();
	~SolidRigidScene() {};

	virtual void init(PxPhysics* physics, PxScene* scene);
	virtual void update(float t) {};
	virtual void cleanup() {};
	virtual void keyPress(unsigned char key) {};

protected:
	bool _activa;
	PxPhysics* _physics;
	PxScene* _scene;
};

