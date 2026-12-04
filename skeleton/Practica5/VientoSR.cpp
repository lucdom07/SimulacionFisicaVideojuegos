#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel, float k1, float k2)
{
	_vel = vel;
	_k1 = k1;
	_k2 = k2;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.
	physx::PxRigidDynamic* rb = solido->comprobarDinamico();
	Vector3 solVel = rb->getLinearVelocity();
	Vector3 windForce = (_vel - solVel) * _k1 + _k2 *  (_vel - solVel).magnitude() * (_vel - solVel);
	rb->addForce(windForce);
}
