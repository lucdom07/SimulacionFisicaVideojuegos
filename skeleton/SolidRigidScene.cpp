#include <ctype.h>
#include "SolidRigidScene.h"

SolidRigidScene::SolidRigidScene()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
}

void SolidRigidScene::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
}