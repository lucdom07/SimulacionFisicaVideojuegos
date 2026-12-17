#pragma once
#include <vector>
class Particle;
class CollisionSystem
{
public:
	CollisionSystem() {};
	~CollisionSystem() {};
	void registerPair(Particle* a, Particle* b);
	void checkCollision();
private:
	std::vector<std::pair<Particle*, Particle*>> registry;
};

