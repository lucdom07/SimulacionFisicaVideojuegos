#pragma once
#include "GeneradorFuerzaSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public GeneradorFuerzaSR {
public:
	TorbellinoSR(Vector3 centro, float intensidad, float k1, Vector3D dimArea = Vector3D(), float k2 = 0.f);
	~TorbellinoSR();
	void updateForce(SolidoRigido* solido) override;

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }

protected:
	RenderItem* _renderItem;
	physx::PxTransform _windTrans;

	Vector3 _centro;
	float _intensidad;
	float _k1;
	float _k2;
};
