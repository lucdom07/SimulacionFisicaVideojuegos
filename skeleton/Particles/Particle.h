#pragma once
#include "PxPhysicsAPI.h"
#include "../Vector3D.h"
struct ParticleConfig;
class RenderItem;
/// <summary>
/// Clase de las partículas
/// </summary>
class Particle
{
public:
	Particle();
	Particle(Vector3D pos, Vector3D pvel, Vector3D color, float m, float life, float size, physx::PxGeometryType::Enum type = physx::PxGeometryType::eSPHERE);
	Particle(Vector3D pos, Vector3D pvel, Vector3D color, float m, float life, float width, float height, float depth);
	virtual ~Particle();

	float getMass() { return mass; };
	physx::PxVec3 getPos() { return pose.p; };
	Vector3D getVel() { return vel; };
	RenderItem* getRendeItem() { return renderItem; };
	bool isActive() { return active; };

	virtual void configParticle(ParticleConfig& config);
	virtual void update(double dt);
	bool checkCollision(Particle* other);
	virtual void onCollision(Particle* other) {};
	void cleanAcumulator();
	void acumulateForce(Vector3D F);
	void integrateEuler(double t);
	virtual void integrateSemiEuler(double t);
	void deactivate();

	void changeMass(float m);
protected:
	// Suma el delta time al contador de tiempo de vida de la partícula
	void countLifeTime(double t);
	void decreaseOpacity(double t);
	void decreaseSize(double t);

	//indica si la partícula está activa
	bool active;

	Vector3D vel;
	Vector3D acc;
	//acumulador de fuerzas
	Vector3D f;

	float mass;
	float invMass;
	const float damping = 0.99f;
	float initSize;
	float lifeTime;
	float lTimer;

	physx::PxTransform pose;
	Vector3D lastPose;	

	RenderItem* renderItem;
};

