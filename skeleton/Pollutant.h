#pragma once
#include "Particle.h"
struct ParticleConfig;
class Pollutant :
    public Particle
{
public:
    Pollutant() : Particle() {};

    void update(double dt) override;
    void onCollision() override;
};

