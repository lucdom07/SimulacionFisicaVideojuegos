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

    void registerCollisionPairs(std::vector<Particle*>& partsA, std::vector<Particle*>& partsB) {
        for (Particle* a : partsA) {
            for (Particle* b : partsB) {
                mCollSys->registerPair(a, b);
            }
        }
    }

    virtual void checkNewAmbience() {

    }

protected:
    gameConfigs::Ambience mAmbience;
    UI* mUI;
    CollisionSystem* mCollSys;

    std::vector<ParticleSystem*> mPartSystems;
};

