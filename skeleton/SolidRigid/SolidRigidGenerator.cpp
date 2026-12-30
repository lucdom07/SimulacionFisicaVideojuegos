#include "SolidRigidGenerator.h"

SolidRigidGenerator::SolidRigidGenerator(PxPhysics* physics, PxScene* scene, SRGenConfig& config) : _u(-1.0f, 1.0f), _physics(physics),
_scene(scene), _frecuencia(config.genTime), _tiempoDesdeUltimo(0.0f), _densidad(config.density), _massSR(config.mass),_meanSR(config.meanSR),
_varSR(config.varSR), _emitRadius(config.emitRadius), _origen(config.origin), _dimSR(config.dim),
_distribType(config.distribType), _gaussian(config.gaussian), _uniform(config.uniform)
{
}

void SolidRigidGenerator::setDensidad(float densidad)
{
	_densidad = densidad > 0.05f ? densidad : 0.05f;
}

SolidoRigido* SolidRigidGenerator::updateGenerator(float t) {
	_tiempoDesdeUltimo += t;
	if (_active && _tiempoDesdeUltimo > _frecuencia) {
		_tiempoDesdeUltimo = 0.0f;
		return gaussianGenSR();
	}
	return nullptr;
}

SolidoRigido* SolidRigidGenerator::gaussianGenSR()
{
	std::normal_distribution<float> posDistrib(0.f, _emitRadius);

	Vector3 pos = _origen + Vector3(posDistrib(_rng), 0.0f, posDistrib(_rng));

	std::normal_distribution<float> dirXDistrib(_gaussian.meanDir.x, _gaussian.stddevDir.x);
	std::normal_distribution<float> dirYDistrib(_gaussian.meanDir.y, _gaussian.stddevDir.y);
	std::normal_distribution<float> dirZDistrib(_gaussian.meanDir.z, _gaussian.stddevDir.z);
	Vector3D dir(dirXDistrib(_rng), dirYDistrib(_rng), dirZDistrib(_rng));

	std::normal_distribution<float> velDistrib(_gaussian.meanVel, _gaussian.stddevVel);
	std::normal_distribution<float> lifeDistrib(_gaussian.meanLife, _gaussian.stddevLife);
	float life = lifeDistrib(_rng);
	if (life < 0) life = 0.1f;
	std::normal_distribution<float> colorRDistrib(_gaussian.meanColorR, _gaussian.stddevColorR);
	float r = colorRDistrib(_rng);
	if (r < 0) r = 0.01f;
	std::normal_distribution<float> colorGDistrib(_gaussian.meanColorG, _gaussian.stddevColorG);
	float g = colorGDistrib(_rng);
	if (g < 0) g = 0.01f;
	std::normal_distribution<float> colorBDistrib(_gaussian.meanColorB, _gaussian.stddevColorB);
	float b = colorBDistrib(_rng);
	if (b < 0) b = 0.01f;

	SolidoRigido* nuevo = crearCajaDinamica(_physics, _scene, PxTransform(pos), _dimSR, _densidad, Vector4(r, g, b, 1.f), life);
	nuevo->comprobarDinamico()->setLinearVelocity(Vector3(dir.normalize()) * velDistrib(_rng));

	return nuevo;
}

SolidoRigido* SolidRigidGenerator::crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax)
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