#pragma once
#include "GeneradorFuerzaSR.h"

// Fuerza proporcional a la velocidad del solido relativa al aire (a mayor diferencia de velocidad, mas empuje).
class VientoSR : public GeneradorFuerzaSR {
public:
	VientoSR(Vector3D pos, Vector3 vel, float k1, Vector3D dimArea = Vector3D(), float k2 = 0.f);
	~VientoSR();

	void updateForce(SolidoRigido* solido) override;

	inline void setVelocidad(Vector3 v) { _vel = v; }
	inline Vector3 getVelocidad() const { return _vel; }

protected:
	RenderItem* _renderItem;
	physx::PxTransform _windTrans;

	Vector3 _vel;
	float _k1;
	float _k2;
};
