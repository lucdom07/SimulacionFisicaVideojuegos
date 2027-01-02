#pragma once
#include "GameParticle.h"

struct ParticleConfig;
/// <summary>
/// Clase para los organismos del juego
/// </summary>
class Organism :
    public GameParticle
{
public:
    Organism(OrganismType type, PollutantType target) : GameParticle(), mCanEat(false), mType(type), mTarget(target) {};

    OrganismType getType() { return mType; };
    void setEatingState(bool val) { mCanEat = val; };

    void onCollision(Particle* other) override;
    void configParticle(ParticleConfig& config) override;
private:
    bool mCanEat;
    OrganismType mType;
    PollutantType mTarget;
};

