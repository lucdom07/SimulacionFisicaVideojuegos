#include <iostream>
#include "Particle.h"
#include "../RenderUtils.hpp"
#include "ParticleGenConfigs.h"

Particle::Particle() : active(false), pose(physx::PxTransform(physx::PxVec3(Vector3D(0,0,0)))), lastPose(Vector3D(0, 0, 0)), 
	vel(Vector3D(0, 0, 0)), acc(Vector3D(0,0,0)), f(Vector3D()), mass(0.f), invMass(0.f), lifeTime(0), lTimer(0), initSize(0.f) {
	physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(0.0001f));
	renderItem = new RenderItem(shape, &pose, Vector4(0.f, 0.f, 0.f, 0.f));
};

Particle::Particle(Vector3D pos, Vector3D pvel, Vector3D color, float m, float life, float size, physx::PxGeometryType::Enum type) :
	active(true), pose(physx::PxTransform(physx::PxVec3(pos))), lastPose(pos), vel(pvel), acc(Vector3D(0, 0, 0)), mass(m), invMass(1/m), f(Vector3D()),
	lifeTime(life), lTimer(0), initSize(size) {
	physx::PxShape* shape = (type == physx::PxGeometryType::eSPHERE) ? 
		CreateShape(physx::PxSphereGeometry(size)) : CreateShape(physx::PxBoxGeometry(size, size, size));
	renderItem = new RenderItem(shape, &pose, Vector4(color.x, color.y, color.z, 1.0f));
};

Particle::Particle(Vector3D pos, Vector3D pvel, Vector3D color, float m, float life, float width, float height, float depth) :
active(true), pose(physx::PxTransform(physx::PxVec3(pos))), lastPose(pos), vel(pvel), acc(Vector3D(0, 0, 0)), mass(m), invMass(1 / m), f(Vector3D()),
lifeTime(life), lTimer(0), initSize(0) {
	physx::PxShape* shape = CreateShape(physx::PxBoxGeometry(width, height, depth));
	renderItem = new RenderItem(shape, &pose, Vector4(color.x, color.y, color.z, 1.0f));
};

Particle::~Particle() {
	if (renderItem) {
		renderItem->release();
		renderItem = nullptr;
	}
}

void Particle::update(double dt) {
	integrateSemiEuler(dt);
	countLifeTime(dt);
	decreaseOpacity(dt);
	decreaseSize(dt);
}

bool Particle::checkCollision(Particle* other) {
	if (!(active && other->isActive())) return false;
	renderItem->checkCollision(other->getRendeItem());
}

void Particle::cleanAcumulator() {
	f = Vector3D();
}

void Particle::acumulateForce(Vector3D F) {
	f += F;
}

void Particle::configParticle(ParticleConfig& config) {
	pose = physx::PxTransform(physx::PxVec3(config.pos));
	acc = Vector3D();
	lastPose = config.pos;
	vel = config.vel; 
	acc = Vector3D();
	initSize = config.size;
	lifeTime = config.life; 
	lTimer = 0;
	mass = config.mass;
	invMass = 1 / mass;

	if (renderItem) renderItem->release();
	physx::PxShape* sphereShape = CreateShape(physx::PxSphereGeometry(config.size));
	renderItem = new RenderItem(sphereShape, &pose, Vector4(config.color.x, config.color.y, config.color.z, 1.0f));
	active = true;
}

void Particle::integrateEuler(double t) {
	acc = f * invMass;
	pose.p = pose.p + physx::PxVec3(vel) * t;
	vel = vel + acc * t;
	vel = vel * pow(damping, t);
}

void Particle::integrateSemiEuler(double t) {
	acc = f * invMass;
	vel = vel + acc * t;
	vel = vel * pow(damping, t);
	pose.p = pose.p + physx::PxVec3(vel) * t;
}

void Particle::changeMass(float m) {
	mass += m;
}

void Particle::countLifeTime(double t) {
	if (!active) return;
	lTimer += t;
	if (lTimer >= lifeTime) {
		active = false;
		lTimer = 0;
	}
}

void Particle::decreaseOpacity(double t) {
	if (!active) return;
	float newOpac = renderItem->color.w - std::powf(t / lifeTime, 9);
	if (newOpac < 0.f) newOpac = 0;
	renderItem->color.w = newOpac;
}

void Particle::decreaseSize(double t) {
	if (!active) return;
	float newSize = renderItem->shape->getGeometry().sphere().radius - (t / lifeTime) * initSize;
	if (newSize < 0) newSize = 0.00001f;
	Vector4 currColor = renderItem->color;

	if (renderItem) renderItem->release();
	physx::PxShape* sphereShape = CreateShape(physx::PxSphereGeometry(newSize));
	renderItem = new RenderItem(sphereShape, &pose, currColor);
}

void Particle::deactivate() {
	active = false;
	lTimer = 0.f;
	if (renderItem) renderItem->release();
	physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(0.0001f));
	renderItem = new RenderItem(shape, &pose, Vector4(0.f, 0.f, 0.f, 0.f));
}