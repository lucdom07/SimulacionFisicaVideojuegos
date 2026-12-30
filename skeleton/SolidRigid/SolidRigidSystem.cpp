#include "SolidRigidSystem.h"
#include "SolidRigidGenerator.h"

SolidRigidSystem::SolidRigidSystem(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
	_registro = RegistroFuerzasSR();
}

SolidRigidSystem::~SolidRigidSystem()
{
	for (auto s : _solidos) delete s;
	_solidos.clear();
	for (auto g : _gens) delete g;
	_gens.clear();
}

void SolidRigidSystem::update(float t)
{
	
	for (SolidRigidGenerator* g : _gens) {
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

void SolidRigidSystem::agregar(SolidoRigido* solido)
{
	_solidos.push_back(solido);
	for (auto [force, active] : _forces) {
		if (active) _registro.addRegistry(force, solido);
	}
}

void SolidRigidSystem::addGenerator(SolidRigidGenerator* g) {
	_gens.push_back(g);
}

void SolidRigidSystem::addForce(GeneradorFuerzaSR* f) {
	_forces.insert({ f, true });
}

void SolidRigidSystem::activateGenerator(SolidRigidGenerator* g, bool activa)
{
	g->setActive(activa);
}

void SolidRigidSystem::activateForce(GeneradorFuerzaSR* f, bool activa)
{
	_forces[f] = activa;
}