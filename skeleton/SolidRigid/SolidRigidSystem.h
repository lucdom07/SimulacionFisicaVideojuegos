#pragma once
#include <vector>
#include <random>
#include <unordered_map>
#include "../Practica5/SolidoRigido.h"
#include "../Practica5/RegistroFuerzasSR.hpp"

class SolidoRigido;
class SolidRigidGenerator;
class RegistroFuerzasSR;
class SolidRigidSystem
{
public:
	SolidRigidSystem(PxPhysics* physics, PxScene* scene);
	~SolidRigidSystem();

	// Genera (si toca), aplica fuerzas y limpia los solidos muertos. Llamadlo cada frame antes de gScene->simulate().
	void update(float t);

	// Añade un solido creado fuera del sistema (p.ej. con una tecla) para que el sistema lo gestione:
	// lo registra con la gravedad y/o el viento SOLO si estan activos para el sistema (por defecto,
	// ninguno lo esta: un solido nuevo usa la gravedad automatica de PhysX hasta que activeis la manual).
	void agregar(SolidoRigido* solido);

	void addGenerator(SolidRigidGenerator* g);
	void addForce(GeneradorFuerzaSR* f);
	void activateGenerator(SolidRigidGenerator* g, bool activa);
	void activateForce(GeneradorFuerzaSR* f, bool active);

	inline const std::vector<SolidoRigido*>& getSolidos() const { return _solidos; }

	// Creacion de solidos rigidos (los generadores de fuerza solo se encargan de aplicarles fuerzas).
	static SolidoRigido* crearCajaEstatica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color);
	static SolidoRigido* crearCajaDinamicaInerciaManual(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float masa, Vector3 inercia, Vector4 color, float vidaMax = -1.0f);

protected:
	PxPhysics* _physics;
	PxScene* _scene;

	std::vector<SolidoRigido*> _solidos;
	std::vector<SolidRigidGenerator*> _gens;
	std::unordered_map<GeneradorFuerzaSR*, bool> _forces;

	RegistroFuerzasSR _registro;
};

