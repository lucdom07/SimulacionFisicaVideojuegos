#pragma once
#include "GeneradorFuerzaSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public GeneradorFuerzaSR {
public:
	TorbellinoSR(Vector3 centro = Vector3(5.f, 0.0f, 0.0f), float intensidad = 1.0f, float k1 = 1.f, float k2 = 0.f);

	void updateForce(SolidoRigido* solido) override;

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }

protected:
	Vector3 _centro;
	float _intensidad;
	float _k1;
	float _k2;
};
