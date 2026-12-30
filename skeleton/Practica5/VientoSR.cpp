#include "VientoSR.h"

VientoSR::VientoSR(Vector3D pos,Vector3 vel, float k1, Vector3D dimArea, float k2)
{
	_vel = vel;
	_k1 = k1;
	_k2 = k2;
	_windTrans = physx::PxTransform(Vector3(pos));
	if (dimArea.magnitude() <= 0.01f) {
		_renderItem = nullptr;
	}
	else {
		physx::PxShape* shape = CreateShape(physx::PxBoxGeometry(Vector3(dimArea)));
		_renderItem = new RenderItem(shape, &_windTrans, Vector4(0.f, 0.f, 0.f, 0.f));
	}
}

VientoSR::~VientoSR() {
	if (_renderItem) _renderItem->release();
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// Si el sólido rígido no está en el área del viento, no se aplica la fuerza
	if (_renderItem && solido->getRenderItem() && !_renderItem->checkCollision(solido->getRenderItem())) return;

	physx::PxRigidDynamic* rb = solido->comprobarDinamico();
	Vector3 solVel = rb->getLinearVelocity();
	Vector3 windForce = (_vel - solVel) * _k1 + _k2 *  (_vel - solVel).magnitude() * (_vel - solVel);
	rb->addForce(windForce);
}
