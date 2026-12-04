#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float k1, float k2)
{
	_centro = centro;
	_intensidad = intensidad;
	_k1 = k1;
	_k2 = k2;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2
	physx::PxRigidDynamic* rb = solido->comprobarDinamico();
	Vector3 solPos = solido->getPosicion();
	Vector3 vel = Vector3(-(solPos.z - _centro.z), 50.f - (solPos.y - _centro.y), solPos.x - _centro.x) * _intensidad;
	Vector3 solVel = rb->getLinearVelocity();
	Vector3 windForce = (vel - solVel) * _k1 + (vel - solVel) * (vel - solVel).magnitude() * _k2;
	rb->addForce(windForce);
}
