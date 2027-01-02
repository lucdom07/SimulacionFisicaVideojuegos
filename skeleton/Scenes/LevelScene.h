#pragma once
#include "Scene.h"
#include "RenderUtils.hpp"
#include "UI.h"
#include "../Particles/ParticleSystem.h"
#include "../Particles/ParticleGenerator.h"
#include "GameConfigs.h"
#include "CollisionSystem.h"
#include "../Particles/Organism.h"
#include <vector>
#include <iostream>

/// <summary>
/// Clase base para las escenas de nivel
/// </summary>
class LevelScene : public Scene {
public:
    explicit LevelScene(std::string name) : Scene(std::move(name)), mUI(nullptr), mCollSys(nullptr) {
    }

    gameConfigs::Ambience& getAmbience() { return mAmbience; };

    void init() override {
        mUI = new UI(this);
        mCollSys = new CollisionSystem();
        mAmbience = { 0.f };
    }

    void update(double dt) override {
        for (ParticleSystem* s : mPartSystems) {
            s->update(dt);
        }
        mCollSys->checkCollision();
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        
    }

    void cleanup() override {
        for (ParticleSystem* p : mPartSystems) {
            delete p;
        }
        delete mCollSys;
        delete mUI;
    }


    void drawIMGUI() override {
        if (mUI)
        {
            mUI->draw();
        }
    }

    void addOrganismToScene(std::string name, ParticleSystem* sys, ParticleGenerator* gen) {
        sys->addParticleGen(gen);
        sys->setParticleGenState(gen, false);
        mPartSystems.push_back(sys);
        mOrgSys.push_back(sys);
        mOrgGens.push_back(gen);
        mEatingStates.push_back(false);
        mUI->addOrganism(name, sys, gen);
    }

    void addPollutantToScene(ParticleSystem* sys, ParticleGenerator* gen) {
        sys->addParticleGen(gen);
        sys->setParticleGenState(gen, false);
        mPartSystems.push_back(sys);
        mPolSys.push_back(sys);
        mPolGens.push_back(gen);
    }

    void registerCollisionPairs(std::vector<Particle*>& partsA, std::vector<Particle*>& partsB) {
        for (Particle* a : partsA) {
            for (Particle* b : partsB) {
                mCollSys->registerPair(a, b);
            }
        }
    }

    virtual void checkNewAmbience() {

    }

    void checkIfStateChanged(bool newState, int sysIndex) {
        // Si los cambios ambientales no afectan al estado de la bacteria, salimos y evitamos hacer un bucle innecesario
        if (mEatingStates[sysIndex] == newState) return;
        mEatingStates[sysIndex] = newState;
        std::vector<Particle*> orgs = mOrgSys[sysIndex]->getParticles();
        for (Particle* p : orgs) {
            Organism* org = static_cast<Organism*>(p);
            org->setEatingState(mEatingStates[sysIndex]);
        }
    }

protected:
    gameConfigs::Ambience mAmbience;
    UI* mUI;
    CollisionSystem* mCollSys;

    // vector que contiene todos los sistemas de partículas
    std::vector<ParticleSystem*> mPartSystems;
    // vector que contiene todos los sistemas de organismos
    std::vector<ParticleSystem*> mOrgSys;
    // vector que contiene todos los generadores de organismos
    std::vector<ParticleGenerator*> mOrgGens;
    // vector que contiene todos los sistemas de contaminantes
    std::vector<ParticleSystem*> mPolSys;
    // vector que contiene todos los generadores de contaminantes
    std::vector<ParticleGenerator*> mPolGens;

    // Indica si los organismos pueden comer el contaminante. Sirve para comprobar si el cambio ambiental afecta al estado actual de los organismos o no
    std::vector<bool> mEatingStates;
};

