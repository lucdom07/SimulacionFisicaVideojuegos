#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float k1, Vector3D dimArea, float k2)
{
	_centro = centro;
	_intensidad = intensidad;
	_k1 = k1;
	_k2 = k2;
	_windTrans = physx::PxTransform(Vector3(centro));
	if (dimArea.magnitude() <= 0.01f) {
		_renderItem = nullptr;
	}
	else {
		physx::PxShape* shape = CreateShape(physx::PxBoxGeometry(Vector3(dimArea)));
		_renderItem = new RenderItem(shape, &_windTrans, Vector4(0.f, 0.f, 0.f, 0.f));
	}
}

TorbellinoSR::~TorbellinoSR() {
	if (_renderItem) _renderItem->release();
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	// Si el sólido rígido no está en el área del torbellino, no se aplica la fuerza
	if (_renderItem && solido->getRenderItem() && !_renderItem->checkCollision(solido->getRenderItem())) return;
	
	physx::PxRigidDynamic* rb = solido->comprobarDinamico();
	Vector3 solPos = solido->getPosicion();
	Vector3 vel = Vector3(-(solPos.z - _centro.z), 50.f - (solPos.y - _centro.y), solPos.x - _centro.x) * _intensidad;
	Vector3 solVel = rb->getLinearVelocity();
	Vector3 windForce = (vel - solVel) * _k1 + (vel - solVel) * (vel - solVel).magnitude() * _k2;
	rb->addForce(windForce);
}
