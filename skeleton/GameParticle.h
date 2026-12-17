#pragma once
#include "Particle.h"
/// <summary>
/// Clase para las partículas que representan microorganismos (bacterias, hongos, algas, etc.) y contaminantes
/// </summary>
struct ParticleConfig;
class GameParticle :
    public Particle
{
public:
    GameParticle() : Particle(), mHealth(0) {};

    int getHealth() { return mHealth; };

    void update(double dt) override;
    void configParticle(ParticleConfig& config) override;
    void onCollision() override;
protected:
    void deactivate();

    int mHealth;
};

