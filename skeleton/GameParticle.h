#pragma once
#include "Particle.h"
/// <summary>
/// Clase para las partículas que representan microorganismos (bacterias, hongos, algas, etc.) y contaminantes
/// </summary>
class GameParticle :
    public Particle
{
public:
    GameParticle() : Particle(), mHealth(0), mAttack(0) {};

    int getHealth() { return mHealth; };
    int getAttack() { return mAttack; };

    void update(double dt) override;
    void configParticle(ParticleConfig& config) override;
protected:
    int mHealth;
    int mAttack;
};

