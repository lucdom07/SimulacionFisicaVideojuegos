#include "AestheticSRScene.h"

AestheticSRScene::AestheticSRScene()
{
	_sistema = nullptr;
	_suelo = nullptr;
}

void AestheticSRScene::init(PxPhysics* physics, PxScene* scene)
{
	SolidRigidScene::init(physics, scene);
	_sistema = new RigidSolidSystem(physics, scene);
	//_suelo = createFloor(_physics, _scene, PxTransform(Vector3(0.0f, 0.0f, 0.0f)), Vector3(20.0f, 0.5f, 20.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
}

void AestheticSRScene::update(float t)
{
	if (!_activa) return;
	_sistema->update(t);
}

void AestheticSRScene::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
}

void AestheticSRScene::keyPress(unsigned char key)
{
	switch (toupper(key)) {
	case 'Y':
		_activa = !_activa;
		break;
	case '0':
		if (!_activa) break;
		delete _sistema;
		delete _suelo;
		_sistema = new RigidSolidSystem(_physics, _scene);
		_suelo = nullptr;
		break;
	default:
		break;
	}
}

SolidoRigido* AestheticSRScene::createFloor(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color) {
	// Genero un solido rigido estatico (SR) de Physx segun lo visto en la teoria.
	PxRigidStatic* actor = physics->createRigidStatic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	scene->addActor(*actor);

	// Genero un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	return new SolidoRigido(actor, ri, "suelo", -1.0f);
}