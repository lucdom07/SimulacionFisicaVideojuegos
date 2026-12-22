#include "RigidSolidSystem.h"
#include "RigidSolidGenerator.h"

RigidSolidSystem::RigidSolidSystem(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
}

RigidSolidSystem::~RigidSolidSystem()
{
	for (auto s : _solidos) delete s;
	_solidos.clear();
}

void RigidSolidSystem::update(float t)
{
	
	for (RigidSolidGenerator* g : _gens) {
		if (g->isActive()) {
			SolidoRigido* s = g->updateGenerator(t);
			if (s) agregar(s);
		}
	}

	// Aplica todas las fuerzas registradas (gravedad, viento, torbellino) ANTES de que main.cpp
	// llame a gScene->simulate(), para que PhysX las tenga en cuenta en este paso.
	_registro.updateForces();

	for (auto it = _solidos.begin(); it != _solidos.end();) {
		(*it)->actualizarVida(t);
		if ((*it)->debeMorir() || (*it)->getPosicion().y < -50.0f) {
			_registro.deleteSolidoRegistry(*it);
			delete* it;
			it = _solidos.erase(it);
		}
		else {
			++it;
		}
	}
}

void RigidSolidSystem::agregar(SolidoRigido* solido)
{
	_solidos.push_back(solido);
	for (auto [force, active] : _forces) {
		if (active) _registro.addRegistry(force, solido);
	}
}

void RigidSolidSystem::addGenerator(RigidSolidGenerator* g) {
	_gens.push_back(g);
}

void RigidSolidSystem::addForce(GeneradorFuerzaSR* f) {
	_forces.insert({ f, true });
}

void RigidSolidSystem::activateGenerator(RigidSolidGenerator* g, bool activa)
{
	g->setActive(activa);
}

void RigidSolidSystem::activateForce(GeneradorFuerzaSR* f, bool activa)
{
	_forces[f] = activa;
}