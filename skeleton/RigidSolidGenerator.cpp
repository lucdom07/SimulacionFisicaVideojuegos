#include "RigidSolidGenerator.h"

RigidSolidGenerator::RigidSolidGenerator(PxPhysics* physics, PxScene* scene) : _u(-1.0f, 1.0f)
{
	_physics = physics;
	_scene = scene;

	_frecuencia = 1.0f;
	_tiempoDesdeUltimo = 0.0f;
	_densidad = 1.0f;

	_origen = Vector3(0.0f, 20.0f, 0.0f);
	_velocidadMedia = Vector3(0.0f, 0.0f, 0.0f);
}

void RigidSolidGenerator::setDensidad(float densidad)
{
	_densidad = densidad > 0.05f ? densidad : 0.05f;
}

SolidoRigido* RigidSolidGenerator::updateGenerator(float t) {
	_tiempoDesdeUltimo += t;
	if (_active && _tiempoDesdeUltimo > _frecuencia) {
		_tiempoDesdeUltimo = 0.0f;
		return generadorSR();
	}
	return nullptr;
}

SolidoRigido* RigidSolidGenerator::generadorSR()
{
	// Probad a cambiar estas dos constantes para ver como afecta.
	const float media = 0.0f;
	const float desviacion = 2.0f;
	std::normal_distribution<float> gauss(media, desviacion);

	Vector3 pos = _origen + Vector3(_u(_rng), 0.0f, _u(_rng)) * 5.0f;
	Vector3 vel = _velocidadMedia + Vector3(gauss(_rng), gauss(_rng), gauss(_rng));
	Vector4 color(0.2f, 0.6f, 1.0f, 1.0f);

	SolidoRigido* nuevo = crearCajaDinamica(_physics, _scene, PxTransform(pos), Vector3(1.0f, 1.0f, 1.0f), _densidad, color, 15.0f);
	nuevo->comprobarDinamico()->setLinearVelocity(vel);

	return nuevo;
}

SolidoRigido* RigidSolidGenerator::crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax)
{
	// Creamos el solido rigido (SR) de Physx segun lo visto en la teoria.
	PxRigidDynamic* actor = physics->createRigidDynamic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	PxRigidBodyExt::updateMassAndInertia(*actor, densidad);
	actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true); // Si queremos usar la nuestra desactivar
	scene->addActor(*actor);

	// Generamos un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	return new SolidoRigido(actor, ri, "caja", vidaMax);
}