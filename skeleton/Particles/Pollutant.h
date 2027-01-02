#pragma once
#include "GameParticle.h"
struct ParticleConfig;
/// <summary>
/// Clase para los contaminantes del juego
/// </summary>
class Pollutant :
    public GameParticle
{
public:
    Pollutant(PollutantType type) : GameParticle(), mType(type) {};
    PollutantType getType() { return mType; };
private:
    PollutantType mType;
};

