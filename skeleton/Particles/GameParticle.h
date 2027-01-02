#pragma once
#include "Particle.h"
/// <summary>
/// Clase para las partículas que representan microorganismos (bacterias, hongos, algas, etc.) y contaminantes
/// </summary>
class GameParticle :
    public Particle
{
public:

    enum OrganismType { PSEUDOMONAS, IDEONELLA, BACT_DESNIT };
    enum PollutantType { DIESEL, PLASTICO, NITRATOS };

    GameParticle() : Particle(), mHealth(0), mAttack(0) {};

    int getHealth() { return mHealth; };
    int getAttack() { return mAttack; };

    void configParticle(ParticleConfig& config) override;
    void receiveDamage(int damage);

protected:
    int mHealth;
    int mAttack;
};

