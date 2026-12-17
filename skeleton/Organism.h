#pragma once
#include "Particle.h"
struct ParticleConfig;
class Organism :
    public Particle
{
public:
    Organism() : Particle(), mHealth(0) {};

    int getHealth() { return mHealth; };

    void update(double dt) override;
    void configParticle(ParticleConfig& config) override;
protected:
    int mHealth;
};

