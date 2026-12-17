#pragma once
#include "GameParticle.h"
/// <summary>
/// Clase para los organismos del juego
/// </summary>
struct ParticleConfig;
class Organism :
    public GameParticle
{
public:
    Organism() : GameParticle() {};
};

