#include "AestheticSRScene.h"
#include "../SolidRigid/SolidRigidGenerator.h"
#include "../Practica5/TorbellinoSR.h"
#include "../Practica5/VientoSR.h"

AestheticSRScene::AestheticSRScene()
{
	_sistema = nullptr;
	_suelo = nullptr;
}

void AestheticSRScene::start() {
	_sistema = new SolidRigidSystem(_physics, _scene);
	_suelo = createFloor(_physics, _scene, PxTransform(Vector3(0.0f, -1.0f, 0.0f)), Vector3(500.0f, 0.5f, 500.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
	_sistema->addGenerator(new SolidRigidGenerator(_physics, _scene, Vector3(), Vector3(0, 0, 0), 0.2f));
	TorbellinoSR* t = new TorbellinoSR(Vector3(-50, 0, 0), 2.f, 1.f, Vector3D(1000.f, 1500.f, 1000.f));
	_sistema->addForce(t);
	_SRforces.push_back(t);
	VientoSR* v = new VientoSR(Vector3(), Vector3(-20.f, 0.f, 0.f), 10.f, Vector3D(100.f, 50.f, 50.f));
	_sistema->addForce(v);
	_SRforces.push_back(v);
}

void AestheticSRScene::update(float t)
{
	if (!_active) return;
	_sistema->update(t);
}

void AestheticSRScene::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	for (auto f : _SRforces) delete f;
	_SRforces.clear();
}

void AestheticSRScene::keyPress(unsigned char key)
{
	switch (toupper(key)) {
	case '0':
		if (!_active) break;
		cleanup();
		start();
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