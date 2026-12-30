#include "AestheticSRScene.h"
#include "../SolidRigid/SolidRigidGenerator.h"
#include "../Practica5/TorbellinoSR.h"
#include "../Practica5/VientoSR.h"
#include "math.h"

AestheticSRScene::AestheticSRScene()
{
	_sistema = nullptr;
	_suelo = nullptr;
	_quat = nullptr;
}

void AestheticSRScene::start() {
	_sistema = new SolidRigidSystem(_physics, _scene);
	_suelo = createStaticSR(_physics, _scene, PxTransform(Vector3(0.0f, -1.0f, 0.0f)), Vector3(500.0f, 0.5f, 500.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
	_quat = createStaticSR(_physics, _scene, PxTransform(Vector3(0.0f, 5.0f, 0.0f), PxQuat(std::cos(45.f * (std::_Pi_val/ 180.f)), 0.f, 0.f, std::sin(45.f * (std::_Pi_val / 180.f)))), Vector3(10.0f, 0.5f, 10.0f), Vector4(0.9f, 0.6f, 0.6f, 1.0f));
	SRGenConfig gen1Config = SRGenConfig{
		GAUSSIAN,
		SRUniformConfig{},
		SRGaussianConfig{
			Vector3D(), // media dirección
			Vector3D(0.001, 0.001, 0.001),
			0.f, // media vel
			0.0001f,
			15.f, // media vida
			0.1f,
			0.9f, // media rojo
			0.01f,
			0.6f, // media verde
			0.01f,
			0.3f, // media azul
			0.01f
		},
		5000.f, // masa
		1000.f, // densidad
		0.3f, // frecuencia
		1, // media sr
		0, // varianza sr
		20.f, // radio
		Vector3(), // origen
		Vector3(10.f, 10.f, 10.f) // dimensiones sr
	};
	_sistema->addGenerator(new SolidRigidGenerator(_physics, _scene, gen1Config));
	SRGenConfig gen2Config = SRGenConfig{
	GAUSSIAN,
	SRUniformConfig{},
	SRGaussianConfig{
		Vector3D(), // media dirección
		Vector3D(0.001, 0.001, 0.001),
		0.f, // media vel
		0.0001f,
		15.f, // media vida
		0.1f,
		0.9f, // media rojo
		0.1f,
		0.9f, // media verde
		0.1f,
		0.9f, // media azul
		0.1f
	},
	50.f, // masa
	1.f, // densidad
	0.3f, // frecuencia
	1, // media sr
	0, // varianza sr
	20.f, // radio
	Vector3(-50, 0, 0), // origen
	Vector3(2.f, 5.f, 2.f) // dimensiones sr
	};
	_sistema->addGenerator(new SolidRigidGenerator(_physics, _scene, gen2Config));
	TorbellinoSR* t = new TorbellinoSR(Vector3(-50, 0, 0), 10.f, 1.f, Vector3D(1000.f, 1500.f, 1000.f));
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
	delete _quat; _quat = nullptr;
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

SolidoRigido* AestheticSRScene::createStaticSR(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color) {
	// Genero un solido rigido estatico (SR) de Physx segun lo visto en la teoria.
	PxRigidStatic* actor = physics->createRigidStatic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	scene->addActor(*actor);

	// Genero un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	return new SolidoRigido(actor, ri, "suelo", -1.0f);
}