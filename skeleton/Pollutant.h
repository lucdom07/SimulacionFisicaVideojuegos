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
    Pollutant() : GameParticle() {};

    void onCollision() override;
};

